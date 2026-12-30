using System.Diagnostics;
using System.IO;
using System.Text;
using System.Windows;
using System.Windows.Media;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Un message du lanceur sur un mod. Genre : O (appliqué), A (attention), E (erreur).
public sealed record Message(char Genre, string Mod, string Texte)
{
    public string Titre => (Genre switch { 'E' => "Erreur", 'A' => "Attention", _ => "Appliqué" }) + " - " + (Mod == "*" ? "général" : Mod);
    public Brush Couleur => (Brush)Application.Current.FindResource(Genre switch { 'E' => "Erreur", 'A' => "Change", _ => "Ajoute" });
}

/// Ce que donneront les mods au prochain lancement : le lanceur applique leurs patchs sans démarrer le jeu.
public partial class ControleFenetre : Window
{
    readonly List<Message> messages;
    readonly string? nom = Mod.Nom; // le mod en cours peut changer pendant que la fenêtre est ouverte

    ControleFenetre(Window parent, List<Message> messages)
    {
        InitializeComponent();
        Owner = parent;
        this.messages = messages;
        Seul.IsChecked = Mod.DansLeJeu;
        Seul.Visibility = Mod.DansLeJeu ? Visibility.Visible : Visibility.Collapsed;
        Filtrer(this, null!);
    }

    /// Lance « YW3Mods.exe --patchs » et montre son rapport. Renvoie ce qui a empêché de le faire, sinon null.
    public static async Task<string?> Verifier(Window parent, string jeu)
    {
        string rapport = Path.Combine(jeu, "Data", "mods", "yw3_modloader_patchs.txt");
        var info = new ProcessStartInfo(Path.Combine(jeu, "YW3Mods.exe"), "--patchs")
        {
            WorkingDirectory = jeu, UseShellExecute = false, CreateNoWindow = true, RedirectStandardOutput = true, RedirectStandardError = true,
            StandardOutputEncoding = Encoding.UTF8,
        };
        using var p = Process.Start(info)!;
        var sortie = p.StandardOutput.ReadToEndAsync();
        string erreur = await p.StandardError.ReadToEndAsync();
        await p.WaitForExitAsync();
        // le journal passe aussi par la sortie d'erreur : seule la dernière ligne dit que tout a été fait
        if (!(await sortie).Contains("modifié(s)")) return $"Le lanceur n'a pas pu vérifier les mods (code {p.ExitCode}).\n{string.Join('\n', erreur.Trim().Split('\n').TakeLast(6))}";
        // le lanceur retire le rapport quand il n'a rien à dire
        var messages = !File.Exists(rapport) ? [] : File.ReadAllLines(rapport).Select(l => l.Split('\t', 3)).Where(c => c.Length == 3 && c[0].Length == 1)
            .Select(c => new Message(c[0][0], c[1], c[2])).ToList();
        new ControleFenetre(parent, messages).Show();
        return null;
    }

    void Filtrer(object sender, RoutedEventArgs e)
    {
        // un message général concerne aussi le mod en cours, un conflit est écrit chez l'un des deux mods
        var vus = messages.Where(m => Seul.IsChecked != true || m.Mod == nom || m.Genre != 'O' && (m.Mod == "*" || m.Texte.Contains(nom!)))
            .OrderBy(m => "EAO".IndexOf(m.Genre)).ThenBy(m => m.Mod != nom).ToList();
        int e1 = vus.Count(m => m.Genre == 'E'), a = vus.Count(m => m.Genre == 'A');
        Liste.ItemsSource = vus;
        Bilan.Text = vus.Count == 0 ? "Aucun patch à appliquer." : e1 + a == 0 ? "Tout s'applique sans problème." : $"{e1} erreur(s), {a} avertissement(s)";
        Bilan.Foreground = (Brush)FindResource(e1 > 0 ? "Erreur" : a > 0 ? "Change" : "Ajoute");
    }

    void Fermer(object sender, RoutedEventArgs e) => Close();
}
