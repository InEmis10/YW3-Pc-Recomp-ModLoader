using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Toutes les lignes du jeu (et du mod) qui utilisent un identifiant. Reste ouverte pendant que l'on va de l'une à l'autre.
public partial class UsagesFenetre : Window
{
    List<Usage> usages = [];

    public UsagesFenetre(Window parent, uint id)
    {
        InitializeComponent();
        Owner = parent;
        Quoi.Text = (Noms.Trouver(id) is { } n ? $"{n.Complet}  " : "") + $"0x{id:X8}";
        Compte.Text = "Recherche... La première lit toutes les tables du jeu : quelques secondes.";
        Loaded += async (_, _) =>
        {
            (usages, bool trop) = await Liens.Usages(id);
            int tables = usages.Select(u => (u.Lien.Chemin, u.Lien.Interieur)).Distinct().Count();
            Compte.Text = usages.Count == 0 ? "Aucune table ne l'utilise." : (trop ? $"Les {usages.Count} premières utilisations" : $"{usages.Count} utilisation(s)") + $", dans {tables} table(s)";
            Filtrer(this, null!);
        };
    }

    void Filtrer(object sender, TextChangedEventArgs e)
    {
        string mot = Filtre.Text.Trim();
        Liste.ItemsSource = usages.Where(u => $"{u.Table} {u.Lieu} {u.Champ} {u.Qui}".Contains(mot, StringComparison.CurrentCultureIgnoreCase)).ToList();
    }

    void Clavier(object sender, KeyEventArgs e) { if (e.Key == Key.Enter) Aller(); }
    void Ouvrir(object sender, MouseButtonEventArgs e) { if ((e.OriginalSource as FrameworkElement)?.DataContext is Usage || e.OriginalSource is FrameworkContentElement) Aller(); }
    void Aller() { if (Liste.SelectedItem is Usage u) MainWindow.Actuelle.Aller(u.Lien); }
}
