using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Un dialogue : une case par bulle, « + » sous chacune pour ajouter la suivante. Défile quand il y en a beaucoup.
/// Une case vide n'est pas une bulle : elle n'est pas enregistrée.
public sealed class BullesVue : UserControl
{
    readonly StackPanel pile = new() { Margin = new Thickness(0, 0, 8, 0) };
    readonly ScrollViewer cadre;
    readonly List<TextBox> cases = [];

    /// Une bulle a changé, est ajoutée ou retirée.
    public event Action? Change;

    public BullesVue()
    {
        cadre = new ScrollViewer { VerticalScrollBarVisibility = ScrollBarVisibility.Auto, MaxHeight = 380, Content = pile };
        // arrivée au bout, la molette fait défiler la fiche autour
        cadre.PreviewMouseWheel += (_, e) =>
        {
            if (e.Delta > 0 ? cadre.VerticalOffset > 0 : cadre.VerticalOffset < cadre.ScrollableHeight) return;
            e.Handled = true;
            (VisualTreeHelper.GetParent(this) as UIElement)?.RaiseEvent(new MouseWheelEventArgs(e.MouseDevice, e.Timestamp, e.Delta) { RoutedEvent = MouseWheelEvent });
        };
        Content = cadre;
        IsTabStop = false;
        Ranger([""]);
    }

    public List<string> Bulles
    {
        get => cases.Select(c => Propre(c.Text)).Where(t => t.Length > 0).ToList();
        set => Ranger(value.Count > 0 ? value : [""]);
    }

    static string Propre(string t) => t.Replace("\r", "").Trim('\n', ' ');

    void Ranger(List<string> textes)
    {
        cases.Clear();
        pile.Children.Clear();
        for (int i = 0; i < textes.Count; i++) Bulle(i, textes[i], textes.Count > 1);
    }

    /// Refait la pile, puis place le curseur dans une case.
    void Refaire(int ici, Action<List<string>> changer)
    {
        var l = cases.Select(c => c.Text).ToList(); // les vides aussi : elles sont peut-être à remplir
        changer(l);
        Ranger(l);
        Change?.Invoke();
        var t = cases[Math.Min(ici, cases.Count - 1)];
        Dispatcher.BeginInvoke(System.Windows.Threading.DispatcherPriority.Loaded, () => { t.Focus(); t.CaretIndex = t.Text.Length; });
    }

    void Bulle(int n, string texte, bool plusieurs)
    {
        var titre = new DockPanel { Margin = new Thickness(0, 0, 0, 3) };
        if (plusieurs)
        {
            var retirer = new Button { Content = "Retirer", Padding = new Thickness(8, 1, 8, 2), FontSize = 11 };
            retirer.Click += (_, _) => Refaire(Math.Max(n - 1, 0), l => l.RemoveAt(n));
            DockPanel.SetDock(retirer, Dock.Right);
            titre.Children.Add(retirer);
        }
        titre.Children.Add(new TextBlock { Text = $"Bulle {n + 1}", Foreground = (Brush)FindResource("Doux"), VerticalAlignment = VerticalAlignment.Center });

        var t = new TextBox
        {
            Text = texte.Replace("\r", "").Replace("\n", Environment.NewLine), AcceptsReturn = true, MinHeight = 56,
            HorizontalScrollBarVisibility = ScrollBarVisibility.Auto, ToolTip = "Entrée : à la ligne ; Ctrl+Entrée : bulle suivante",
        };
        var alerte = new TextBlock { TextWrapping = TextWrapping.Wrap, FontSize = 11, Foreground = (Brush)FindResource("Change") };
        void Avertir()
        {
            alerte.Text = Placement.DefautBulle(Propre(t.Text)) ?? "";
            alerte.Visibility = alerte.Text.Length > 0 ? Visibility.Visible : Visibility.Collapsed;
        }
        t.TextChanged += (_, _) => { Avertir(); Change?.Invoke(); };
        void Suivante() => Refaire(n + 1, l => l.Insert(n + 1, ""));
        t.PreviewKeyDown += (_, e) =>
        {
            if (e.Key != Key.Return || Keyboard.Modifiers != ModifierKeys.Control) return;
            e.Handled = true;
            Suivante();
        };
        var plus = new Button { Content = "+", HorizontalAlignment = HorizontalAlignment.Center, Padding = new Thickness(14, 0, 14, 2), Margin = new Thickness(0, 5, 0, 5), ToolTip = "Ajouter une bulle ici (Ctrl+Entrée)" };
        plus.Click += (_, _) => Suivante();

        cases.Add(t);
        foreach (UIElement e in new UIElement[] { titre, t, alerte, plus }) pile.Children.Add(e);
        Avertir();
    }
}
