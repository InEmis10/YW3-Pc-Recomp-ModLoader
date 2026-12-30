using System.IO;
using System.Text.RegularExpressions;

namespace YokaiWatch3Editor.Core;

/// Une colonne d'une ligne : son nom (champs.txt), et ce que data/colonnes.txt en sait.
public sealed record Champ(int Numero, string Nom, string? Colonne, bool Hexa, string Aide, IReadOnlyDictionary<int, string> Valeurs, string? Sorte)
{
    /// La valeur est le numéro d'une ligne de ce nom, dans la même table ("numéro de la ligne ENCOUNT_CHARA").
    public string? LigneLiee => Champs.LigneCitee().Match(Aide) is { Success: true } m ? m.Groups[1].Value : null;
}

public static partial class Champs
{
    static readonly Dictionary<string, List<(string nom, bool hexa)>> tags = [];
    static readonly Dictionary<string, Dictionary<int, (string nom, Dictionary<int, string> valeurs, string aide)>> colonnes = [];
    static readonly System.Collections.Concurrent.ConcurrentDictionary<(string, int), Champ> cache = []; // lu aussi par la recherche, dans un autre fil
    static readonly Dictionary<int, string> aucune = [];

    /// Les tables qui ont un nom court ("yokai" = data/res/character/chara_param_*.cfg.bin).
    public static readonly List<(string nom, string chemin)> Tables = [];

    public static string Donnees(string fichier) => Path.Combine(AppContext.BaseDirectory, "donnees", fichier);

    public static void Charger()
    {
        List<(string, bool)>? champs = null;
        foreach (string l in File.ReadLines(Donnees("champs.txt")).Select(x => x.Trim()))
        {
            if (l.Length == 0 || l[0] == '#' || l.EndsWith('[') || l == "]") continue;
            if (l == ")") champs = null;
            else if (champs == null) { if (l.EndsWith(" (")) tags[l[..^2]] = champs = []; }
            else if (l.LastIndexOf('|') is > 0 and int b) champs.Add((l[..b], l[(b + 1)..] == "True"));
        }

        string[] lignes = [];
        foreach (string brut in File.ReadLines(Donnees("colonnes.txt")))
        {
            string[] deux = brut.Split(" : ", 2);
            string[] mots = deux[0].Split(' ', StringSplitOptions.RemoveEmptyEntries);
            if (mots.Length == 0 || mots[0][0] == '#') continue;
            if (mots[0] == "table") Tables.Add((mots[1], mots[3]));
            else if (mots[0] == "ligne") lignes = mots[1..];
            else if (int.TryParse(mots[0], out int col))
            {
                var valeurs = new Dictionary<int, string>();
                int n = 0;
                if (mots.Length > 2)
                    foreach (string v in mots[2].Trim('{', '}').Split('|'))
                    {
                        int egal = v.IndexOf('=');
                        if (egal >= 0) n = int.Parse(v[..egal]);
                        valeurs[n++] = v[(egal + 1)..];
                    }
                foreach (string l in lignes)
                {
                    if (!colonnes.TryGetValue(l, out var d)) colonnes[l] = d = [];
                    string aide = (deux.Length > 1 ? deux[1] : "") + (mots[1].EndsWith('?') ? " (rôle probable)" : "");
                    d[col] = (mots[1].TrimEnd('?'), valeurs, aide);
                }
            }
        }
    }

    public static Champ De(string ligne, int col)
    {
        if (cache.TryGetValue((ligne, col), out var c)) return c;
        (string nom, bool hexa) tag = tags.TryGetValue(ligne, out var t) && col < t.Count ? t[col] : ($"Champ{col}", false);
        bool connue = colonnes.TryGetValue(ligne, out var d) & (d != null && d.ContainsKey(col));
        var info = connue ? d![col] : default;
        bool inconnu = tag.nom.StartsWith("Unk") || tag.nom.StartsWith("Champ");
        string nom = inconnu && connue ? info.nom : tag.nom;
        return cache[(ligne, col)] = new Champ(col, nom, connue ? info.nom : null, tag.hexa, connue ? info.aide : "",
            connue ? info.valeurs : aucune, Sorte(nom, connue ? info.aide : ""));
    }

    /// La sorte d'identifiant qu'un champ désigne sans doute, pour départager deux noms et choisir la bonne liste.
    static string? Sorte(string nom, string aide)
    {
        if (Reference().Match(aide) is { Success: true } m) return m.Groups[1].Value;
        bool A(params string[] mots) => mots.Any(x => nom.Contains(x, StringComparison.OrdinalIgnoreCase));
        if (A("Text", "NameID", "Desc", "Dialog")) return "texte";
        if (A("BaseID")) return "base";
        if (A("ParamID", "Yokai", "YoukaiID")) return "yokai";
        if (A("Item", "objet")) return "item";
        if (A("Ability")) return "ability";
        if (A("Skill", "AttackID", "TechniqueID", "InspiritID", "GuardID", "Soultimate")) return "skill";
        if (A("MapID")) return "carte";
        if (A("Flag")) return "drapeau";
        return null;
    }

    [GeneratedRegex("numéro de .*ligne ([A-Z][A-Z_]{4,})")] internal static partial Regex LigneCitee();
    [GeneratedRegex("\"(yokai|base|item|skill|ability):")] private static partial Regex Reference();
}
