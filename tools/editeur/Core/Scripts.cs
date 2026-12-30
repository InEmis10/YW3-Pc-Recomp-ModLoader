using System.IO;

namespace YokaiWatch3Editor.Core;

/// Un usage d'un script Python (donnees/scripts.txt).
public sealed record Script(string Fichier, string Titre, string Arguments, string Ecrit, string Aide)
{
    public string Detail => $"{Fichier} {Arguments}".Trim();

    /// data/scripts du projet, ou outils/ du kit : cherché en remontant depuis l'éditeur.
    public static string? Dossier()
    {
        for (var d = new DirectoryInfo(AppContext.BaseDirectory); d != null; d = d.Parent)
            foreach (string p in new[] { Path.Combine("data", "scripts"), "outils" })
                if (File.Exists(Path.Combine(d.FullName, p, "tables.py"))) return Path.Combine(d.FullName, p);
        return null;
    }

    /// Seulement ceux qui sont là : le kit n'en contient qu'une partie.
    public static List<Script> Lire(string dossier) =>
        File.ReadLines(Champs.Donnees("scripts.txt")).Where(l => l.Length > 0 && l[0] != '#').Select(l => l.Split('|').Select(x => x.Trim()).ToArray())
            .Where(p => p.Length == 5 && File.Exists(Path.Combine(dossier, p[0]))).Select(p => new Script(p[0], p[1], p[2], p[3], p[4])).ToList();
}
