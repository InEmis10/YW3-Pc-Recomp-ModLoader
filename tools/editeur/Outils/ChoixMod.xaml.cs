using System.IO;
using System.Windows;
using System.Windows.Input;
using YokaiWatch3Editor.Core;
using Microsoft.Win32;

namespace YokaiWatch3Editor.Outils;

/// Choisir ou créer le mod où les outils enregistrent. DialogResult vrai : Mod.Dossier est prêt.
public partial class ChoixMod : Window
{
    public ChoixMod(Window parent)
    {
        InitializeComponent();
        Owner = parent;
        Liste.ItemsSource = Mod.Installes();
        Liste.SelectedItem = Mod.DansLeJeu ? Mod.Nom : null;
        Loaded += (_, _) => Nouveau.Focus();
    }

    void Entree(object sender, KeyEventArgs e) { if (e.Key == Key.Enter) Creer(sender, e); }

    void Creer(object sender, RoutedEventArgs e)
    {
        try { Mod.Creer(Nouveau.Text); }
        catch (Exception x) when (x is InvalidOperationException or IOException or UnauthorizedAccessException)
        {
            MessageBox.Show(this, x.Message, Title, MessageBoxButton.OK, MessageBoxImage.Information);
            return;
        }
        DialogResult = true;
    }

    void Valider(object sender, RoutedEventArgs e)
    {
        if (e is MouseButtonEventArgs m && (m.OriginalSource as FrameworkElement)?.DataContext is not string) return;
        if (Liste.SelectedItem is not string nom) return;
        Mod.Choisir(Path.Combine(Mod.Racine, nom));
        DialogResult = true;
    }

    void AutreDossier(object sender, RoutedEventArgs e)
    {
        var d = new OpenFolderDialog { Title = "Dossier du mod (celui qui contient ou contiendra patches\\)" };
        if (d.ShowDialog(this) != true) return;
        Mod.Choisir(d.FolderName);
        DialogResult = true;
    }
}
