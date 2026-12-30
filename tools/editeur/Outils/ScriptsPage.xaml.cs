using System.ComponentModel;
using System.Diagnostics;
using System.IO;
using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Threading;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Lance les scripts Python du projet (ou du kit) et montre ce qu'ils écrivent.
public partial class ScriptsPage : UserControl, IDisposable
{
    readonly string? dossier = Script.Dossier();
    readonly StringBuilder recu = new(); // lignes arrivées, ajoutées à l'écran par paquets
    readonly DispatcherTimer affichage = new() { Interval = TimeSpan.FromMilliseconds(100) };
    Process? enCours;

    public ScriptsPage()
    {
        InitializeComponent();
        affichage.Tick += (_, _) => Vider();
        if (dossier == null)
        {
            Titre.Text = "Scripts introuvables";
            Aide.Text = "L'éditeur cherche data/scripts (projet) ou outils (kit) dans ses dossiers parents : laisse-le à sa place dans le projet ou le kit.";
            Lancer.IsEnabled = false;
            return;
        }
        Liste.ItemsSource = Script.Lire(dossier);
        Liste.SelectedIndex = 0;
    }

    void Choisir(object sender, SelectionChangedEventArgs e)
    {
        if (Liste.SelectedItem is not Script s) return;
        Titre.Text = s.Titre;
        Aide.Text = s.Aide + (s.Ecrit.Length > 0 ? $"\nÉcrit dans : {s.Ecrit}" : "");
        Arguments.Text = s.Arguments;
    }

    void Entree(object sender, KeyEventArgs e) { if (e.Key == Key.Enter && enCours == null) Demarrer(sender, e); }

    void Demarrer(object sender, RoutedEventArgs e)
    {
        if (Liste.SelectedItem is not Script s || dossier == null || enCours != null) return;
        if (s.Ecrit.Length > 0 && MessageBox.Show(Window.GetWindow(this)!, $"Ce script écrit dans : {s.Ecrit}\nLe lancer ?", s.Titre,
                MessageBoxButton.OKCancel, MessageBoxImage.Question) != MessageBoxResult.OK) return;
        string rom = s.Fichier == "tables.py" && Rom.Ouverte && !Arguments.Text.Contains("--rom") ? $" --rom \"{Rom.Chemin}\"" : "";
        var p = new Process
        {
            StartInfo = new ProcessStartInfo("python", $"-X utf8 -u \"{Path.Combine(dossier, s.Fichier)}\" {Arguments.Text}{rom}")
            {
                WorkingDirectory = dossier.EndsWith("outils") ? Path.GetDirectoryName(dossier)! : Path.GetFullPath(Path.Combine(dossier, "..", "..")),
                UseShellExecute = false, CreateNoWindow = true, RedirectStandardOutput = true, RedirectStandardError = true, RedirectStandardInput = true,
                StandardOutputEncoding = Encoding.UTF8, StandardErrorEncoding = Encoding.UTF8,
            },
            EnableRaisingEvents = true,
        };
        void Recevoir(object _, DataReceivedEventArgs d) { if (d.Data != null) lock (recu) recu.AppendLine(d.Data); }
        p.OutputDataReceived += Recevoir;
        p.ErrorDataReceived += Recevoir;
        Sortie.Text = $"> {s.Fichier} {Arguments.Text}\n\n";
        try { p.Start(); }
        catch (Win32Exception) { Sortie.Text += "Python introuvable : installe Python 3 en cochant « Add python.exe to PATH », puis relance l'éditeur."; return; }
        p.StandardInput.Close(); // un script qui poserait une question s'arrête au lieu d'attendre
        p.BeginOutputReadLine();
        p.BeginErrorReadLine();
        enCours = p;
        (Lancer.IsEnabled, Arreter.IsEnabled) = (false, true);
        affichage.Start();
        p.WaitForExitAsync().ContinueWith(_ => Dispatcher.BeginInvoke(() =>
        {
            affichage.Stop();
            Vider();
            Sortie.AppendText(p.ExitCode == 0 ? "\nTerminé." : $"\nArrêté avec le code {p.ExitCode}.");
            Sortie.ScrollToEnd();
            p.Dispose();
            enCours = null;
            (Lancer.IsEnabled, Arreter.IsEnabled) = (true, false);
        }));
    }

    void Vider()
    {
        string s;
        lock (recu) { s = recu.ToString(); recu.Clear(); }
        if (s.Length == 0) return;
        Sortie.AppendText(s);
        Sortie.ScrollToEnd();
    }

    void Stopper(object sender, RoutedEventArgs e) => Dispose();

    public void Dispose()
    {
        try { enCours?.Kill(true); }
        catch (Exception x) when (x is InvalidOperationException or Win32Exception) { } // vient de finir
    }
}
