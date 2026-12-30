using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Un champ modifiable (DataContext : VueChamp), avec ses aides : choisir, ouvrir la ligne liée, voir les usages.
public partial class ChampVue : UserControl
{
    public ChampVue() => InitializeComponent();

    VueChamp V => (VueChamp)DataContext;
    void Suivre(object sender, RoutedEventArgs e) => MainWindow.Actuelle.Suivre(V);
    void Usages(object sender, RoutedEventArgs e) => MainWindow.Actuelle.MontrerUsages(V.Valeur32);

    void ValiderSaisie(object sender, KeyEventArgs e)
    {
        if (e.Key != Key.Enter) return;
        ((TextBox)sender).GetBindingExpression(TextBox.TextProperty)!.UpdateSource();
        e.Handled = true;
    }

    void Assister(object sender, RoutedEventArgs e)
    {
        var v = V;
        var fenetre = Window.GetWindow(this);
        if (v.EstExpr)
        {
            var d = new ExprFenetre(fenetre, v.Saisie, "Utiliser");
            if (d.ShowDialog() == true) v.Saisie = d.Base64!;
        }
        else if (v.Champ.Valeurs.Count > 0)
        {
            var m = new ContextMenu { PlacementTarget = (Button)sender };
            foreach (var (n, nom) in v.Champ.Valeurs)
            {
                var i = new MenuItem { Header = new TextBlock { Text = $"{nom} ({n})" } };
                i.Click += (_, _) => v.Saisie = n.ToString();
                m.Items.Add(i);
            }
            m.IsOpen = true;
        }
        else
        {
            var d = new ChoixNom(fenetre, (v.Type == TypeValeur.Entier ? Noms.Trouver(v.Valeur32, v.Champ.Sorte)?.Sorte : null) ?? v.Champ.Sorte);
            if (d.ShowDialog() == true) v.Saisie = $"0x{d.Choisi!.Id:X8}";
        }
    }
}
