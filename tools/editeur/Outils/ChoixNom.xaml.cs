using System.Globalization;
using System.Windows;
using System.Windows.Input;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Choisir un Yo-kai, un objet, une attaque, une carte... par son nom.
public partial class ChoixNom : Window
{
    public Nom? Choisi { get; private set; }

    readonly Func<Nom, bool>? garder;

    /// `garder` : ne proposer que ceux-là ; la sorte ne se change alors plus.
    public ChoixNom(Window? parent, string? sorte, Func<Nom, bool>? garder = null)
    {
        this.garder = garder;
        InitializeComponent();
        Sorte.IsEnabled = garder == null;
        Owner = parent;
        Sorte.ItemsSource = Noms.Sortes.Select(s => KeyValuePair.Create(s.cle, s.nom)).ToList();
        Sorte.SelectedValue = sorte ?? "yokai";
        Loaded += (_, _) => Recherche.Focus();
    }

    /// Commence par celui-ci : Entrée le reprend.
    public void Proposer(Nom n)
    {
        Recherche.Text = n.Texte;
        Recherche.SelectAll();
        if (Liste.ItemsSource is List<Nom> l && l.Find(x => x.Id == n.Id) is { } deja) Liste.SelectedItem = deja;
    }

    void Filtrer(object sender, RoutedEventArgs e)
    {
        if (Sorte.SelectedValue is not string sorte) return;
        string r = Recherche.Text.Trim(), n = Noms.Normaliser(r);
        bool parId = uint.TryParse(r.StartsWith("0x") ? r[2..] : r, NumberStyles.HexNumber, null, out uint id) && r.Length >= 8;
        var l = Noms.Liste(sorte).Where(x => garder?.Invoke(x) ?? true).Where(x => parId ? x.Id == id : n.Length == 0 || Noms.Normaliser(x.Texte).Contains(n))
            .OrderBy(x => x.Texte, StringComparer.CurrentCultureIgnoreCase).ThenBy(x => x.Numero).ToList();
        Liste.ItemsSource = l;
        if (l.Count > 0) Liste.SelectedIndex = 0;
        Compte.Text = $"{l.Count} résultat(s)";
    }

    void Valider(object sender, RoutedEventArgs e)
    {
        if (e is MouseButtonEventArgs m && (m.OriginalSource as FrameworkElement)?.DataContext is not Nom) return;
        if (Liste.SelectedItem is not Nom n) return;
        Choisi = n;
        DialogResult = true;
    }
}
