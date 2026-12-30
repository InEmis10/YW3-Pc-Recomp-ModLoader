using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Input;
using System.Windows.Media;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Générateur de CExpression : page de l'éditeur, ou fenêtre ouverte par l'éditeur de tables (ExprFenetre).
public partial class ExprPage : UserControl
{
    static readonly (string nom, string texte)[] modeles =
    [
        ("Après un moment de l'histoire", "GetPhase() >= 20010"),
        ("Drapeau d'histoire allumé", "GetGlobalBitFlag(0x00000000) == 1"),
        ("Quête à une étape précise", "GetQuestPhase(0x00000000) == 1"),
        ("Le joueur possède un objet", "IsHaveItem(\"item:Riz à la prune\") == 1"),
        ("Au moins 3 exemplaires d'un objet", "GetItemNum(\"item:Riz à la prune\") >= 3"),
        ("Rang de montre suffisant", "GetWatchRank() >= 3"),
        ("Entre 18 h et 6 h", "GetTimeHour() >= 18 || GetTimeHour() < 6"),
        ("Une chance sur quatre", "Random(25) == 1"),
        ("Jeu terminé", "GameClear() == 1"),
        ("Boss : moins de la moitié des PV", "GetActorHPRate() <= 50"),
        ("Toujours vrai", "1 == 1"),
    ];

    readonly ListCollectionView fonctions;

    /// Le Base64, null tant que l'expression est fausse.
    public string? Base64 { get; private set; }

    public ExprPage()
    {
        InitializeComponent();
        foreach (var o in Expr.Binaires.Select(o => (o.texte, o.aide)).Append(("(", "ouvrir une parenthèse")).Append((")", "fermer la parenthèse")))
        {
            var b = new Button { Content = new TextBlock { Text = o.Item1, FontFamily = (FontFamily)FindResource("Code") }, ToolTip = o.Item2, MinWidth = 34, Padding = new Thickness(6, 3, 6, 3), Margin = new Thickness(0, 0, 4, 4) };
            b.Click += (_, _) => Inserer(o.Item1 is "(" or ")" ? o.Item1 : $" {o.Item1} ");
            Operateurs.Children.Add(b);
        }
        fonctions = new ListCollectionView(Expr.Fonctions);
        fonctions.GroupDescriptions.Add(new PropertyGroupDescription(nameof(Fonction.Categorie)));
        Liste.ItemsSource = fonctions;
        Calculer(this, null!);
    }

    public void Ouvrir(string base64)
    {
        Source.Text = base64;
        Decoder(this, null!);
    }

    void Calculer(object sender, TextChangedEventArgs e)
    {
        if (Message == null) return; // pendant InitializeComponent
        try
        {
            var n = Expr.Lire(Texte.Text);
            Base64 = Expr.Encoder(n);
            var doutes = Expr.Doutes(n).Distinct().ToList();
            Message.Text = doutes.Count > 0 ? "Attention : " + string.Join("\n", doutes) : "Correcte : " + Expr.Ecrire(n, true);
            Message.Foreground = (Brush)FindResource(doutes.Count > 0 ? "Change" : "Ajoute");
        }
        catch (ExprErreur x)
        {
            Base64 = null;
            Message.Text = x.Message;
            Message.Foreground = (Brush)FindResource(Texte.Text.Trim().Length == 0 ? "Doux" : "Erreur");
        }
        Resultat.Text = Base64 ?? "";
    }

    void Decoder(object sender, RoutedEventArgs e)
    {
        try
        {
            var n = Expr.Decoder(Source.Text);
            Texte.Text = Expr.Ecrire(n);
            if (Expr.Abimee(n)) Dire("Cette expression du jeu est abîmée : il lui manque une valeur (??). Complète-la pour l'utiliser.");
        }
        catch (ExprErreur x) { Dire("Lecture impossible : " + x.Message); }

        void Dire(string s) { Message.Text = s; Message.Foreground = (Brush)FindResource("Erreur"); }
    }

    void Inserer(string s)
    {
        int at = Texte.SelectionStart;
        Texte.SelectedText = s;
        int curseur = s.IndexOf("()", StringComparison.Ordinal);
        Texte.Select(at + s.Length, 0);
        if (curseur >= 0 && s.EndsWith("()") && Liste.SelectedItem is Fonction { Arguments.Length: > 0 }) Texte.Select(at + s.Length - 1, 0); // entre les parenthèses
        Texte.Focus();
    }

    void InsererFonction(object sender, MouseButtonEventArgs e)
    {
        if ((e.OriginalSource as FrameworkElement)?.DataContext is Fonction f) Inserer(f.Nom + "()");
    }

    void InsererNom(object sender, RoutedEventArgs e)
    {
        var d = new ChoixNom(Window.GetWindow(this), "item");
        if (d.ShowDialog() == true) Inserer(Expr.Ecrire(new Nombre(52, d.Choisi!.Id)));
    }

    void OuvrirModeles(object sender, RoutedEventArgs e)
    {
        var m = new ContextMenu { PlacementTarget = BoutonModeles, Placement = System.Windows.Controls.Primitives.PlacementMode.Bottom };
        foreach (var (nom, texte) in modeles)
        {
            var i = new MenuItem { Header = nom, ToolTip = texte };
            i.Click += (_, _) => Texte.Text = texte;
            m.Items.Add(i);
        }
        m.IsOpen = true;
    }

    void Effacer(object sender, RoutedEventArgs e) { Texte.Clear(); Source.Clear(); }

    void Copier(object sender, RoutedEventArgs e) { if (Base64 != null) PressePapiers.Copier(Base64); }

    void Filtrer(object sender, TextChangedEventArgs e)
    {
        string n = Noms.Normaliser(Recherche.Text);
        fonctions.Filter = n.Length == 0 ? null : o => o is Fonction f && Noms.Normaliser(f.Nom + " " + f.Role + " " + f.Categorie).Contains(n);
    }
}

public static class PressePapiers
{
    public static void Copier(string s)
    {
        try { Clipboard.SetDataObject(s, true); }
        catch (System.Runtime.InteropServices.COMException) { MessageBox.Show("Le presse-papiers est occupé par un autre programme, réessaie."); }
    }
}

/// Le générateur dans une fenêtre, avec « Utiliser » pour rendre le résultat.
public sealed class ExprFenetre : Window
{
    readonly ExprPage page = new();
    public string? Base64 => page.Base64;

    public ExprFenetre(Window? parent, string? depart, string? utiliser)
    {
        Owner = parent;
        Title = "CExpression";
        (Width, Height, WindowStartupLocation, ShowInTaskbar) = (1050, 680, WindowStartupLocation.CenterOwner, false);
        var bas = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right, Margin = new Thickness(0, 10, 0, 0) };
        bas.Children.Add(new Button { Content = "Fermer", IsCancel = true });
        if (utiliser != null)
        {
            var ok = new Button { Content = utiliser, Margin = new Thickness(8, 0, 0, 0) };
            ok.Click += (_, _) => { if (Base64 != null) DialogResult = true; };
            bas.Children.Add(ok);
        }
        DockPanel.SetDock(bas, Dock.Bottom);
        Content = new DockPanel { Margin = new Thickness(14), Children = { bas, page } };
        if (!string.IsNullOrEmpty(depart)) page.Ouvrir(depart);
    }
}
