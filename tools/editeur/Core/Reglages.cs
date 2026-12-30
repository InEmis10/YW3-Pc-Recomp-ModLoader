using System.IO;
using System.Text.Json;

namespace YokaiWatch3Editor.Core;

/// Réglages de l'éditeur, dans editeur.json à côté de l'exe.
public sealed class Reglages
{
    public string DossierJeu { get; set; } = "";
    public string DossierMod { get; set; } = "";
    public string DossierExport { get; set; } = "";
    public string DernierOutil { get; set; } = "";
    public bool MenuReplie { get; set; }
    public bool MontrerNoms { get; set; } = true;

    static string Fichier => Path.Combine(AppContext.BaseDirectory, "editeur.json");
    public static Reglages Actuels { get; private set; } = new();

    public static void Charger(string[] args)
    {
        try { Actuels = JsonSerializer.Deserialize<Reglages>(File.ReadAllText(Fichier)) ?? new(); }
        catch (Exception e) when (e is IOException or JsonException) { } // premier lancement
        int i = Array.IndexOf(args, "--jeu");
        if (i >= 0 && i + 1 < args.Length) Actuels.DossierJeu = args[i + 1].Replace('/', '\\');
        if (Actuels.DossierJeu.Length == 0)
        {
            string bureau = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.Desktop), "YKW3-PC-Builder");
            if (Directory.Exists(bureau)) Actuels.DossierJeu = bureau;
        }
    }

    public static void Enregistrer()
    {
        try { File.WriteAllText(Fichier, JsonSerializer.Serialize(Actuels, new JsonSerializerOptions { WriteIndented = true })); }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException) { } // dossier protégé : réglages perdus, rien de grave
    }
}
