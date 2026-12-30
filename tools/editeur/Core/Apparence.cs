using System.IO;
using System.Text;
using System.Text.RegularExpressions;

namespace YokaiWatch3Editor.Core;

/// Un fichier d'un Yo-kai, choisi par l'utilisateur. {0} : le nom de fichiers du Yo-kai (y813000).
/// `Interne` : le PNG remplace cette image rangée dans l'archive.
public sealed record Emplacement(string Cle, string Nom, string Aide, string[] Chemins, string Interne = "", bool Png = false, bool Brut = true)
{
    public string Extension => Path.GetExtension(Chemins[0]);
    public string Filtre
    {
        get
        {
            string tout = string.Join(";", (Png ? new[] { "*.png" } : []).Concat(Brut ? ["*" + Extension] : []));
            return $"{Nom} ({tout})|{tout}";
        }
    }
}

/// Les fichiers des Yo-kai que le mod ajoute : rangés dans include\ et images\, aux mêmes endroits que ceux du
/// jeu. Ce qui n'est pas fourni est repris d'un autre Yo-kai, dit par apparences.txt (lu par le chargeur et le lanceur).
public static partial class Apparence
{
    public static readonly Emplacement[] Emplacements =
    [
        new("modele", "Modèle 3D", "Un .xc du jeu : le modèle et ses textures", ["data/character/{0}/{0}_p00.xc"]),
        new("texture", "Texture du modèle", "Un PNG, pour changer les couleurs sans changer le modèle (000.xi de son .xc)", ["data/character/{0}/{0}_p00.xc"], "000", true, false),
        new("visage", "Visage", "PNG de 64 x 64, ou .xi", ["data/menu/face_icon/{0}.xi"], "", true),
        new("medaille", "Médaille", "PNG de 64 x 64, ou .xi. Le PNG sert aussi pour la petite médaille des listes", ["data/menu/medal_icon/{0}.xi", "data/menu/medal_icon/{1}/{0}.xi"], "", true),
        new("portrait", "Portrait", "PNG de 256 x 256 découpé comme celui du Yo-kai de départ, ou .xa", ["data/menu/bustup/{0}.xa"], "000", true),
        new("grande", "Grande médaille", "PNG de 256 x 256 découpé comme celui du Yo-kai de départ, ou .xr", ["data/menu/dx_medal/{0}.xr"], "000", true),
    ];

    [GeneratedRegex(@"^[a-z]\d{6}$")] private static partial Regex Forme();
    [GeneratedRegex(@"^(?:[a-z]\d{6})?(_p\d\d\w*)\.(xc|xv)$")] private static partial Regex Mouvement();

    // --- apparences.txt ----------------------------------------------------------------------------------
    static string? Liste(string? dossier) => dossier is { } d ? Path.Combine(d, "apparences.txt") : null;

    /// Yo-kai ajouté par le mod -> celui dont il reprend les fichiers.
    public static Dictionary<string, string> DuMod(string? dossier)
    {
        var d = new Dictionary<string, string>();
        if (Liste(dossier) is not { } f || !File.Exists(f)) return d;
        foreach (string l in File.ReadLines(f))
        {
            string[] p = l.Split('#')[0].ToLowerInvariant().Split('=', StringSplitOptions.TrimEntries);
            if (p.Length == 2 && Forme().IsMatch(p[0]) && Forme().IsMatch(p[1])) d[p[0]] = p[1];
        }
        return d;
    }

    public static void Inscrire(string nom, string comme, string note)
    {
        string f = Liste(Mod.Dossier)!;
        var lignes = File.Exists(f) ? File.ReadAllLines(f).ToList()
            : ["# Yo-kai ajoutés par ce mod = Yo-kai du jeu dont ils reprennent les fichiers que le mod ne fournit pas."];
        lignes.Add($"{nom} = {comme}   # {note.Replace('\n', ' ')}");
        File.WriteAllLines(f, lignes, new UTF8Encoding(false));
    }

    public static void Desinscrire(string nom)
    {
        string f = Liste(Mod.Dossier)!;
        if (!File.Exists(f)) return;
        var reste = File.ReadAllLines(f).Where(l => l.Split('=')[0].Trim().ToLowerInvariant() != nom).ToList();
        if (reste.All(l => l.TrimStart().StartsWith('#') || l.Trim().Length == 0)) File.Delete(f);
        else File.WriteAllLines(f, reste, new UTF8Encoding(false));
    }

    // --- fichiers choisis --------------------------------------------------------------------------------
    /// Vérifie que le fichier est bien ce que le jeu attend. null : c'est bon.
    public static string? Refus(string fichier, bool png)
    {
        string nom = Path.GetFileName(fichier);
        byte[] b = new byte[8];
        try
        {
            using var f = File.OpenRead(fichier);
            if (f.ReadAtLeast(b, 8, false) < 8) return $"{nom} est vide.";
        }
        catch (Exception x) when (x is IOException or UnauthorizedAccessException) { return $"{nom} : {x.Message}"; }
        if (png) return b.AsSpan().SequenceEqual((ReadOnlySpan<byte>)[0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A]) ? null : $"{nom} n'est pas une image PNG.";
        string voulu = Path.GetExtension(fichier).ToLowerInvariant() == ".xi" ? "IMGC" : "XPCK";
        return Encoding.ASCII.GetString(b, 0, 4) == voulu ? null
            : $"{nom} n'est pas au format du jeu ({voulu} attendu). Les formats .fbx, .obj, .dae ou .glb doivent d'abord être convertis avec un autre outil.";
    }

    static bool EstPng(string f) => Path.GetExtension(f).Equals(".png", StringComparison.OrdinalIgnoreCase);

    static IEnumerable<string> Remplir(string chemin, string nom) => chemin.Contains("{1}")
        ? Noms.Langues().Where(l => Rom.Fichiers.Contains($"data/menu/medal_icon/{l}/y152000.xi")).Select(l => string.Format(chemin, nom, l))
        : [string.Format(chemin, nom)];

    /// Où va ce fichier dans le mod : include\ tel quel, images\ pour un PNG (le lanceur le convertit).
    public static List<string> Destinations(Emplacement e, string nom, string fichier) => e.Chemins.SelectMany(c => Remplir(c, nom)).Select(c =>
        !EstPng(fichier) ? "include/" + c : "images/" + (e.Interne.Length > 0 ? $"{c}/{e.Interne}.png" : Path.ChangeExtension(c, ".png"))).ToList();

    /// Animations et caméras : "y152000_p10.xc" -> data/character/y813000/y813000_p10.xc. null : le nom ne dit pas laquelle.
    public static string? DestinationMouvement(string nom, string fichier) =>
        Mouvement().Match(Path.GetFileName(fichier).ToLowerInvariant()) is { Success: true } m && m.Groups[1].Value != "_p00"
            ? $"include/data/character/{nom}/{nom}{m.Groups[1].Value}.{m.Groups[2].Value}" : null;

    /// Copie un fichier choisi dans le mod, et retire l'autre forme du même (le PNG ou le fichier du jeu).
    public static void Ranger(Emplacement e, string nom, string fichier)
    {
        byte[] contenu = File.ReadAllBytes(fichier); // d'abord : ce peut être celui que l'on va retirer
        foreach (string f in Presents(e, nom).Where(f => e.Interne.Length == 0 || EstPng(f) == EstPng(fichier))) File.Delete(f);
        foreach (string d in Destinations(e, nom, fichier)) Ecrire(d, contenu);
    }

    public static void Ecrire(string destination, byte[] contenu)
    {
        string vers = Path.Combine(Mod.Dossier!, destination.Replace('/', '\\'));
        Directory.CreateDirectory(Path.GetDirectoryName(vers)!);
        File.WriteAllBytes(vers, contenu);
    }

    /// Les fichiers du mod déjà rangés à cet emplacement.
    public static List<string> Presents(Emplacement e, string nom) => Mod.Dossier is not { } m ? []
        : new[] { "x" + e.Extension, "x.png" }.Where(f => EstPng(f) ? e.Png : e.Brut).SelectMany(f => Destinations(e, nom, f))
            .Select(d => Path.Combine(m, d.Replace('/', '\\'))).Where(File.Exists).ToList();

    /// Tous les fichiers du mod qui portent ce nom (y813000), dans include\ et images\.
    public static List<string> Tous(string nom) => Mod.Dossier is not { } m ? []
        : new[] { "include", "images" }.Select(d => Path.Combine(m, d)).Where(Directory.Exists)
            .SelectMany(d => Directory.EnumerateFiles(d, "*", SearchOption.AllDirectories).Where(f => Path.GetRelativePath(d, f).Contains(nom, StringComparison.OrdinalIgnoreCase)))
            .Order().ToList();
}
