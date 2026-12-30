using System.IO;

namespace YokaiWatch3Editor.Core;

/// Les gabarits de Yo-kai (data/template/yokai) : un personnage complet, dessiné pour l'éditeur. Il remplace ce que
/// l'utilisateur n'a pas fourni. Faits par tools/gabarits/faire_gabarits.py : rien n'y vient du jeu.
public static class Gabarits
{
    /// Emplacement -> fichier. Pas de « texture » : elle est dans le modèle ; texture.png est là pour être repeinte.
    static readonly Dictionary<string, string> noms = new()
    {
        ["modele"] = "y000000_p00.xc", ["visage"] = "visage.png", ["medaille"] = "medaille.png", ["portrait"] = "portrait.xa", ["grande"] = "grande.xr",
    };

    /// Dans le projet comme dans le kit : cherché en remontant depuis l'éditeur. null : gabarits absents.
    public static readonly string? Dossier = Chercher();

    static string? Chercher()
    {
        for (var d = new DirectoryInfo(AppContext.BaseDirectory); d != null; d = d.Parent)
        {
            string p = Path.Combine(d.FullName, "data", "template", "yokai");
            if (File.Exists(Path.Combine(p, noms["modele"]))) return p;
        }
        return null;
    }

    /// Le gabarit de cet emplacement. null : il n'y en a pas.
    public static string? De(string cle) =>
        Dossier != null && noms.TryGetValue(cle, out var f) && Path.Combine(Dossier, f) is var chemin && File.Exists(chemin) ? chemin : null;

    /// Animations et caméras. Elles désignent les os du modèle gabarit : à ne donner qu'avec lui.
    public static List<string> Mouvements() => Dossier == null ? []
        : Directory.GetFiles(Dossier).Where(f => Apparence.DestinationMouvement("y813000", f) != null).Order().ToList();

    /// Ce fichier du mod est-il un gabarit, intact ?
    public static bool Est(string fichier, string? gabarit) =>
        gabarit != null && new FileInfo(fichier) is { Exists: true } f && f.Length == new FileInfo(gabarit).Length
        && File.ReadAllBytes(fichier).AsSpan().SequenceEqual(File.ReadAllBytes(gabarit));

    /// Les animations gabarits déjà rangées dans le mod pour ce Yo-kai.
    public static List<string> MouvementsRanges(string nom) => Mod.Dossier is not { } m ? []
        : Mouvements().Select(g => (g, f: Path.Combine(m, Apparence.DestinationMouvement(nom, g)!.Replace('/', '\\')))).Where(x => Est(x.f, x.g)).Select(x => x.f).ToList();
}
