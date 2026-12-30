using System.IO;
using System.Text.Encodings.Web;
using System.Text.Json;

namespace YokaiWatch3Editor.Core;

/// Le mod en cours : le dossier où les outils enregistrent. Le lanceur applique ses patches\ à chaque lancement
/// du jeu : il fabrique lui-même les .cfg.bin et .pck modifiés, au bon chemin (Data\mods\yw3\~patches\include).
public static class Mod
{
    /// Les mods installés dans le jeu.
    public static string Racine => Path.Combine(Reglages.Actuels.DossierJeu, "Data", "mods", "yw3");

    public static string? Dossier => Reglages.Actuels.DossierMod is { Length: > 0 } d && Directory.Exists(d) ? d : null;
    public static string? Nom => Dossier is { } d ? Path.GetFileName(d) : null;
    public static bool Desactive => Dossier is { } d && File.Exists(Path.Combine(d, "disabled"));
    /// Faux pour un dossier du projet (mods/<nom>), que « deploy » doit d'abord copier.
    public static bool DansLeJeu => Dossier is { } d && string.Equals(Path.GetDirectoryName(d), Racine, StringComparison.OrdinalIgnoreCase);

    public static List<string> Installes() => !Directory.Exists(Racine) ? []
        : Directory.GetDirectories(Racine).Select(d => Path.GetFileName(d)).Where(n => !n.StartsWith('~')).OrderBy(n => n).ToList();

    public static void Choisir(string dossier)
    {
        Reglages.Actuels.DossierMod = dossier.TrimEnd('\\', '/');
        Reglages.Enregistrer();
    }

    /// Crée Data\mods\yw3\<nom> avec son info.json, et le choisit.
    public static void Creer(string nom)
    {
        string n = Noms.Normaliser(nom);
        if (n.Length == 0 || n.Any(c => c > 'z')) throw new InvalidOperationException("Donne un nom avec des lettres et des chiffres.");
        if (Reglages.Actuels.DossierJeu.Length == 0) throw new InvalidOperationException("Choisis d'abord le dossier du jeu.");
        string d = Path.Combine(Racine, n);
        if (Directory.Exists(d)) throw new InvalidOperationException($"« {n} » existe déjà : choisis-le dans la liste.");
        Directory.CreateDirectory(Path.Combine(d, "patches"));
        var info = new Dictionary<string, string> { ["Author"] = "", ["Version"] = "1.0", ["Description"] = nom.Trim() };
        File.WriteAllText(Path.Combine(d, "info.json"),
            JsonSerializer.Serialize(info, new JsonSerializerOptions { WriteIndented = true, Encoder = JavaScriptEncoder.UnsafeRelaxedJsonEscaping }));
        Choisir(d);
    }

    /// "data/res/map/t101g00/t101g00.pck" + "t101g00_enc_0.cfg.bin" -> "map_t101g00_t101g00.pck__t101g00_enc_0.json" :
    /// un fichier par table, toujours le même.
    public static string NomPatch(string chemin, string? interieur)
    {
        string s = chemin.StartsWith("data/res/") ? chemin[9..] : chemin.StartsWith("data/") ? chemin[5..] : chemin;
        return (s.Replace('/', '_') + (interieur != null ? "__" + interieur : "")).Replace(".cfg.bin", "") + ".json";
    }

    public static string? CheminPatch(string chemin, string? interieur) =>
        Dossier is { } d ? Path.Combine(d, "patches", NomPatch(chemin, interieur)) : null;

    /// Les tables que l'éditeur a changées dans ce mod.
    public static IEnumerable<(string chemin, string? interieur)> Tables()
    {
        if (Dossier is not { } d) yield break;
        foreach (string f in Patchs())
        {
            JsonElement j;
            try { j = JsonDocument.Parse(File.ReadAllText(Path.Combine(d, "patches", f))).RootElement; }
            catch (Exception x) when (x is JsonException or IOException) { continue; } // écrit à la main : le lanceur dira ce qui ne va pas
            if (j.ValueKind != JsonValueKind.Object || !j.TryGetProperty("outil", out _) || !j.TryGetProperty("file", out var chemin)) continue;
            yield return (chemin.GetString()!, j.TryGetProperty("inner", out var i) ? i.GetString() : null);
        }
    }

    public static HashSet<string> Patchs()
    {
        string? p = Dossier is { } d ? Path.Combine(d, "patches") : null;
        return p == null || !Directory.Exists(p) ? [] : Directory.GetFiles(p, "*.json").Select(f => Path.GetFileName(f)).ToHashSet(StringComparer.OrdinalIgnoreCase);
    }
}
