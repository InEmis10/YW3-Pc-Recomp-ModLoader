using System.IO;
using System.Windows;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace YokaiWatch3Editor.Core;

public enum Genre { YokaiJeu, HumainJeu, CoffreJeu, Passage, Personnage, Zone, Coffre }

/// Ce que le jeu a déjà sur la carte. `Cible` : ce que « deplace » désigne dans placements.json (null : pas déplaçable).
public sealed record ElementJeu(Genre Genre, string Titre, string Detail, string? Cible, double X, double Y, double Z, double? Angle, string? Vers = null);

/// Une carte du jeu vue de dessus : son image, son relief et ce qui s'y trouve. Tout vient de la ROM du joueur.
/// Repère du jeu : x vers la droite, z vers le bas, y en hauteur ; un angle de 0° regarde vers le bas, 90° vers la droite.
public sealed class Carte
{
    public required string Nom { get; init; }          // t101g00
    public string Titre => Noms.Trouver(CfgBin.Crc(Nom), "carte") is { } n && n.Texte.Contains('(') ? n.Texte[..n.Texte.LastIndexOf('(')].Trim() : Nom;
    public Rect Bornes { get; private set; }           // x, z
    public BitmapSource? Image { get; private set; }
    public double Echelle { get; private set; } = 1;   // unités du jeu par pixel ; le coin de l'image est celui des bornes
    public Geometry? Sols { get; private set; }        // relief, en unités du jeu
    public Geometry? Murs { get; private set; }
    public List<ElementJeu> Elements { get; } = [];
    public bool Personnages { get; private set; }      // le jeu en a sur cette carte : on peut en ajouter
    public bool Dialogues { get; private set; }
    public bool Coffres { get; private set; }

    readonly List<(Point3 a, Point3 b, Point3 c)> triangles = []; // les sols
    readonly record struct Point3(float X, float Y, float Z);

    /// Les cartes dont on connaît la place des choses.
    public static IEnumerable<string> Liste() => Rom.Fichiers.Where(f => f.StartsWith("data/map/", StringComparison.Ordinal) && f.EndsWith("/mapenv.pck", StringComparison.Ordinal)).Select(f => f.Split('/')[2]);

    static CfgBin? Table(byte[]? b)
    {
        try { return b == null ? null : CfgBin.Lire(b); }
        catch (FormatException) { return null; }
    }

    static string? Commence(string debut) => Rom.Fichiers.FirstOrDefault(f => f.StartsWith(debut, StringComparison.Ordinal) && f.EndsWith(".cfg.bin", StringComparison.Ordinal));

    /// Une valeur entière ou à virgule.
    static double Reel(Ligne l, int c) => l.Type(c) == TypeValeur.Decimal ? BitConverter.UInt32BitsToSingle(l.Valeurs[c]) : (int)l.Valeurs[c];

    /// Lit la carte. Long (images, collisions) : à appeler dans un fil à part.
    public static Carte Lire(string nom)
    {
        var c = new Carte { Nom = nom };
        byte[]? env = Rom.Lire($"data/map/{nom}/mapenv.pck");
        string dossier = $"data/res/map/{nom}/";
        byte[]? pck = Rom.Lire($"{dossier}{nom}.pck");
        c.LireImage(env);
        foreach (string f in Rom.Fichiers.Where(f => f == $"data/map/{nom}/{nom}.xcl" || f == $"data/map/{nom}/{nom}fl.xcl")) c.LireRelief(Rom.Lire(f));
        c.DessinerRelief();
        if (c.Bornes.IsEmpty || c.Bornes.Width <= 0) c.Bornes = c.Sols is { Bounds.IsEmpty: false } s ? s.Bounds : new Rect(-500, -500, 1000, 1000);
        if (pck != null)
        {
            c.LireCoffres(pck);
            c.LirePassages(env, pck);
        }
        c.LirePersonnages(dossier);
        return c;
    }

    // --- image ---------------------------------------------------------------------------------------------
    void LireImage(byte[]? env)
    {
        if (env != null)
            foreach (string n in Rom.NomsPck(env).Where(n => n.EndsWith(".cfg.bin")))
                if (Table(Rom.LirePck(env, n)) is { } t && t.Lignes.Find(l => t.Nom(l) == "MAP_ENV_INFO_CNF" && l.Valeurs.Length > 11) is { } l)
                {
                    double x = Reel(l, 8), z = Reel(l, 9), x2 = Reel(l, 10), z2 = Reel(l, 11);
                    if (x2 > x && z2 > z) Bornes = new Rect(x, z, x2 - x, z2 - z);
                    break;
                }
        if (Bornes.Width <= 0 || Rom.Lire($"data/map/{Nom}/{Nom}.xi") is not { } xi || Rom.Image(xi) is not { } im) return;
        Image = im;
        // Mesuré sur les passages et les portes : 4 unités par pixel dehors (2,5 sur les cartes de 1920 de large),
        // ailleurs l'image couvre exactement les bornes.
        bool dehors = Nom.Length > 4 && Nom[0] == 't' && Nom[4] == 'g';
        Echelle = !dehors ? Bornes.Width / im.PixelWidth : Bornes.Width / 4 <= im.PixelWidth / 2.0 && im.PixelWidth >= 1024 ? 2.5 : 4;
    }

    // --- relief ----------------------------------------------------------------------------------------------
    readonly List<(Point a, Point b)> murs = [];

    /// .xcl : compressé ; mot 2 = début des données ; sommets (3 flottants), triangles (3 numéros + 3 autres u16).
    void LireRelief(byte[]? xcl)
    {
        if (xcl == null || Rom.Decompresser(xcl) is not { Length: > 160 } b) return;
        int U(int mot) => BitConverter.ToInt32(b, mot * 4);
        int debut = U(2), i = debut == 0xC0 ? 21 : 18;
        if (debut is not (0xA4 or 0xC0)) return;
        int sommets = debut + U(i), tri = debut + U(i + 1), nb = U(i + 2), nv = nb & 0xFFFF, nt = nb >>> 16;
        if (sommets < 0 || tri < 0 || sommets + (long)nv * 12 > b.Length || tri + (long)nt * 12 > b.Length) return;
        Point3 S(int n) => new(BitConverter.ToSingle(b, sommets + n * 12), BitConverter.ToSingle(b, sommets + n * 12 + 4), BitConverter.ToSingle(b, sommets + n * 12 + 8));
        for (int t = 0; t < nt; t++)
        {
            int p = tri + t * 12, k0 = BitConverter.ToUInt16(b, p), k1 = BitConverter.ToUInt16(b, p + 2), k2 = BitConverter.ToUInt16(b, p + 4);
            if (k0 >= nv || k1 >= nv || k2 >= nv) continue;
            Point3 a = S(k0), c = S(k1), d = S(k2);
            double ux = c.X - a.X, uy = c.Y - a.Y, uz = c.Z - a.Z, vx = d.X - a.X, vy = d.Y - a.Y, vz = d.Z - a.Z;
            double nx = uy * vz - uz * vy, ny = uz * vx - ux * vz, nz = ux * vy - uy * vx, n = Math.Sqrt(nx * nx + ny * ny + nz * nz);
            if (n < 1e-6) continue;
            if (Math.Abs(ny) / n > 0.3) triangles.Add((a, c, d));
            else // un mur vu de dessus est un trait
            {
                Point A = new(a.X, a.Z), C = new(c.X, c.Z), D = new(d.X, d.Z);
                double ac = (A - C).Length, ad = (A - D).Length, cd = (C - D).Length;
                murs.Add(ac >= ad && ac >= cd ? (A, C) : ad >= cd ? (A, D) : (C, D));
            }
        }
    }

    void DessinerRelief()
    {
        if (triangles.Count > 0)
        {
            var g = new StreamGeometry { FillRule = FillRule.Nonzero };
            using (var o = g.Open())
                foreach (var (a, b, c) in triangles)
                {
                    // toujours dans le même sens, sinon deux triangles l'un sur l'autre s'annulent
                    bool sens = (b.X - a.X) * (c.Z - a.Z) - (b.Z - a.Z) * (c.X - a.X) > 0;
                    o.BeginFigure(new Point(a.X, a.Z), true, true);
                    o.LineTo(sens ? new Point(b.X, b.Z) : new Point(c.X, c.Z), false, false);
                    o.LineTo(sens ? new Point(c.X, c.Z) : new Point(b.X, b.Z), false, false);
                }
            g.Freeze();
            Sols = g;
        }
        if (murs.Count > 0)
        {
            var g = new StreamGeometry();
            using (var o = g.Open())
                foreach (var (a, b) in murs.Distinct())
                {
                    o.BeginFigure(a, false, false);
                    o.LineTo(b, true, false);
                }
            g.Freeze();
            Murs = g;
        }
    }

    /// Les hauteurs du sol à cet endroit, de la plus haute à la plus basse (plusieurs : pont, étage). Vide : aucun sol connu.
    public List<double> Hauteurs(double x, double z)
    {
        var h = new List<double>();
        foreach (var (a, b, c) in triangles)
        {
            double d = (b.Z - c.Z) * (double)(a.X - c.X) + (c.X - b.X) * (double)(a.Z - c.Z);
            if (Math.Abs(d) < 1e-3) continue;
            double l = ((b.Z - c.Z) * (x - c.X) + (c.X - b.X) * (z - c.Z)) / d, m = ((c.Z - a.Z) * (x - c.X) + (a.X - c.X) * (z - c.Z)) / d, n = 1 - l - m;
            if (l < -1e-3 || m < -1e-3 || n < -1e-3) continue;
            double y = Math.Round(l * a.Y + m * b.Y + n * c.Y, 2);
            if (!h.Exists(v => Math.Abs(v - y) < 2)) h.Add(y);
        }
        return h.OrderDescending().ToList();
    }

    /// La hauteur à prendre : le sol le plus proche de `avant`, ou de l'élément du jeu voisin.
    public double Hauteur(double x, double z, double? avant = null)
    {
        double repere = avant ?? Elements.Where(e => e.Genre != Genre.Passage).OrderBy(e => (e.X - x) * (e.X - x) + (e.Z - z) * (e.Z - z)).FirstOrDefault()?.Y ?? 0;
        var h = Hauteurs(x, z);
        return h.Count == 0 ? repere : h.MinBy(v => Math.Abs(v - repere));
    }

    // --- ce que le jeu y a mis -----------------------------------------------------------------------------
    void LireCoffres(byte[] pck)
    {
        string[] noms = Rom.NomsPck(pck);
        CfgBin? Dans(string partie) => noms.FirstOrDefault(n => n.Contains(partie) && n.EndsWith(".cfg.bin")) is { } n ? Table(Rom.LirePck(pck, n)) : null;
        if (Dans("_oneplace_pos_") is not { } pos || Dans("_oneplace_0") is not { } points || Dans("_tbox_") is not { } contenus) return;
        Coffres = pos.Lignes.Exists(l => pos.Nom(l) == "SHAPE_DATA_ITEM") && points.Lignes.Exists(l => points.Nom(l).StartsWith("OP_TBOX_POINT_BEG"));
        var dedans = new Dictionary<uint, List<string>>();
        uint recompense = 0;
        foreach (var l in contenus.Lignes)
        {
            string n = contenus.Nom(l);
            if (n == "REWARD_INFO") recompense = l.Valeurs[0];
            else if (n == "REWARD_INFO_DATA" && l.Valeurs.Length >= 5)
            {
                if (!dedans.TryGetValue(recompense, out var d)) dedans[recompense] = d = [];
                string objet = Noms.Trouver(l.Valeurs[1], "item")?.Complet ?? $"0x{l.Valeurs[1]:x8}";
                d.Add(objet + (l.Valeurs[3] > 1 ? $" x{l.Valeurs[3]}" : "") + (l.Valeurs[4] < 100 ? $" ({l.Valeurs[4]} %)" : ""));
            }
        }
        var places = new Dictionary<uint, Ligne>();
        foreach (var l in pos.Lignes) if (pos.Nom(l) == "SHAPE_DATA_ITEM" && l.Valeurs.Length >= 5) places.TryAdd(l.Valeurs[0], l);
        foreach (var l in points.Lignes)
            if (points.Nom(l) == "OP_TBOX_POINT" && l.Valeurs.Length >= 7 && places.TryGetValue(l.Valeurs[1], out var p))
                Elements.Add(new(Genre.CoffreJeu, "Coffre", dedans.TryGetValue(l.Valeurs[4], out var d) ? string.Join("\n", d) : "contenu inconnu",
                    $"0x{l.Valeurs[1]:x8}", Reel(p, 1), Reel(p, 2), Reel(p, 3), Reel(p, 4) * 180 / Math.PI));
    }

    void LirePassages(byte[]? env, byte[] pck)
    {
        if (env == null || Rom.NomsPck(env).FirstOrDefault(n => n.EndsWith("funcpt.bin")) is not { } f || Table(Rom.LirePck(env, f)) is not { } t) return;
        if (Rom.NomsPck(pck).FirstOrDefault(n => n.EndsWith("_layout.bin")) is not { } g || Table(Rom.LirePck(pck, g)) is not { } plan) return;
        var places = new Dictionary<uint, Ligne>();
        foreach (var l in plan.Lignes) if (plan.Nom(l) == "SHAPE_DATA_ITEM" && l.Valeurs.Length >= 4) places.TryAdd(l.Valeurs[0], l);
        for (int i = 0; i < t.Lignes.Count; i++)
        {
            var l = t.Lignes[i];
            if (t.Nom(l) != "PTREE" || l.Valeurs.Length < 2 || l.Type(0) != TypeValeur.Texte || t.Texte(l.Valeurs[0]) != "MAP_JUMP") continue;
            string? vers = null;
            for (int k = i + 1; k < t.Lignes.Count && t.Nom(t.Lignes[k]) == "PTVAL"; k++)
                if (t.Lignes[k] is { Valeurs.Length: >= 2 } v && v.Type(0) == TypeValeur.Texte && v.Type(1) == TypeValeur.Texte && t.Texte(v.Valeurs[1]) == "MapID") vers = t.Texte(v.Valeurs[0]);
            if (l.Type(1) != TypeValeur.Texte || t.Texte(l.Valeurs[1]) is not { } nom || !places.TryGetValue(CfgBin.Crc(nom), out var p)) continue;
            string titre = vers != null && Noms.Trouver(CfgBin.Crc(vers), "carte") is { } c ? c.Texte : vers ?? "?";
            Elements.Add(new(Genre.Passage, "Passage vers " + titre, nom, null, Reel(p, 1), Reel(p, 2), Reel(p, 3), null, vers));
        }
    }

    void LirePersonnages(string dossier)
    {
        if (Commence($"{dossier}{Nom}_npc_set_0") is not { } f || Table(Rom.Lire(f)) is not { } t || Rom.Lire(dossier + "npc.pck") is not { } pck) return;
        Personnages = true;
        Dialogues = Commence($"{dossier}{Nom}_npc_talk_0") != null && Commence($"{dossier}{Nom}_npc_text_a_") != null && Commence($"{dossier}{Nom}_npc_text_map_") != null;
        var bases = new Dictionary<uint, Ligne>();
        var apparitions = t.Lignes.Where(l => t.Nom(l) == "NPC_APPEAR").ToList();
        foreach (var l in t.Lignes) if (t.Nom(l) == "NPC_BASE" && l.Valeurs.Length >= 5) bases.TryAdd(l.Valeurs[0], l);
        var fichiers = Rom.NomsPck(pck).ToHashSet();
        var humains = Humains();
        var vus = new HashSet<string>();
        foreach (var l in t.Lignes)
        {
            if (t.Nom(l) != "NPC_PRESET" || l.Valeurs.Length < 3 || !bases.TryGetValue(l.Valeurs[0], out var b)) continue;
            string qui = Noms.Trouver(b.Valeurs[2], "base") is { Sorte: "base" } n ? n.Texte : $"0x{b.Valeurs[2]:x8}";
            for (uint i = l.Valeurs[1]; i < l.Valeurs[1] + l.Valeurs[2] && i < apparitions.Count; i++)
            {
                var a = apparitions[(int)i];
                if (a.Type(0) != TypeValeur.Texte || t.Texte(a.Valeurs[0]) is not { } nom || !vus.Add(nom) || !fichiers.Contains(nom + ".npcbin")) continue;
                if (Table(Rom.LirePck(pck, nom + ".npcbin")) is not { } trajet) continue;
                var points = trajet.Lignes.Where(x => trajet.Nom(x) == "POINT" && x.Valeurs.Length >= 3).ToList();
                if (points.Count == 0) continue;
                var p = points[0];
                string quand = a.Valeurs.Length > 3 && a.Type(3) == TypeValeur.Texte && t.Texte(a.Valeurs[3]) is { } e && Expr.Essayer(e) is { } cond ? "\nQuand : " + Expr.Ecrire(cond, true) : "";
                Elements.Add(new(humains.Contains(b.Valeurs[2]) ? Genre.HumainJeu : Genre.YokaiJeu, qui, nom + (points.Count > 1 ? $"\nTrajet de {points.Count} points" : "") + quand, nom,
                    Reel(p, 0), Reel(p, 1), Reel(p, 2), p.Valeurs.Length > 3 ? Reel(p, 3) : null));
            }
        }
    }

    static HashSet<uint>? humainsConnus;
    static HashSet<uint> Humains()
    {
        if (humainsConnus != null) return humainsConnus;
        var h = new HashSet<uint>();
        if (Noms.CheminTable("data/res/character/chara_base_") is { } f && Table(Rom.Lire(f)) is { } t)
            foreach (var l in t.Lignes) if (t.Nom(l) == "CHARA_BASE_INFO" && l.Valeurs.Length > 0) h.Add(l.Valeurs[0]);
        return humainsConnus = h;
    }
}
