using System.IO;
using System.Text.Encodings.Web;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Windows;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace YokaiWatch3Editor.Core;

/// Ce que l'utilisateur a rempli. `Fichiers` : par emplacement ; `Mouvements` : animations et caméras.
public sealed record Demande(uint Modele, int Numero, string Nom, string Description, string Accueil, Dictionary<string, string> Fichiers, List<string> Mouvements);

/// Ajoute un Yo-kai au jeu : une ligne de plus à la fin de chaque table qui en a une par Yo-kai, copiée de celle
/// d'un Yo-kai de départ. Les identifiants suivent la règle du jeu, vérifiée sur les 698 du médallium :
/// CRC32 de "y152000" (apparence), "para_y152000" (fiche), "name_y152000", "desc_y152000", "join_152000".
public static class Creation
{
    /// `Colonne` : celle de l'identifiant. `Fiche` : celui de la fiche de combat, sinon celui de l'apparence.
    sealed record Copie(string Debut, string Ligne, int Colonne, bool Fiche);
    static readonly Copie[] copies =
    [
        new("data/res/character/chara_base_", "CHARA_BASE_YOKAI_INFO", 0, false),
        new("data/res/character/chara_param_", "CHARA_PARAM_INFO", 0, true),
        new("data/res/character/battle_chara_param_", "BATTLE_CHARA_PARAM_INFO", 0, true),
        new("data/res/character/hackslash_chara_param_", "HACKSLASH_CHARA_PARAM_INFO", 0, true), // Blasters
        new("data/res/character/dictionary_config_", "DICTIONARY_PARAM", 0, true),               // médallium
        new("data/res/character/chara_scale_", "CHARA_SCALE_INFO", 0, false),
        new("data/res/character/chara_collision_", "CHARA_COLLISION_INFO", 0, false),
        new("data/res/battle/enc_chr_act_prm_", "ENC_ACT_PARAM_INFO", 0, true),
        new("data/res/eff/effect_define_placing_", "EFFECT_PLACING_CONFIG", 1, false),
        new("data/res/eff/effect_define_hs_placing_", "EFFECT_PLACING_CONFIG", 0, false),
        new("data/res/summon/summon_setting.cfg.bin", "YOUKAI_SUMMON_INFO", 0, false),
    ];
    /// Textes : table, ligne, colonne du texte.
    static readonly (string table, string ligne, int colonne)[] textes =
        [("chara", "NOUN_INFO", 5), ("chara_desc", "TEXT_INFO", 2), ("menu/addmembermenu", "TEXT_INFO", 2), ("menu/trademenu", "TEXT_INFO", 2)];

    const int LettreY = 6; // chara_base, colonne 1 : la lettre du nom de fichiers

    // Libres dans le jeu : y813 à y899 et y907 à y996 ; numéros de médallium 699 à 900 ; cases « ? » 720 à 831 de la
    // planche des petites médailles. Tout découle du numéro : deux mods qui en ont un différent ne se gênent pas.
    public const int Premier = 813, Dernier = 996;
    public static bool NumeroPossible(int n) => n is >= Premier and <= 899 or >= 907 and <= Dernier;
    static int Rang(int n) => n < 900 ? n - Premier : n - 907 + 87;
    static int NumeroMedallium(int n) => 699 + Rang(n);
    static (int x, int y) CasePlanche(int n) => ((720 + Rang(n) % 112) % 32, (720 + Rang(n) % 112) / 32);

    public static string Fichiers(int numero) => $"y{numero:000}000";
    public static int Numero(string nom) => int.Parse(nom[1..4]);
    public static uint IdBase(string nom) => CfgBin.Crc(nom);
    public static uint IdFiche(string nom) => CfgBin.Crc("para_" + nom);

    /// Le premier numéro que ni ce mod ni les autres mods installés n'utilisent.
    public static int NumeroLibre()
    {
        var pris = Pris();
        return Enumerable.Range(Premier, Dernier - Premier + 1).FirstOrDefault(n => NumeroPossible(n) && !pris.ContainsKey(n));
    }

    /// Numéro -> mod qui l'utilise.
    public static Dictionary<int, string> Pris()
    {
        var pris = new Dictionary<int, string>();
        foreach (string d in Mod.Installes().Select(n => Path.Combine(Mod.Racine, n)).Append(Mod.Dossier ?? "").Where(d => d.Length > 0))
            foreach (string nom in Apparence.DuMod(d).Keys) pris[Numero(nom)] = Path.GetFileName(d);
        return pris;
    }

    static Document? Table(string debut)
    {
        string? chemin = debut.EndsWith(".cfg.bin") ? debut : Noms.CheminTable(debut);
        if (chemin == null || Array.BinarySearch(Rom.Fichiers, chemin, StringComparer.Ordinal) < 0) return null;
        return Seance.Ouvrir(chemin, null, out _);
    }

    static IEnumerable<Document> Tables(string texte) => Noms.Langues().Select(l => $"data/res/text/{texte}_text_{l}.cfg.bin").Select(Table).OfType<Document>();

    static List<Ligne> Lignes(Document d, string nom, int colonne, uint id) =>
        d.Cfg.Lignes.Where(l => !l.Retiree && l.Valeurs.Length > colonne && l.Valeurs[colonne] == id && d.Cfg.Nom(l) == nom).ToList();

    /// Le nom de fichiers de ce Yo-kai (y152000). null : pas un Yo-kai du médallium, il lui manque des lignes et des fichiers.
    public static string? ModelePossible(uint fiche)
    {
        if (Table("data/res/character/chara_param_") is not { } p || Lignes(p, "CHARA_PARAM_INFO", 0, fiche).FirstOrDefault() is not { } l) return null;
        if (Table("data/res/character/dictionary_config_") is not { } m || Lignes(m, "DICTIONARY_PARAM", 0, fiche).Count == 0) return null;
        if (Table("data/res/character/chara_base_") is not { } b || Lignes(b, "CHARA_BASE_YOKAI_INFO", 0, l.Valeurs[1]).FirstOrDefault() is not { } a) return null;
        return a.Valeurs[1] == LettreY ? $"y{a.Valeurs[2]:000}{a.Valeurs[3]:00}0" : null;
    }

    /// Ce qui empêche de créer. null : tout est bon.
    public static string? Verifier(Demande d)
    {
        if (d.Nom.Trim().Length == 0) return "Donne-lui un nom.";
        if (!NumeroPossible(d.Numero)) return $"Numéro : de {Premier} à 899, ou de 907 à {Dernier} (les autres sont pris par le jeu).";
        if (Pris().TryGetValue(d.Numero, out var mod)) return $"Le numéro {d.Numero} est déjà pris par le mod {mod}.";
        if (ModelePossible(d.Modele) is not { } modele) return "Le Yo-kai de départ doit être dans le médallium.";
        string origine = Origine(modele);
        foreach (var (cle, fichier) in d.Fichiers)
        {
            var e = Array.Find(Apparence.Emplacements, x => x.Cle == cle)!;
            if (Refuser(e, origine, fichier) is { } refus) return refus;
        }
        return d.Mouvements.Select(RefuserMouvement).FirstOrDefault(r => r != null);
    }

    public static string? Refuser(Emplacement e, string origine, string fichier)
    {
        bool png = Path.GetExtension(fichier).Equals(".png", StringComparison.OrdinalIgnoreCase);
        if (Apparence.Refus(fichier, png) is { } refus) return $"{e.Nom} : {refus}";
        // un PNG se pose sur l'image du jeu, dont il prend le format : il en faut une
        return png && Array.BinarySearch(Rom.Fichiers, string.Format(e.Chemins[0], origine), StringComparer.Ordinal) < 0
            ? $"{e.Nom} : le Yo-kai de départ n'en a pas, il faut un fichier {e.Extension} et non un PNG." : null;
    }

    public static string? RefuserMouvement(string fichier) =>
        Apparence.DestinationMouvement("y813000", fichier) == null
            ? $"{Path.GetFileName(fichier)} : le nom doit dire laquelle, comme y152000_p10.xc ou _p20_29000s_spi.xv." : Apparence.Refus(fichier, false);

    /// Le Yo-kai du jeu dont viennent les fichiers, si celui de départ est lui aussi ajouté par le mod.
    public static string Origine(string nom)
    {
        var comme = Apparence.DuMod(Mod.Dossier);
        for (int i = 0; i < 4 && comme.TryGetValue(nom, out var autre); i++) nom = autre;
        return nom;
    }

    /// Ajoute les lignes et range les fichiers (Verifier d'abord, et un mod choisi). Rend l'identifiant de sa fiche.
    /// Les tables changent dans Seance : c'est à l'appelant d'enregistrer.
    public static uint Creer(Demande d)
    {
        string modele = ModelePossible(d.Modele)!, nom = Fichiers(d.Numero);
        uint idBase = IdBase(nom), idFiche = IdFiche(nom), modeleBase = 0;
        uint idNom = CfgBin.Crc("name_" + nom), idDescription = CfgBin.Crc("desc_" + nom), idAccueil = CfgBin.Crc("join_" + nom[1..]);
        uint ancienNom = 0, ancienneDescription = 0, ancienAccueil = 0;

        var fiches = Table("data/res/character/chara_param_")!;
        modeleBase = Lignes(fiches, "CHARA_PARAM_INFO", 0, d.Modele)[0].Valeurs[1];
        // tout ouvrir avant d'écrire quoi que ce soit : une table illisible arrête ici (FormatException)
        var tables = copies.Select(c => (c, doc: Table(c.Debut))).Where(t => t.doc != null).ToList();
        var lesTextes = textes.Select(t => (t, docs: Tables(t.table).ToList())).ToList();

        // les fichiers d'abord : une copie impossible (disque plein, dossier protégé) n'aura changé aucune table
        try
        {
            foreach (var (cle, fichier) in d.Fichiers) Apparence.Ranger(Array.Find(Apparence.Emplacements, x => x.Cle == cle)!, nom, fichier);
            RangerMouvements(nom, d.Mouvements);
            Apparence.Inscrire(nom, modele, d.Nom.Trim());
        }
        catch (Exception x) when (x is IOException or UnauthorizedAccessException)
        {
            foreach (string f in Apparence.Tous(nom)) File.Delete(f);
            throw;
        }

        foreach (var (c, doc) in tables)
            foreach (var l in Lignes(doc!, c.Ligne, c.Colonne, c.Fiche ? d.Modele : modeleBase))
            {
                var n = doc!.Dupliquer(l);
                Mettre(c.Colonne, c.Fiche ? idFiche : idBase);
                if (c.Colonne == 1) Mettre(0, doc.Cfg.AjouterTexte(nom)); // effect_define_placing : le nom en clair
                switch (c.Ligne)
                {
                    case "CHARA_BASE_YOKAI_INFO":
                        (ancienNom, ancienneDescription) = (l.Valeurs[4], l.Valeurs[10]);
                        Mettre(2, (uint)d.Numero);
                        Mettre(3, 0);
                        Mettre(4, idNom);
                        Mettre(10, idDescription);
                        break;
                    case "CHARA_PARAM_INFO":
                        ancienAccueil = l.Valeurs[36];
                        Mettre(1, idBase);
                        Mettre(3, (uint)NumeroMedallium(d.Numero));
                        Mettre(36, idAccueil);
                        Mettre(38, uint.MaxValue); // n'évolue pas : l'évolution du Yo-kai de départ est à lui
                        break;
                }
                void Mettre(int colonne, uint valeur) => doc!.Modifier([n], colonne, valeur);
            }

        foreach (var (t, docs) in lesTextes)
            foreach (var doc in docs)
            {
                (uint avant, uint apres, string s) = t.table switch
                {
                    "chara" => (ancienNom, idNom, d.Nom),
                    "chara_desc" => (ancienneDescription, idDescription, d.Description),
                    _ => (ancienAccueil, idAccueil, d.Accueil),
                };
                // sans ligne à lui dans cette table, n'importe laquelle fait l'affaire : ses textes sont remplacés
                var l = Lignes(doc, t.ligne, 0, avant).FirstOrDefault() ?? doc.Cfg.Lignes.FirstOrDefault(x => !x.Retiree && doc.Cfg.Nom(x) == t.ligne);
                if (l == null) continue;
                string texte = s.Trim().Length > 0 ? s.Trim() : doc.Cfg.Texte(l.Valeurs[t.colonne]) ?? "";
                var n = doc.Dupliquer(l);
                doc.Modifier([n], 0, apres);
                doc.Modifier([n], t.colonne, doc.Cfg.AjouterTexte(texte.Replace("\r", "").Replace("\n", "\\n")));
            }
        if (d.Fichiers.TryGetValue("medaille", out var medaille)) PetiteMedaille(nom, medaille);
        NommerAjouts();
        return idFiche;
    }

    public static void RangerMouvements(string nom, List<string> fichiers)
    {
        foreach (string f in fichiers) Apparence.Ecrire(Apparence.DestinationMouvement(nom, f)!, File.ReadAllBytes(f));
    }

    // --- petite médaille : une case de la planche commune --------------------------------------------------
    static string PatchPlanche(string nom) => Path.Combine(Mod.Dossier!, "patches", $"planche_{nom}.json");
    static string ImagePlanche(string nom) => $"images/planche_{nom}.png";

    /// Réduit la médaille à 32 x 32 dans une case libre de face_icon.xi, et la donne au Yo-kai. Un .xi : rien à faire.
    public static void PetiteMedaille(string nom, string fichier)
    {
        if (!Path.GetExtension(fichier).Equals(".png", StringComparison.OrdinalIgnoreCase)) return;
        Apparence.Ecrire(ImagePlanche(nom), Reduire(fichier, 32));
        var (x, y) = CasePlanche(Numero(nom));
        var patchs = new JsonArray();
        foreach (string planche in Noms.Langues().Select(l => $"data/menu/face_icon/{l}/face_icon.xi").Prepend("data/menu/face_icon/face_icon.xi")
                     .Where(p => Array.BinarySearch(Rom.Fichiers, p, StringComparer.Ordinal) >= 0))
            patchs.Add(new JsonObject { ["image"] = planche, ["png"] = ImagePlanche(nom), ["x"] = x * 32, ["y"] = y * 32, ["w"] = 32, ["h"] = 32 });
        Directory.CreateDirectory(Path.GetDirectoryName(PatchPlanche(nom))!);
        File.WriteAllText(PatchPlanche(nom), patchs.ToJsonString(new JsonSerializerOptions { WriteIndented = true, Encoder = JavaScriptEncoder.UnsafeRelaxedJsonEscaping }) + "\n");
        if (Table("data/res/character/chara_base_") is not { } b) return;
        var ligne = Lignes(b, "CHARA_BASE_YOKAI_INFO", 0, IdBase(nom));
        b.Modifier(ligne, 11, (uint)x);
        b.Modifier(ligne, 12, (uint)y);
    }

    /// De nouveau celle du Yo-kai de départ.
    public static void RetirerPetiteMedaille(string nom)
    {
        foreach (string f in new[] { PatchPlanche(nom), Path.Combine(Mod.Dossier!, ImagePlanche(nom)) }.Where(File.Exists)) File.Delete(f);
        if (Table("data/res/character/chara_base_") is not { } b || !Apparence.DuMod(Mod.Dossier).TryGetValue(nom, out var comme)) return;
        if (Lignes(b, "CHARA_BASE_YOKAI_INFO", 0, IdBase(comme)).FirstOrDefault() is not { } depart) return;
        var ligne = Lignes(b, "CHARA_BASE_YOKAI_INFO", 0, IdBase(nom));
        b.Modifier(ligne, 11, depart.Valeurs[11]);
        b.Modifier(ligne, 12, depart.Valeurs[12]);
    }

    static byte[] Reduire(string fichier, int cote)
    {
        using var f = File.OpenRead(fichier);
        var image = BitmapFrame.Create(f, BitmapCreateOptions.PreservePixelFormat, BitmapCacheOption.OnLoad);
        var dessin = new DrawingVisual();
        RenderOptions.SetBitmapScalingMode(dessin, BitmapScalingMode.HighQuality);
        using (var c = dessin.RenderOpen()) c.DrawImage(image, new Rect(0, 0, cote, cote));
        var petite = new RenderTargetBitmap(cote, cote, 96, 96, PixelFormats.Pbgra32);
        petite.Render(dessin);
        var png = new PngBitmapEncoder();
        png.Frames.Add(BitmapFrame.Create(petite));
        using var m = new MemoryStream();
        png.Save(m);
        return m.ToArray();
    }

    // --- Yo-kai ajoutés par le mod ----------------------------------------------------------------------
    /// Le nom de fichiers d'un Yo-kai ajouté par le mod en cours. null : c'est un Yo-kai du jeu.
    public static string? Ajoute(uint fiche) => Apparence.DuMod(Mod.Dossier).Keys.FirstOrDefault(n => IdFiche(n) == fiche);

    /// Fait connaître leurs noms à tout l'éditeur. À refaire quand le mod change ou qu'un nom change.
    public static void NommerAjouts()
    {
        var noms = new List<Nom>();
        var ajouts = Apparence.DuMod(Mod.Dossier).Keys;
        if (ajouts.Count == 0) { Noms.Locaux(noms); return; }
        var textes = Tables("chara").FirstOrDefault(d => d.Chemin!.EndsWith($"_{Noms.Langue}.cfg.bin"));
        foreach (string nom in ajouts)
        {
            string s = textes != null && Lignes(textes, "NOUN_INFO", 0, CfgBin.Crc("name_" + nom)).FirstOrDefault() is { } l
                ? Noms.Propre(textes.Cfg.Texte(l.Valeurs[5]) ?? nom) : nom;
            noms.Add(new Nom(IdFiche(nom), "yokai", s));
            noms.Add(new Nom(IdBase(nom), "base", s));
        }
        Noms.Locaux(noms);
    }

    /// Retire du mod ses lignes et ses fichiers. Les tables restent à enregistrer.
    public static void Supprimer(string nom)
    {
        if (Apparence.DuMod(Mod.Dossier).FirstOrDefault(a => a.Value == nom).Key is { } autre)
            throw new InvalidOperationException($"{Noms.Trouver(IdFiche(autre), "yokai")?.Texte ?? autre} a été créé à partir de lui et reprend ses fichiers : supprime-le d'abord.");
        void Retirer(Document? doc, string ligne, int colonne, uint id)
        {
            if (doc != null) foreach (var l in Lignes(doc, ligne, colonne, id)) doc.Retirer(l);
        }
        foreach (var c in copies) Retirer(Table(c.Debut), c.Ligne, c.Colonne, c.Fiche ? IdFiche(nom) : IdBase(nom));
        foreach (var t in textes)
            foreach (var doc in Tables(t.table))
                Retirer(doc, t.ligne, 0, CfgBin.Crc(t.table switch { "chara" => "name_" + nom, "chara_desc" => "desc_" + nom, _ => "join_" + nom[1..] }));
        foreach (string f in Apparence.Tous(nom).Append(PatchPlanche(nom)).Where(File.Exists)) File.Delete(f);
        Apparence.Desinscrire(nom);
        NommerAjouts();
    }
}
