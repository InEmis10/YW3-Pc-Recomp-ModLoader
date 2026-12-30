using System.Globalization;
using System.IO;
using System.Text;
using System.Text.RegularExpressions;

namespace YokaiWatch3Editor.Core;

/// Ce que désigne un identifiant. Numero : 0, ou le « #2 » qui départage deux fiches du même nom.
public sealed record Nom(uint Id, string Sorte, string Texte, int Numero = 0)
{
    public string Complet => Numero > 0 ? $"{Texte} #{Numero}" : Texte;
    /// Pour un patch ou une CExpression : "item:Riz à la prune".
    public string Reference => $"{Sorte}:{Texte}" + (Numero > 0 ? $"#{Numero}" : "");
}

/// CRC32 -> nom, lu dans la ROM : Yo-kai, objets, attaques, capacités, textes, cartes, fichiers du jeu.
public static partial class Noms
{
    /// (sorte, nom affiché) des listes que l'on peut parcourir.
    public static readonly (string cle, string nom)[] Sortes =
    [
        ("yokai", "Yo-kai (fiche de combat)"), ("base", "Yo-kai et personnages (apparence)"), ("item", "Objets"), ("skill", "Attaques"),
        ("ability", "Capacités"), ("carte", "Cartes"), ("combat", "Combats"), ("quete", "Quêtes"), ("scene", "Scènes du jeu"), ("drapeau", "Drapeaux et combats connus"), ("texte", "Textes"), ("fichier", "Fichiers et dossiers du jeu"),
    ];
    static readonly HashSet<string> references = ["yokai", "base", "item", "skill", "ability"];

    static Dictionary<uint, List<Nom>> parId = [];
    static Dictionary<string, List<Nom>> parReference = [];
    public static string Langue { get; private set; } = "fr";
    public static bool Prets { get; private set; }

    /// Ceux que le mod en cours ajoute au jeu : remplacés d'un bloc, car d'autres fils lisent les noms.
    static volatile List<Nom> locaux = [];
    public static void Locaux(List<Nom> noms) => locaux = noms;
    public static int Nombre => parId.Count;
    /// Les scènes (ev10_2200...) et le début de leur texte : lues après le reste, dans un fil à part.
    static volatile List<Nom> scenes = [];
    static Task? lectureScenes;
    public static Task LireScenes() => lectureScenes ??= Task.Run(() =>
    {
        const string debut = "seq/event/";
        var l = new List<Nom>();
        foreach (string f in Rom.Fichiers.Where(f => f.StartsWith(debut, StringComparison.Ordinal)))
        {
            string nom = f[debut.Length..].Split('.')[0];
            if (!Scene().IsMatch(nom)) continue;
            string dit = "sans texte";
            if (Table($"data/txt/ev/{Langue}/{nom}_{Langue}.cfg.bin") is { } t)
                foreach (var g in t.Lignes)
                    if (g.Valeurs.Length > 2 && g.Type(2) == TypeValeur.Texte && t.Texte(g.Valeurs[2]) is { Length: > 0 } s) { dit = Propre(s); break; }
            l.Add(new Nom(CfgBin.Crc(nom), "scene", $"{nom} : {dit}"));
        }
        scenes = l;
    });
    [GeneratedRegex(@"^ev\d\d_\d{4}$")] private static partial Regex Scene();

    /// Combat -> sa carte ; 0 : il peut se lancer partout.
    public static Dictionary<uint, uint> CarteDuCombat { get; private set; } = [];

    /// Le nom d'un identifiant, celui de `sorte` d'abord. Les petits nombres n'en sont pas.
    public static Nom? Trouver(uint id, string? sorte = null)
    {
        if (id < 0x10000 || id > 0xFFFF0000) return null;
        if (sorte == "scene") return scenes.Find(n => n.Id == id);
        if (parId.TryGetValue(id, out var l)) return l.Find(n => n.Sorte == sorte) ?? l[0];
        return locaux.Find(n => n.Id == id);
    }

    public static IEnumerable<Nom> Liste(string sorte) => sorte == "scene" ? scenes : parId.Values.SelectMany(l => l).Concat(locaux).Where(n => n.Sorte == sorte);

    /// "item:Riz à la prune", "yokai:Jibanyan#2" -> identifiant.
    public static bool EstReference(string s) => s.IndexOf(':') is > 0 and int p && references.Contains(s[..p]);
    public static uint Reference(string s)
    {
        int p = s.IndexOf(':'), d = s.LastIndexOf('#'), n = 1;
        if (d > p && int.TryParse(s[(d + 1)..], out int lu)) { n = lu; s = s[..d]; }
        string cle = s[..p] + ":" + Normaliser(s[(p + 1)..]);
        if (locaux.Find(x => x.Sorte + ":" + Normaliser(x.Texte) == cle && x.Numero == (d > p ? n : 0)) is { } ajoute) return ajoute.Id;
        if (!parReference.TryGetValue(cle, out var l)) throw new FormatException($"« {s} » : nom inconnu" + (Prets ? "" : " (noms encore en lecture)"));
        if (n < 1 || n > l.Count) throw new FormatException($"« {s} » : il n'y a que {l.Count} fiche(s) de ce nom");
        return l[n - 1].Id;
    }

    /// Comme normalize_name (lanceur) : majuscules, accents et ponctuation ne comptent pas.
    public static string Normaliser(string s)
    {
        s = Balise().Replace(s, "").Replace("œ", "oe").Replace("Œ", "oe").Replace("æ", "ae").Replace("Æ", "ae").Replace("ß", "ss");
        var o = new StringBuilder();
        foreach (char c in s.Normalize(NormalizationForm.FormD))
        {
            if (CharUnicodeInfo.GetUnicodeCategory(c) == UnicodeCategory.NonSpacingMark) continue;
            if (char.IsLetterOrDigit(c) || c > 0x2FFF) o.Append(char.ToLowerInvariant(c));
            else if (o.Length > 0 && o[^1] != '_') o.Append('_');
        }
        return o.ToString().TrimEnd('_');
    }

    [GeneratedRegex("<[^>]*>")] private static partial Regex Balise();
    [GeneratedRegex(@"\[([^/\]]*)/[^\]]*\]")] private static partial Regex Lecture(); // [texte/prononciation]
    [GeneratedRegex(@"\{0x([0-9a-f]{8})u, 0x([0-9a-f]{8})u, (\d+), \{0x([0-9a-f]{8})u[^}]*\}, \{(\d+)[^}]*\}\}")] private static partial Regex Combat();
    [GeneratedRegex(@"#define YW3_(\w+)\s+0x([0-9a-fA-F]{8})u?\b")] private static partial Regex Macro();

    public static string Propre(string s) => Lecture().Replace(Balise().Replace(s, ""), "$1").Replace("\\n", " ").Trim();

    // --- lecture (dans un fil à part) ------------------------------------------------------------------
    sealed record Genre(string Sorte, string Table, string[] Lignes, int ColNom, string Textes);
    static readonly Genre[] genres =
    [
        new("base", "data/res/character/chara_base_", ["CHARA_BASE_YOKAI_INFO", "CHARA_BASE_INFO"], 4, "chara"),
        new("yokai", "data/res/character/chara_param_", ["CHARA_PARAM_INFO"], -1, "chara"),
        new("item", "data/res/item/item_config_", [], 1, "item"),
        new("skill", "data/res/skill/skill_config_", ["SKILL_CONFIG_INFO"], 3, "skill"),
        new("ability", "data/res/skill/chara_ability_", ["CHARA_ABILITY_CONFIG_INFO"], 1, "chara_ability"),
        new("quete", "data/res/quest/quest_config_", ["QUEST_CONFIG"], 5, "quest_title"),
    ];

    /// Le fichier d'une table dont le nom finit par un numéro de version, comme "data/res/item/item_config_".
    public static string? CheminTable(string debut) =>
        Rom.Fichiers.FirstOrDefault(f => f.StartsWith(debut, StringComparison.Ordinal) && f.EndsWith(".cfg.bin") && char.IsDigit(f[debut.Length]));

    /// Où sont les fiches d'une sorte de nom. `lignes` vide : toutes.
    public static (string chemin, string[] lignes)? TableDe(string sorte) =>
        Array.Find(genres, g => g.Sorte == sorte) is { } g && CheminTable(g.Table) is { } c ? (c, g.Lignes) : null;

    static CfgBin? Table(string chemin)
    {
        try { return Rom.Lire(chemin) is { } b ? CfgBin.Lire(b) : null; }
        catch (FormatException) { return null; }
    }

    public static IEnumerable<string> Langues() => Rom.Fichiers.Where(f => f.StartsWith("data/res/text/item_text_") && f.EndsWith(".cfg.bin"))
        .Select(f => f["data/res/text/item_text_".Length..^".cfg.bin".Length]);

    public static void Charger()
    {
        var langues = Langues().ToList();
        Langue = langues.Contains("fr") ? "fr" : langues.FirstOrDefault() ?? "fr";
        var ids = new Dictionary<uint, List<Nom>>();
        var refs = new Dictionary<string, List<Nom>>();
        void Ajouter(Nom n)
        {
            if (!ids.TryGetValue(n.Id, out var l)) ids[n.Id] = l = [];
            if (!l.Exists(x => x.Sorte == n.Sorte)) l.Add(n);
        }

        // textes d'abord : ils servent à nommer les fiches
        var textes = new Dictionary<uint, string>();
        string fin = $"_{Langue}.cfg.bin";
        foreach (string f in Rom.Fichiers.Where(f => f.StartsWith("data/res/text/") && f.EndsWith(fin)))
            if (Table(f) is { } t)
                foreach (var l in t.Lignes)
                {
                    int col = t.Nom(l) == "NOUN_INFO" ? 5 : 2;
                    if (l.Valeurs.Length > col && l.Type(0) == TypeValeur.Entier && l.Type(col) == TypeValeur.Texte && t.Texte(l.Valeurs[col]) is { Length: > 0 } s)
                        textes.TryAdd(l.Valeurs[0], Propre(s));
                }

        var bases = new Dictionary<uint, uint>();
        var fiches = new List<Nom>();
        foreach (var g in genres)
        {
            if (CheminTable(g.Table) is not { } chemin || Table(chemin) is not { } t) continue;
            var vus = new Dictionary<string, List<Nom>>();
            foreach (var l in t.Lignes)
            {
                string nom = t.Nom(l);
                if (g.Lignes.Length > 0 ? !g.Lignes.Contains(nom) : l.Valeurs.Length < 15) continue;
                if (l.Valeurs.Length < 5 || l.Type(0) != TypeValeur.Entier) continue;
                if (nom == "CHARA_BASE_YOKAI_INFO") bases.TryAdd(l.Valeurs[0], l.Valeurs[4]);
                uint cle = g.ColNom >= 0 ? l.Valeurs[g.ColNom] : bases.GetValueOrDefault(l.Valeurs[1]);
                if (!textes.TryGetValue(cle, out var s) || s.Length == 0) continue;
                string n = Normaliser(s);
                if (!vus.TryGetValue(n, out var liste)) vus[n] = liste = [];
                if (!liste.Exists(x => x.Id == l.Valeurs[0])) liste.Add(new Nom(l.Valeurs[0], g.Sorte, s));
            }
            foreach (var (n, liste) in vus)
            {
                if (liste.Count > 1) for (int i = 0; i < liste.Count; i++) liste[i] = liste[i] with { Numero = i + 1 };
                refs[g.Sorte + ":" + n] = liste;
                fiches.AddRange(liste);
            }
        }
        // ordre de préférence quand le champ ne dit rien : fiche de combat, objet, attaque, capacité, apparence
        string[] ordre = ["yokai", "item", "skill", "ability", "base"];
        foreach (var f in fiches.OrderBy(f => Array.IndexOf(ordre, f.Sorte))) Ajouter(f);

        foreach (string carte in Rom.Fichiers.Where(f => f.StartsWith("data/map/")).Select(f => f.Split('/')[2]).Distinct())
        {
            uint id = CfgBin.Crc(carte);
            Ajouter(new Nom(id, "carte", textes.TryGetValue(id, out var s) ? $"{s} ({carte})" : carte));
        }
        foreach (string h in new[] { "yw3_flags.h", "yw3_battles.h" })
            if (File.Exists(Champs.Donnees(h)))
                foreach (Match m in Macro().Matches(File.ReadAllText(Champs.Donnees(h))))
                    Ajouter(new Nom(Convert.ToUInt32(m.Groups[2].Value, 16), "drapeau", m.Groups[1].Value));
        // "{0x59653864u, 0x00000000u, 1, {0x8521ebeau}, {0}}" : combat, carte, nombre d'ennemis, Yo-kai, niveaux
        var cartesCombats = new Dictionary<uint, uint>();
        if (File.Exists(Champs.Donnees("yw3_battles.h")))
            foreach (Match m in Combat().Matches(File.ReadAllText(Champs.Donnees("yw3_battles.h"))))
            {
                uint id = Convert.ToUInt32(m.Groups[1].Value, 16), carte = Convert.ToUInt32(m.Groups[2].Value, 16), chef = Convert.ToUInt32(m.Groups[4].Value, 16);
                int nb = int.Parse(m.Groups[3].Value), niveau = int.Parse(m.Groups[5].Value);
                string qui = ids.TryGetValue(chef, out var l) && l.Find(n => n.Sorte == "yokai") is { } y ? y.Texte : $"Combat {id:x8}";
                string ou = carte == 0 ? "partout" : ids.TryGetValue(carte, out var c) && c.Find(n => n.Sorte == "carte") is { } k ? k.Texte : "carte inconnue";
                cartesCombats[id] = carte;
                Ajouter(new Nom(id, "combat", $"{qui}{(niveau > 0 ? $" niv. {niveau}" : "")}{(nb > 1 ? $" +{nb - 1}" : "")} - {ou}"));
            }
        CarteDuCombat = cartesCombats;
        foreach (var (id, s) in textes) Ajouter(new Nom(id, "texte", s));
        foreach (string f in Rom.Fichiers)
        {
            string[] p = f.Split('/');
            for (int i = 0; i < p.Length; i++)
            {
                string s = i < p.Length - 1 ? p[i] : p[i].Split('.')[0];
                Ajouter(new Nom(CfgBin.Crc(s), "fichier", s));
            }
        }
        (parId, parReference, Prets) = (ids, refs, true);
    }

    /// Nom affiché de la carte d'un chemin (data/res/map/t101g00/...), vide s'il n'y en a pas.
    public static string CarteDe(string chemin)
    {
        foreach (string p in chemin.Split('/'))
            if (p.Length >= 7 && char.IsDigit(p[1]) && Trouver(CfgBin.Crc(p), "carte") is { Sorte: "carte" } n && n.Texte != p) return n.Texte;
        return "";
    }
}
