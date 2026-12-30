using System.Globalization;
using System.IO;
using System.Text;
using System.Text.Encodings.Web;
using System.Text.Json;
using System.Text.Json.Nodes;

namespace YokaiWatch3Editor.Core;

/// Une table ouverte : modifications, annulation, export.
public sealed class Document(byte[] original)
{
    public CfgBin Cfg { get; private set; } = CfgBin.Lire(original);
    public required string Titre { get; init; }
    public string? Chemin { get; init; }    // dans la ROM ; null : fichier du disque
    public string? Interieur { get; init; } // fichier rangé dans ce .pck

    readonly Stack<Action> annuler = new();
    int copies;
    bool rejoue; // Importer : ce ne sont pas des changements de cette séance

    public string? PatchLu { get; set; }    // le patch du mod déjà compris dans Cfg
    public bool Enregistre { get; set; } = true;
    /// Change à chaque modification : une page sait si ce qu'elle montre est dépassé.
    public int Version { get; private set; }

    void Fait(Action defaire)
    {
        annuler.Push(defaire);
        Touche();
    }

    void Touche()
    {
        Enregistre = false;
        Version++;
        if (!rejoue) Seance.Signaler();
    }

    /// Où est cette ligne, pour y revenir. Table de la ROM seulement.
    public Lien LienDe(Ligne l) => new(Chemin!, Interieur, Cfg.Nom(l), Cfg.Lignes.Where(x => x.Cle == l.Cle).TakeWhile(x => x != l).Count());

    /// Reprend la table du jeu. Le patch du mod, s'il y en a un, sera retiré à l'enregistrement.
    public void ToutRemettre()
    {
        Cfg = CfgBin.Lire(original);
        annuler.Clear();
        copies = 0;
        Touche();
        Enregistre = PatchLu == null;
        Seance.Signaler();
    }

    public bool Annuler()
    {
        if (!annuler.TryPop(out var a)) return false;
        a();
        Touche();
        return true;
    }

    public void Modifier(IEnumerable<Ligne> lignes, int col, uint valeur)
    {
        var avant = lignes.Where(l => col < l.Valeurs.Length && l.Valeurs[col] != valeur).Select(l => (l, l.Valeurs[col])).ToList();
        if (avant.Count == 0) return;
        foreach (var (l, _) in avant) l.Valeurs[col] = valeur;
        Fait(() => { foreach (var (l, v) in avant) l.Valeurs[col] = v; });
    }

    /// Copie l'élément (la ligne et celles qui lui appartiennent) à la fin de sa liste, comme "copy" dans un patch.
    public Ligne Dupliquer(Ligne l)
    {
        if (Cfg.Marque(l) != 0) throw new InvalidOperationException("Le début ou la fin d'une liste ne se copie pas : choisis une de ses lignes.");
        if (l.Retiree) throw new InvalidOperationException("Cette ligne est retirée.");
        int de = Cfg.Lignes.IndexOf(l), a = Cfg.FinElement(de);
        int vers = Cfg.ListeDe(de, out int debut, out int fin) ? fin : a;
        uint[]? nombre = fin > 0 ? Cfg.Lignes[debut].Valeurs : null;
        uint avant = nombre is { Length: > 0 } ? nombre[^1] : 0;
        copies++;
        var element = Cfg.Lignes.GetRange(de, a - de).Select(s => new Ligne
        {
            Cle = s.Cle, Types = s.Types, Valeurs = (uint[])s.Valeurs.Clone(), Source = s, Ordre = copies, TeteRetiree = s.TeteRetiree, Retiree = s.Retiree,
        }).ToList();
        element[0].TeteCopie = true;
        Cfg.Lignes.InsertRange(vers, element);
        Cfg.MettreAJourNombre(vers, 1);
        Fait(() =>
        {
            Cfg.Lignes.RemoveRange(vers, element.Count);
            if (nombre is { Length: > 0 }) nombre[^1] = avant;
        });
        return element[0];
    }

    public void Retirer(Ligne l)
    {
        if (Cfg.Marque(l) != 0) throw new InvalidOperationException("Le début ou la fin d'une liste ne se retire pas.");
        int rang = Cfg.Lignes.IndexOf(l);
        for (int i = 0; l.Retiree && i < rang; i++)
            if (Cfg.Lignes[i].TeteRetiree && Cfg.FinElement(i) > rang)
                throw new InvalidOperationException("Cette ligne est retirée avec celle qui la contient : rétablis d'abord l'autre.");
        Basculer(l);
        Fait(() => Basculer(l));
    }

    void Basculer(Ligne l)
    {
        int de = Cfg.Lignes.IndexOf(l), a = Cfg.FinElement(de);
        l.TeteRetiree = !l.TeteRetiree;
        for (int i = de; i < a; i++) Cfg.Lignes[i].Retiree = l.TeteRetiree;
        if (!l.TeteRetiree) // rétablie : celles qui étaient retirées avant elle le restent
            for (int i = de + 1; i < a; i++)
                if (Cfg.Lignes[i].TeteRetiree)
                    for (int k = i, f = Cfg.FinElement(i); k < f; k++) Cfg.Lignes[k].Retiree = true;
        Cfg.MettreAJourNombre(de, l.TeteRetiree ? -1 : 1);
    }

    public byte[] Ecrire() => Cfg.Ecrire();

    // --- export en patch -------------------------------------------------------------------------------
    /// Les modifications au format patches\*.json du lanceur (data/packaging/sdk/PATCHS.md) : quatre temps, dans
    /// l'ordre où il les applique : valeurs, copies, valeurs des lignes copiées avec leur élément, retraits.
    public string ExporterPatch(out int nombre, out string? attention)
    {
        if (Chemin == null) throw new InvalidOperationException("Un patch se fait à partir d'une table de la ROM, pas d'un fichier du disque.");
        attention = null;
        var modifs = new JsonArray();
        var presentes = SansCopiesInutiles();
        var parCle = presentes.GroupBy(l => l.Cle).ToDictionary(g => g.Key, g => g.ToList());

        // 1. valeurs des lignes du jeu
        foreach (var (cle, lignes) in parCle)
        {
            var duJeu = lignes.Where(l => l.Origine != null).ToList();
            bool parId = duJeu.All(l => l.Valeurs.Length > 0 && l.Type(0) == TypeValeur.Entier && l.Valeurs[0] == l.Origine![0] && EstIdentifiant(l.Valeurs[0]))
                         && duJeu.Select(l => l.Valeurs[0]).Distinct().Count() == duJeu.Count;
            for (int i = 0; i < duJeu.Count; i++)
            {
                var set = Differences(duJeu[i], duJeu[i].Origine!);
                if (set.Count == 0) continue;
                var e = Debut(duJeu[i]);
                if (parId) e["where"] = new JsonObject { ["0"] = Hexa(duJeu[i].Valeurs[0]) };
                else e["nth"] = i;
                Finir(e, duJeu[i], set);
            }
        }
        // 2. copies, dans l'ordre où elles ont été faites
        foreach (var c in presentes.Where(l => l.TeteCopie).OrderBy(l => l.Ordre))
        {
            var e = Debut(c);
            e["nth"] = parCle[c.Cle].Where(l => l.Ordre < c.Ordre).ToList().IndexOf(c.Source!);
            e["copy"] = true;
            Finir(e, c, Differences(c, AuMomentDuPatch(c.Source!)));
        }
        // 3. lignes venues avec un élément copié
        foreach (var l in presentes.Where(l => l.Source != null && !l.TeteCopie && !l.Retiree))
        {
            var set = Differences(l, AuMomentDuPatch(l));
            if (set.Count == 0) continue;
            var e = Debut(l);
            e["nth"] = parCle[l.Cle].IndexOf(l);
            Finir(e, l, set);
        }
        // 4. retraits, de la fin vers le début
        foreach (var l in presentes.Where(l => l.TeteRetiree).Reverse())
        {
            var e = Debut(l);
            e["nth"] = parCle[l.Cle].IndexOf(l);
            e["delete"] = true;
            modifs.Add(e);
            if (Cfg.Lignes.Any(x => Cfg.Nom(x).Contains("_REF_")))
                attention = "Cette table désigne des lignes par leur numéro (_REF_) : en retirer peut décaler les suivantes.";
        }
        nombre = modifs.Count;

        // les colonnes sont en numéros, compris par toutes les versions du lanceur ; "note" dit lesquelles
        void Finir(JsonObject e, Ligne l, JsonObject set)
        {
            string champs = string.Join(", ", set.Select(s => Champs.De(Cfg.Nom(l), int.Parse(s.Key)).Nom));
            if (champs.Length > 0) e["note"] = e["note"] is { } n ? $"{n} : {champs}" : champs;
            e["set"] = set;
            modifs.Add(e);
        }
        var doc = new JsonObject { ["outil"] = Marque, ["file"] = Chemin }; // « outil » : ignoré par le lanceur, voir Importer
        if (Interieur != null) doc["inner"] = Interieur;
        doc["edits"] = modifs;
        return doc.ToJsonString(new JsonSerializerOptions { WriteIndented = true, Encoder = JavaScriptEncoder.UnsafeRelaxedJsonEscaping }) + "\n";
    }

    const string Marque = "atelier"; // ancien nom de l'éditeur, gardé : les mods déjà faits le contiennent

    /// Rejoue un patch écrit par ExporterPatch sur la table du jeu, pour continuer là où l'on s'était arrêté.
    /// FormatException : écrit à la main, ou pour une autre version de la table.
    public void Importer(string json)
    {
        rejoue = true;
        try
        {
            var doc = JsonNode.Parse(json)!.AsObject();
            if ((string?)doc["outil"] != Marque) throw new FormatException("il n'a pas été écrit par l'éditeur");
            foreach (var e in doc["edits"]!.AsArray()) Rejouer(e!.AsObject());
        }
        catch (Exception x) when (x is JsonException or InvalidOperationException or NullReferenceException or ArgumentException)
        {
            throw new FormatException(x.Message);
        }
        finally { rejoue = false; }
        annuler.Clear(); // le point de départ de cette séance
        Enregistre = true;
    }

    void Rejouer(JsonObject e)
    {
        string row = (string)e["row"]!;
        uint cle = row.StartsWith("0x") ? Convert.ToUInt32(row[2..], 16) : CfgBin.Crc(row);
        var lignes = Cfg.Lignes.Where(l => l.Cle == cle).ToList();
        Ligne? l;
        if (e["where"] is JsonObject ou)
        {
            var (k, v) = ou.First();
            uint id = Convert.ToUInt32(((string)v!)[2..], 16);
            l = lignes.Find(x => x.Valeurs[Colonne(row, k, x)] == id);
        }
        else l = lignes.ElementAtOrDefault((int)e["nth"]!);
        if (l == null) throw new FormatException($"une ligne {row} n'existe plus");
        if (e["delete"] != null) { Retirer(l); return; }
        if (e["copy"] != null) l = Dupliquer(l);
        foreach (var (k, v) in e["set"]!.AsObject())
        {
            int c = Colonne(row, k, l);
            Modifier([l], c, l.Type(c) switch
            {
                TypeValeur.Texte => v == null ? CfgBin.SansTexte : Cfg.AjouterTexte((string)v!),
                _ when v!.GetValueKind() == JsonValueKind.String => Convert.ToUInt32(((string)v!)[2..], 16),
                TypeValeur.Decimal => BitConverter.SingleToUInt32Bits((float)v.GetValue<double>()),
                _ => (uint)v.GetValue<int>(),
            });
        }
    }

    static int Colonne(string row, string cle, Ligne l)
    {
        int c = int.TryParse(cle, out int n) ? n : Enumerable.Range(0, l.Valeurs.Length).FirstOrDefault(i => Champs.De(row, i).Colonne == cle, -1);
        return c >= 0 && c < l.Valeurs.Length ? c : throw new FormatException($"colonne « {cle} » absente de {row}");
    }

    static bool EstIdentifiant(uint v) => v is >= 0x10000 and <= 0xFFFF0000;
    static string Hexa(uint v) => $"0x{v:x8}";

    /// Une copie retirée ensuite, que rien d'autre ne copie, n'a pas à figurer dans le patch.
    List<Ligne> SansCopiesInutiles()
    {
        var l = Cfg.Lignes.ToList();
        for (bool encore = true; encore;)
        {
            encore = false;
            foreach (var t in l.Where(x => x.TeteCopie && x.TeteRetiree).OrderByDescending(x => x.Ordre).ToList())
            {
                int de = Cfg.Lignes.IndexOf(t);
                var element = Cfg.Lignes.GetRange(de, Cfg.FinElement(de) - de).ToHashSet();
                if (l.Any(x => !element.Contains(x) && x.Source != null && element.Contains(x.Source))) continue;
                l.RemoveAll(element.Contains);
                encore = true;
                break;
            }
        }
        return l;
    }

    JsonObject Debut(Ligne l)
    {
        var e = new JsonObject { ["row"] = Cfg.Nom(l) };
        if (l.Valeurs.Length > 0 && l.Type(0) == TypeValeur.Entier && Noms.Trouver(l.Valeurs[0], Champs.De(Cfg.Nom(l), 0).Sorte) is { } n)
            e["note"] = n.Texte; // ignoré par le lanceur : pour s'y retrouver
        return e;
    }

    /// Les valeurs qu'une ligne a quand le lanceur en est aux copies.
    static uint[] AuMomentDuPatch(Ligne l) => l.Origine != null || l.TeteCopie ? l.Valeurs : AuMomentDuPatch(l.Source!);

    JsonObject Differences(Ligne l, uint[] avant)
    {
        var set = new JsonObject();
        for (int c = 0; c < l.Valeurs.Length; c++)
        {
            uint v = l.Valeurs[c];
            if (v == avant[c] || Cfg.EstNombre(l, c)) continue;
            JsonNode? j = l.Type(c) switch
            {
                TypeValeur.Texte => Cfg.Texte(v) is { } s ? JsonValue.Create(s) : null,
                TypeValeur.Decimal => float.IsFinite(BitConverter.UInt32BitsToSingle(v))
                    ? JsonNode.Parse(BitConverter.UInt32BitsToSingle(v).ToString("R", CultureInfo.InvariantCulture)) : Hexa(v),
                _ => (int)v is > -1000000 and < 1000000 ? JsonValue.Create((int)v) : Hexa(v),
            };
            set[c.ToString()] = j;
        }
        return set;
    }
}

/// Lire et montrer une valeur de table.
public static class Valeur
{
    /// Ce que l'on tape dans un champ.
    public static string Saisie(CfgBin cfg, Ligne l, int col, Champ ch)
    {
        uint v = l.Valeurs[col];
        return l.Type(col) switch
        {
            TypeValeur.Texte => cfg.Texte(v) ?? "",
            TypeValeur.Decimal => BitConverter.UInt32BitsToSingle(v).ToString("R", CultureInfo.InvariantCulture),
            _ => ch.Hexa && v is not (0 or 0xFFFFFFFF) || (int)v is < -1000000 or > 100000000 ? $"0x{v:X8}" : ((int)v).ToString(),
        };
    }

    /// Ce que la valeur veut dire : nom, valeur connue, expression en clair. null : rien de plus que la valeur.
    public static string? Sens(CfgBin cfg, Ligne l, int col, Champ ch)
    {
        uint v = l.Valeurs[col];
        switch (l.Type(col))
        {
            case TypeValeur.Texte:
                string? s = cfg.Texte(v);
                return s != null && s.StartsWith("AAAA", StringComparison.Ordinal) && Expr.Essayer(s) is { } n ? Expr.Ecrire(n, true) : null;
            case TypeValeur.Entier:
                return ch.Valeurs.TryGetValue((int)v, out var nom) ? nom : Noms.Trouver(v, ch.Sorte)?.Complet;
            default: return null;
        }
    }

    /// Une saisie -> 32 bits. FormatException si elle est refusée.
    public static uint Lire(CfgBin cfg, TypeValeur type, Champ ch, string s, bool aucunTexte)
    {
        if (type == TypeValeur.Texte) return s.Length == 0 && aucunTexte ? CfgBin.SansTexte : cfg.AjouterTexte(s.Replace("\r", "").Replace("\n", "\\n"));
        s = s.Trim();
        if (s.StartsWith("0x", StringComparison.OrdinalIgnoreCase))
            return uint.TryParse(s[2..], NumberStyles.HexNumber, null, out uint h) ? h : throw new FormatException("hexadécimal illisible (8 chiffres au plus)");
        if (s.StartsWith("crc:")) return CfgBin.Crc(s[4..]);
        if (Noms.EstReference(s)) return Noms.Reference(s);
        if (type == TypeValeur.Decimal)
            return float.TryParse(s.Replace(',', '.'), NumberStyles.Float, CultureInfo.InvariantCulture, out float f)
                ? BitConverter.SingleToUInt32Bits(f) : throw new FormatException("nombre attendu");
        foreach (var (n, nom) in ch.Valeurs) if (Noms.Normaliser(nom) == Noms.Normaliser(s)) return (uint)n;
        if (long.TryParse(s, out long i) && i is >= int.MinValue and <= uint.MaxValue) return (uint)i;
        throw new FormatException("nombre, 0x..., crc:texte ou nom (yokai:Jibanyan, item:..., skill:...) attendu");
    }
}
