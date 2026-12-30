using System.Globalization;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Threading;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Le texte d'un script : numéros de ligne, erreurs marquées dans la marge, propositions pendant la frappe.
/// Un par script ouvert, pour que chacun garde son Ctrl+Z et sa place.
public sealed class XqEditeur : DockPanel
{
    readonly Marge marge = new() { Width = 58, ClipToBounds = true };
    readonly Popup fenetre;
    readonly ListBox liste;
    readonly XqJeu jeu;
    int debut, fin;       // ce que la proposition remplacera
    bool frappe;          // une lettre vient d'être tapée
    string? retrait;      // Entrée : les tabulations à remettre au début de la nouvelle ligne

    public TextBox Texte { get; }
    public XqDocument Doc { get; }
    /// Le texte change ; le curseur bouge.
    public event Action? Change, Curseur;

    public XqEditeur(XqDocument doc, XqJeu jeu)
    {
        (Doc, this.jeu) = (doc, jeu);
        Texte = new TextBox
        {
            IsUndoEnabled = false, // le texte de départ ne s'annule pas
            Text = doc.Lire().Replace("\n", "\r\n"), AcceptsReturn = true, AcceptsTab = true, TextWrapping = TextWrapping.NoWrap, FontFamily = (FontFamily)FindResource("Code"), FontSize = 14,
            VerticalScrollBarVisibility = ScrollBarVisibility.Auto, HorizontalScrollBarVisibility = ScrollBarVisibility.Auto,
            VerticalContentAlignment = VerticalAlignment.Top, IsInactiveSelectionHighlightEnabled = true,
        };
        Texte.IsUndoEnabled = true;
        doc.Lire = () => Texte.Text.Replace("\r\n", "\n");
        liste = new ListBox { MaxHeight = 270, Width = 620, Focusable = false, BorderThickness = new Thickness(0), Background = Brushes.Transparent, ItemTemplate = Modele() };
        ScrollViewer.SetHorizontalScrollBarVisibility(liste, ScrollBarVisibility.Disabled);
        // la souris choisit une ligne sans prendre le clavier à l'éditeur
        liste.PreviewMouseLeftButtonDown += (_, e) =>
        {
            if ((e.OriginalSource as FrameworkElement)?.DataContext is not XqProposition p) return; // la barre de défilement
            Accepter(p);
            e.Handled = true;
        };
        fenetre = new Popup
        {
            PlacementTarget = Texte, Placement = PlacementMode.Bottom, StaysOpen = true, AllowsTransparency = true, Focusable = false,
            Child = new Border { Background = (Brush)FindResource("LignePaire"), BorderBrush = (Brush)FindResource("Trait"), BorderThickness = new Thickness(1), CornerRadius = new CornerRadius(4), Padding = new Thickness(2), Child = liste },
        };

        SetDock(marge, Dock.Left);
        Children.Add(marge);
        Children.Add(Texte);
        Texte.AddHandler(ScrollViewer.ScrollChangedEvent, new ScrollChangedEventHandler((_, e) =>
        {
            if (e.VerticalChange != 0) Fermer();
            Numeroter();
        }));
        Texte.TextChanged += SurChange;
        Texte.PreviewTextInput += (_, e) => frappe = e.Text.Length == 1 && (char.IsAsciiLetterOrDigit(e.Text[0]) || e.Text[0] is '_' or '$' or '"');
        Texte.PreviewKeyDown += Clavier;
        Texte.PreviewMouseDown += (_, _) => Fermer();
        Texte.PreviewMouseRightButtonDown += (_, e) => // le menu parle du mot sous la souris
        {
            int c = Texte.GetCharacterIndexFromPoint(e.GetPosition(Texte), true);
            if (c >= 0 && (c < Texte.SelectionStart || c > Texte.SelectionStart + Texte.SelectionLength)) Texte.CaretIndex = c;
        };
        Texte.LostKeyboardFocus += (_, _) => Fermer();
        Texte.SelectionChanged += (_, _) => Curseur?.Invoke();
        Unloaded += (_, _) => Fermer();
    }

    static DataTemplate Modele()
    {
        var nom = new FrameworkElementFactory(typeof(TextBlock));
        nom.SetBinding(TextBlock.TextProperty, new System.Windows.Data.Binding(nameof(XqProposition.Nom)));
        nom.SetResourceReference(TextBlock.FontFamilyProperty, "Code");
        nom.SetValue(DockProperty, Dock.Left);
        var detail = new FrameworkElementFactory(typeof(TextBlock));
        detail.SetBinding(TextBlock.TextProperty, new System.Windows.Data.Binding(nameof(XqProposition.Detail)));
        detail.SetResourceReference(TextBlock.ForegroundProperty, "Doux");
        detail.SetValue(TextBlock.FontSizeProperty, 12.0);
        detail.SetValue(MarginProperty, new Thickness(14, 0, 0, 0));
        detail.SetValue(VerticalAlignmentProperty, VerticalAlignment.Center);
        detail.SetValue(TextBlock.TextTrimmingProperty, TextTrimming.CharacterEllipsis);
        var ligne = new FrameworkElementFactory(typeof(DockPanel));
        ligne.AppendChild(nom);
        ligne.AppendChild(detail);
        return new DataTemplate { VisualTree = ligne };
    }

    // --- marge -----------------------------------------------------------------------------------------
    void Numeroter()
    {
        marge.Lignes.Clear();
        int a = Texte.GetFirstVisibleLineIndex(), b = Texte.GetLastVisibleLineIndex();
        for (int l = a; a >= 0 && l <= b && l < Texte.LineCount; l++)
            if (Texte.GetCharacterIndexFromLineIndex(l) is >= 0 and var c && Texte.GetRectFromCharacterIndex(c) is { IsEmpty: false } r) marge.Lignes.Add((l + 1, r.Top, r.Height));
        marge.InvalidateVisual();
    }

    /// Marque les lignes qui ont une remarque.
    public void Marquer(IEnumerable<XqRemarque> remarques)
    {
        marge.Marques = remarques.GroupBy(r => r.Ligne).ToDictionary(g => g.Key, g => g.Any(r => r.Grave));
        marge.InvalidateVisual();
    }

    sealed class Marge : FrameworkElement
    {
        public readonly List<(int numero, double y, double hauteur)> Lignes = [];
        public Dictionary<int, bool> Marques = [];

        protected override void OnRender(DrawingContext d)
        {
            var police = new Typeface((FontFamily)FindResource("Code"), FontStyles.Normal, FontWeights.Normal, FontStretches.Normal);
            double ppp = VisualTreeHelper.GetDpi(this).PixelsPerDip;
            foreach (var (numero, y, hauteur) in Lignes)
            {
                bool marquee = Marques.TryGetValue(numero, out bool grave);
                var pinceau = (Brush)FindResource(!marquee ? "Doux" : grave ? "Erreur" : "Change");
                if (marquee) d.DrawEllipse(pinceau, null, new Point(5, y + hauteur / 2), 3.5, 3.5);
                var t = new FormattedText(numero.ToString(CultureInfo.InvariantCulture), CultureInfo.InvariantCulture, FlowDirection.LeftToRight, police, 12, pinceau, ppp);
                d.DrawText(t, new Point(ActualWidth - 8 - t.Width, y + (hauteur - t.Height) / 2));
            }
        }
    }

    // --- frappe ----------------------------------------------------------------------------------------
    /// Après la mise en page : la place du curseur est alors juste.
    void Ensuite(Action a) => Dispatcher.BeginInvoke(a, DispatcherPriority.Loaded);

    void SurChange(object sender, TextChangedEventArgs e)
    {
        bool premier = !Doc.Modifie;
        Doc.Modifie = true;
        if (premier) Seance.Signaler();
        Change?.Invoke();
        Ensuite(Numeroter);
        if (retrait is { } r)
        {
            retrait = null;
            if (r.Length > 0) Ensuite(() => Remplacer(Texte.CaretIndex, 0, r, 0));
        }
        else if (frappe || fenetre.IsOpen) Ensuite(() => Completer(false));
        frappe = false;
    }

    void Remplacer(int ou, int longueur, string par, int recul)
    {
        Texte.Select(ou, longueur);
        Texte.SelectedText = par;
        Texte.Select(ou + par.Length - recul, 0);
    }

    void Clavier(object sender, KeyEventArgs e)
    {
        bool ctrl = Keyboard.Modifiers == ModifierKeys.Control;
        if (ctrl && e.Key == Key.Space) { Completer(true); e.Handled = true; return; }
        if (fenetre.IsOpen && Keyboard.Modifiers == ModifierKeys.None)
        {
            int pas = e.Key switch { Key.Down => 1, Key.Up => -1, Key.PageDown => 8, Key.PageUp => -8, _ => 0 };
            if (pas != 0)
            {
                liste.SelectedIndex = Math.Clamp(liste.SelectedIndex + pas, 0, liste.Items.Count - 1);
                liste.ScrollIntoView(liste.SelectedItem);
                e.Handled = true;
                return;
            }
            if (e.Key is Key.Enter or Key.Tab && liste.SelectedItem is XqProposition p) { Accepter(p); e.Handled = true; return; }
            if (e.Key is Key.Escape) { Fermer(); e.Handled = true; return; }
            if (e.Key is Key.Left or Key.Right or Key.Home or Key.End) Fermer();
        }
        if (e.Key != Key.Enter || Keyboard.Modifiers != ModifierKeys.None) return;
        string t = Texte.Text;
        int c = Texte.SelectionStart, ligne = c == 0 ? 0 : t.LastIndexOf('\n', c - 1) + 1, k = ligne;
        while (k < c && t[k] is ' ' or '\t') k++;
        retrait = t[ligne..k] + (t[ligne..c].TrimEnd().EndsWith('{') ? "\t" : "");
    }

    // --- complétion ------------------------------------------------------------------------------------
    void Fermer() => fenetre.IsOpen = false;

    void Completer(bool force)
    {
        if (Texte.SelectionLength > 0 || !Texte.IsKeyboardFocusWithin) { Fermer(); return; }
        (debut, fin, var trouvees) = XqCompletion.Proposer(Texte.Text, Texte.CaretIndex, jeu, force);
        if (trouvees.Count == 0) { Fermer(); return; }
        liste.ItemsSource = trouvees;
        liste.SelectedIndex = 0;
        liste.ScrollIntoView(trouvees[0]);
        fenetre.PlacementRectangle = Texte.GetRectFromCharacterIndex(debut);
        fenetre.IsOpen = true;
    }

    void Accepter(XqProposition p)
    {
        Fermer();
        Remplacer(debut, fin - debut, p.Insere, p.Recul);
    }

    // --- se déplacer -----------------------------------------------------------------------------------
    /// Choisit un morceau du texte et le montre au tiers de la hauteur.
    public void Montrer(int ou, int longueur, bool clavier = true)
    {
        if (clavier) Texte.Focus();
        Texte.Select(ou, longueur);
        // un long script se met en page en plusieurs fois : attendre la fin
        Dispatcher.BeginInvoke(() =>
        {
            if (ou <= Texte.Text.Length && Texte.GetRectFromCharacterIndex(ou) is { IsEmpty: false } r)
                Texte.ScrollToVerticalOffset(Texte.VerticalOffset + r.Top - Texte.ViewportHeight / 3);
        }, DispatcherPriority.ApplicationIdle);
    }

    public void AllerLigne(int ligne)
    {
        string t = Texte.Text;
        int p = 0;
        for (int l = 1; l < ligne && t.IndexOf('\n', p) is >= 0 and var n; l++) p = n + 1;
        int bout = t.IndexOf('\n', p);
        while (p < t.Length && t[p] is ' ' or '\t') p++;
        Montrer(p, Math.Max(0, (bout < 0 ? t.Length : bout) - p - (bout > 0 && t[bout - 1] == '\r' ? 1 : 0)));
    }

    /// Le texte cherché, après ou avant la sélection, en faisant le tour. Faux : absent.
    public bool Chercher(string quoi, bool avant)
    {
        string t = Texte.Text;
        const StringComparison sans = StringComparison.OrdinalIgnoreCase;
        int s = Texte.SelectionStart, p = avant ? (s > 0 ? t.LastIndexOf(quoi, s - 1, sans) : -1) : t.IndexOf(quoi, Math.Min(t.Length, s + Math.Min(1, Texte.SelectionLength)), sans);
        if (p < 0) p = avant ? t.LastIndexOf(quoi, sans) : t.IndexOf(quoi, sans);
        if (p >= 0) Montrer(p, quoi.Length, false);
        return p >= 0;
    }
}
