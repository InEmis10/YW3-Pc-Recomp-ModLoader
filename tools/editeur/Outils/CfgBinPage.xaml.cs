using System.IO;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Threading;
using YokaiWatch3Editor.Core;
using Microsoft.Win32;

namespace YokaiWatch3Editor.Outils;

/// Éditeur de tables .cfg.bin : lues dans la ROM (ou un .pck), enregistrées en patch dans le mod en cours.
public partial class CfgBinPage : UserControl
{
    List<Fiche> fiches = [];
    byte[]? pck;            // archive ouverte dans la liste de gauche
    string cheminPck = "";
    Document? doc;
    int version;            // celle de `doc` que la page montre
    string aEnregistrer = ""; // tables marquées dans la liste
    readonly Stack<Lien> avant = new(), apres = new(); // lignes visitées
    List<VueLigne> lignes = []; // celles de la sorte choisie
    (int de, int a)? bornes;    // seulement les lignes d'un élément
    bool enSilence;             // sélection remise en place par le code
    readonly DispatcherTimer attente = new() { Interval = TimeSpan.FromMilliseconds(300) };

    public CfgBinPage()
    {
        InitializeComponent();
        MenuNoms.IsChecked = Reglages.Actuels.MontrerNoms;
        attente.Tick += (_, _) => { attente.Stop(); MontrerLignes(); };
        MainWindow.RomPrete += noms =>
        {
            FaireFiches();
            if (noms) ToutRafraichir();
        };
        Seance.Change += SurChange;
        MainWindow.ModChange += () =>
        {
            FaireFiches();
            if (Ici() is { } i) Aller(i, false);
            else if (doc?.Chemin != null) Ouvrir(doc.Chemin, doc.Interieur);
        };
        IsVisibleChanged += (_, _) =>
        {
            if (!IsVisible) return;
            if (doc != null && doc.Version != version) Relire((Grille.SelectedItem as VueLigne)?.Ligne); // changée par un autre outil
            SurChange();
        };
        if (Rom.Ouverte) FaireFiches();
        ViderDetails();
    }

    Window Fenetre => Window.GetWindow(this)!;
    void Prevenir(string s) => MessageBox.Show(Fenetre, s, "Tables", MessageBoxButton.OK, MessageBoxImage.Information);

    // --- liste des tables ------------------------------------------------------------------------------
    /// Les tables qui ont du travail non enregistré portent une étoile, celles du mod un point.
    static string Marques() => string.Join("|", Seance.AEnregistrer.Select(d => $"{d.Chemin}>{d.Interieur}"));

    void SurChange()
    {
        if (!IsVisible) return;
        if (doc != null)
        {
            if (doc.Version != version) foreach (VueLigne v in Grille.SelectedItems) v.Rafraichir();
            version = doc.Version;
            MettreTitre(Grille.Items.Count);
        }
        if (Marques() != aEnregistrer) FaireFiches();
    }

    void FaireFiches()
    {
        aEnregistrer = Marques();
        var ouvertes = Seance.AEnregistrer;
        if (pck != null)
        {
            fiches = Rom.NomsPck(pck).Where(n => n.EndsWith(".cfg.bin")).Select(n =>
            {
                bool mod = Mod.CheminPatch(cheminPck, n) is { } p && File.Exists(p);
                string m = ouvertes.Exists(d => d.Chemin == cheminPck && d.Interieur == n) ? "* " : mod ? "\u25CF " : "";
                return new Fiche(n, m + n, mod ? $"modifiée par {Mod.Nom}" : cheminPck, n.ToLowerInvariant());
            }).ToList();
            FiltrerFichiers(this, null!);
            return;
        }
        var alias = new Dictionary<string, string>();
        foreach (var (nom, motif) in Champs.Tables)
        {
            string[] p = motif.Split('*');
            foreach (string f in Rom.Fichiers)
                if (f.StartsWith(p[0]) && f.EndsWith(p[^1]) && f.IndexOf('/', p[0].Length) < 0) alias.TryAdd(f, nom);
        }
        var patchs = Mod.Patchs();
        bool Modifiee(string f) => f.EndsWith(".pck") ? patchs.Any(p => p.StartsWith(Mod.NomPatch(f, "")[..^5], StringComparison.OrdinalIgnoreCase)) : patchs.Contains(Mod.NomPatch(f, null));
        fiches = Rom.Fichiers.Where(f => f.EndsWith(".cfg.bin") || f.EndsWith(".pck")).Select(f =>
        {
            string carte = Noms.CarteDe(f), nom = f[(f.LastIndexOf('/') + 1)..], a = alias.GetValueOrDefault(f, "");
            string detail = string.Join(" - ", new[] { carte, f[..f.LastIndexOf('/')] }.Where(x => x.Length > 0));
            bool mod = patchs.Count > 0 && Modifiee(f);
            string m = ouvertes.Exists(d => d.Chemin == f) ? "* " : mod ? "\u25CF " : "";
            return new Fiche(f, m + (a.Length > 0 ? $"{a} : {nom}" : nom), (mod ? $"modifiée par {Mod.Nom} - " : "") + detail,
                $"{a} {f} {Noms.Normaliser(carte)}{(mod ? " modifiee" : "")}".ToLowerInvariant());
        }).OrderBy(f => f.Titre[0] is '\u25CF' or '*' ? 0 : alias.ContainsKey(f.Chemin) ? 1 : 2).ToList(); // celles du mod, puis celles qui ont un nom
        FiltrerFichiers(this, null!);
    }

    void FiltrerFichiers(object sender, TextChangedEventArgs e)
    {
        string[] mots = RechercheFichier.Text.ToLowerInvariant().Split(' ', StringSplitOptions.RemoveEmptyEntries);
        string? choisi = (Fichiers.SelectedItem as Fiche)?.Chemin;
        enSilence = true;
        Fichiers.ItemsSource = fiches.Where(f => mots.All(m => f.Cherche.Contains(m) || f.Cherche.Contains(Noms.Normaliser(m) is { Length: > 0 } n ? n : m))).ToList();
        Fichiers.SelectedItem = fiches.Find(f => f.Chemin == choisi);
        enSilence = false;
    }

    void ChoisirFichier(object sender, SelectionChangedEventArgs e)
    {
        if (enSilence || Fichiers.SelectedItem is not Fiche f) return;
        if (pck == null && f.Chemin.EndsWith(".pck"))
        {
            var b = Rom.Lire(f.Chemin);
            if (b == null || !Rom.NomsPck(b).Any(n => n.EndsWith(".cfg.bin"))) { Prevenir("Ce .pck ne contient pas de table .cfg.bin."); return; }
            (pck, cheminPck) = (b, f.Chemin);
            TitreFichiers.Text = f.Titre.TrimStart('\u25CF', '*', ' ');
            Retour.Visibility = Visibility.Visible;
            RechercheFichier.Text = "";
            FaireFiches();
            return;
        }
        Retenir();
        if (pck != null) Ouvrir(cheminPck, f.Chemin);
        else Ouvrir(f.Chemin, null);
    }

    void SortirPck(object sender, RoutedEventArgs e)
    {
        pck = null;
        TitreFichiers.Text = "Tables du jeu";
        Retour.Visibility = Visibility.Collapsed;
        FaireFiches();
    }

    void OuvrirDisque(object sender, RoutedEventArgs e)
    {
        var d = new OpenFileDialog { Filter = "Tables Level-5 (*.cfg.bin)|*.cfg.bin|Tous les fichiers|*.*" };
        if (d.ShowDialog(Fenetre) != true) return;
        Retenir();
        try { Montrer(Seance.OuvrirDisque(d.FileName)); }
        catch (Exception x) when (x is FormatException or IOException or UnauthorizedAccessException) { Prevenir($"{Path.GetFileName(d.FileName)} : {x.Message}."); }
    }

    /// Ouvre une table de la ROM, ou y revient : ses changements non enregistrés sont gardés.
    bool Ouvrir(string chemin, string? interieur)
    {
        Document d;
        string? message;
        try { d = Seance.Ouvrir(chemin, interieur, out message); }
        catch (FormatException x) { Prevenir($"{interieur ?? chemin} : {x.Message}."); return false; }
        Montrer(d);
        MainWindow.Actuelle.Dire(d.PatchLu != null ? $"{d.Titre} : avec les changements de {Mod.Nom}" : "");
        if (message != null) Prevenir(message);
        return true;
    }

    void Montrer(Document d)
    {
        MainWindow.ValiderEnCours(); // la frappe en cours va encore à la table d'avant
        doc = d;
        bornes = null;
        RechercheLigne.Text = "";
        MontrerSortes(null);
    }

    // --- aller d'une ligne à l'autre ---------------------------------------------------------------------
    /// La ligne que l'on regarde, null s'il n'y en a pas (ou dans un fichier du disque).
    Lien? Ici() => doc?.Chemin == null || Sortes.SelectedItem is not SorteLigne s ? null
        : new Lien(doc.Chemin, doc.Interieur, s.Nom, Grille.SelectedItem is VueLigne v ? lignes.IndexOf(v) : 0);

    void Retenir()
    {
        if (Ici() is { } i) avant.Push(i);
        apres.Clear();
        MajFleches();
    }
    void MajFleches() => (Precedente.IsEnabled, Suivante.IsEnabled) = (avant.Count > 0, apres.Count > 0);

    public void Aller(Lien l, bool retenir = true)
    {
        if (retenir) Retenir();
        if (!Ouvrir(l.Chemin, l.Interieur)) return;
        enSilence = true;
        Fichiers.SelectedItem = fiches.Find(f => pck == null ? f.Chemin == l.Chemin : cheminPck == l.Chemin && f.Chemin == l.Interieur);
        enSilence = false;
        if (Sortes.Items.Cast<SorteLigne>().FirstOrDefault(s => s.Nom == l.Ligne) is not { } sorte) { Prevenir($"Il n'y a pas de ligne {l.Ligne} dans cette table."); return; }
        Sortes.SelectedItem = sorte;
        if (l.Rang < lignes.Count) ChoisirVue(lignes[l.Rang]);
        else Prevenir($"{l.Ligne} : la ligne {l.Rang} n'existe pas (il y en a {lignes.Count}).");
    }

    void ChoisirVue(VueLigne v)
    {
        Grille.SelectedItem = v;
        // une page qui vient d'être affichée n'a pas encore de lignes à faire défiler
        Dispatcher.BeginInvoke(() => { if (Grille.Items.Contains(v)) Grille.ScrollIntoView(v); }, DispatcherPriority.Background);
    }

    void Reculer(object sender, RoutedEventArgs e) => Rejouer(avant, apres);
    void Avancer(object sender, RoutedEventArgs e) => Rejouer(apres, avant);
    void Rejouer(Stack<Lien> de, Stack<Lien> vers)
    {
        if (!de.TryPop(out var l)) return;
        if (Ici() is { } i) vers.Push(i);
        Aller(l, false);
        MajFleches();
    }

    /// La case sous la souris ou le curseur, sinon le champ où l'on écrit.
    VueChamp? Case()
    {
        if ((Keyboard.FocusedElement as FrameworkElement)?.DataContext is VueChamp v) return v;
        return Grille.CurrentColumn is { } c ? (Details.ItemsSource as List<VueChamp>)?.ElementAtOrDefault(Grille.Columns.IndexOf(c)) : null;
    }

    void CliquerDroit(object sender, MouseButtonEventArgs e)
    {
        var o = e.OriginalSource as DependencyObject;
        while (o is Visual && o is not DataGridCell) o = VisualTreeHelper.GetParent(o);
        if (o is not DataGridCell c) return;
        if (c.DataContext is VueLigne v && !Grille.SelectedItems.Contains(v)) Grille.SelectedItem = v;
        c.Focus(); // un champ en cours de frappe est validé, et Case() désigne bien celle-ci
        Grille.CurrentCell = new DataGridCellInfo(c);
    }

    void OuvrirMenu(object sender, RoutedEventArgs e)
    {
        var v = Case();
        MenuLien.IsEnabled = v is { ALien: true };
        MenuUsages.IsEnabled = v is { AUsages: true };
    }

    void SuivreCase(object sender, RoutedEventArgs e) { if (Case() is { ALien: true } v) MainWindow.Actuelle.Suivre(v); }
    void UsagesCase(object sender, RoutedEventArgs e) { if (Case() is { AUsages: true } v) MainWindow.Actuelle.MontrerUsages(v.Valeur32); }

    // --- sortes de lignes, lignes ----------------------------------------------------------------------
    void MontrerSortes(uint? choisir)
    {
        version = doc!.Version;
        var vues = new Dictionary<uint, (int nombre, int profondeur)>();
        var ordre = new List<uint>();
        int p = 0;
        foreach (var l in doc!.Cfg.Lignes)
        {
            int m = doc.Cfg.Marque(l);
            if (m < 0) { p = Math.Max(0, p - 1); continue; } // les fins de liste n'ont rien à montrer
            if (!vues.TryGetValue(l.Cle, out var v)) { ordre.Add(l.Cle); v = (0, p); }
            vues[l.Cle] = (v.nombre + 1, v.profondeur);
            if (m > 0) p++;
        }
        var sortes = ordre.Select(c => new SorteLigne(c, doc.Cfg.Nom(c), vues[c].nombre, vues[c].profondeur)).ToList();
        Sortes.ItemsSource = null; // sinon une sorte identique resterait choisie, avec les lignes de la table d'avant
        Sortes.ItemsSource = sortes;
        // par défaut, la sorte qui a le plus de lignes : c'est presque toujours elle que l'on cherche
        Sortes.SelectedItem = sortes.Find(s => s.Cle == choisir) ?? sortes.MaxBy(s => s.Nombre);
        if (sortes.Count == 0) { lignes = []; Grille.ItemsSource = null; ViderDetails(); }
    }

    void ChoisirSorte(object sender, SelectionChangedEventArgs e)
    {
        if (doc == null || Sortes.SelectedItem is not SorteLigne s) return;
        lignes = doc.Cfg.Lignes.Where(l => l.Cle == s.Cle).Select(l => new VueLigne(doc, l, s.Nom)).ToList();
        FaireColonnes(s.Nom, lignes.Max(l => l.Ligne.Valeurs.Length));
        MontrerLignes();
    }

    void FaireColonnes(string nom, int nombre)
    {
        Grille.ItemsSource = null;
        Grille.Columns.Clear();
        for (int c = 0; c < nombre; c++)
        {
            var ch = Champs.De(nom, c);
            var texte = new Style(typeof(TextBlock));
            texte.Setters.Add(new Setter(TextBlock.TextTrimmingProperty, TextTrimming.CharacterEllipsis));
            texte.Setters.Add(new Setter(MarginProperty, new Thickness(6, 2, 6, 2)));
            texte.Triggers.Add(new DataTrigger { Binding = new Binding("Ajoutee"), Value = true, Setters = { new Setter(TextBlock.ForegroundProperty, FindResource("Ajoute")) } });
            texte.Triggers.Add(new DataTrigger { Binding = new Binding($"Modifs[{c}]"), Value = true, Setters = { new Setter(TextBlock.ForegroundProperty, FindResource("Change")) } });
            Grille.Columns.Add(new DataGridTextColumn
            {
                Header = new TextBlock { Text = ch.Nom, ToolTip = $"Colonne {c}" + (ch.Colonne != null ? $" ({ch.Colonne})" : "") + (ch.Aide.Length > 0 ? "\n" + ch.Aide : "") },
                Binding = new Binding($"[{c}]") { Mode = BindingMode.OneWay },
                ElementStyle = texte,
                Width = new DataGridLength(c == 0 ? 170 : 120),
            });
        }
    }

    void MontrerLignes()
    {
        attente.Stop();
        if (doc == null) return;
        IEnumerable<VueLigne> l = lignes;
        if (bornes is var (de, a))
        {
            var dedans = doc.Cfg.Lignes.GetRange(de, a - de).ToHashSet();
            l = l.Where(x => dedans.Contains(x.Ligne));
        }
        string mot = RechercheLigne.Text.Trim();
        if (mot.Length > 0) l = l.Where(x => x.Contient(mot));
        var vues = l.ToList();
        var garder = Grille.SelectedItem as VueLigne;
        Grille.ItemsSource = vues;
        ToutVoir.Visibility = bornes != null ? Visibility.Visible : Visibility.Collapsed;
        MettreTitre(vues.Count);
        if (vues.Count > 0) ChoisirVue(garder != null && vues.Contains(garder) ? garder : vues[0]);
        else ViderDetails();
    }

    void MettreTitre(int visibles) =>
        Titre.Text = $"{doc!.Titre}{(doc.Enregistre ? "" : " *")} - {(visibles == lignes.Count ? $"{visibles}" : $"{visibles} sur {lignes.Count}")} ligne(s)";

    void FiltrerLignes(object sender, TextChangedEventArgs e) { attente.Stop(); attente.Start(); }
    void VoirTout(object sender, RoutedEventArgs e) { bornes = null; MontrerLignes(); }

    // --- champs de la ligne choisie ----------------------------------------------------------------------
    Ligne[] Choisies => Grille.SelectedItems.Cast<VueLigne>().Select(v => v.Ligne).ToArray();

    void ViderDetails()
    {
        TitreLigne.Text = doc == null ? "Choisis une table à gauche" : "Aucune ligne";
        AideLigne.Text = doc == null ? "Cherche par nom (yokai, attaques, boutiques), par fichier ou par carte." : "";
        SousLignes.Children.Clear();
        Details.ItemsSource = null;
    }

    void ChoisirLigne(object sender, SelectionChangedEventArgs e)
    {
        if (doc == null || Grille.SelectedItem is not VueLigne v) { if (Grille.SelectedItems.Count == 0) ViderDetails(); return; }
        var l = v.Ligne;
        var toutes = Choisies.Where(x => x.Valeurs.Length == l.Valeurs.Length).OrderBy(x => x != l).ToArray();
        string nom = doc.Cfg.Nom(l);
        string qui = l.Valeurs.Length > 0 && l.Type(0) == TypeValeur.Entier && Noms.Trouver(l.Valeurs[0], Champs.De(nom, 0).Sorte) is { } n ? $" - {n.Complet}" : "";
        TitreLigne.Text = nom + qui;
        int rang = lignes.IndexOf(v);
        AideLigne.Text = toutes.Length > 1 ? $"{toutes.Length} lignes choisies : une valeur changée s'applique à toutes."
            : $"Ligne numéro {rang} (compté à partir de 0)" + (l.Retiree ? ", retirée" : l.Origine == null ? ", ajoutée" : "");
        Details.ItemsSource = Enumerable.Range(0, l.Valeurs.Length).Select(c => new VueChamp(doc, toutes, Champs.De(nom, c))).ToList();

        SousLignes.Children.Clear();
        int de = doc.Cfg.Lignes.IndexOf(l), a = doc.Cfg.Marque(l) == 0 ? doc.Cfg.FinElement(de) : de + 1;
        foreach (uint cle in doc.Cfg.Lignes.Skip(de + 1).Take(a - de - 1).Where(x => doc.Cfg.Marque(x) == 0).Select(x => x.Cle).Distinct())
        {
            var b = new Button { Content = new TextBlock { Text = $"Voir ses {doc.Cfg.Nom(cle)}" }, Margin = new Thickness(0, 0, 6, 8) };
            b.Click += (_, _) =>
            {
                bornes = (de + 1, a);
                RechercheLigne.Text = "";
                if (Sortes.SelectedItem is SorteLigne s && s.Cle == cle) MontrerLignes();
                else Sortes.SelectedItem = Sortes.Items.Cast<SorteLigne>().First(x => x.Cle == cle);
            };
            SousLignes.Children.Add(b);
        }
    }

    void AllerAuChamp(object sender, MouseButtonEventArgs e)
    {
        if (Grille.CurrentColumn is not { } c || Details.ItemContainerGenerator.ContainerFromIndex(Grille.Columns.IndexOf(c)) is not FrameworkElement f) return;
        f.BringIntoView();
        if (Trouver<TextBox>(f) is { } t) Dispatcher.BeginInvoke(() => { t.Focus(); t.SelectAll(); }, DispatcherPriority.Input);
    }

    static T? Trouver<T>(DependencyObject o) where T : DependencyObject
    {
        for (int i = 0; i < VisualTreeHelper.GetChildrenCount(o); i++)
        {
            var e = VisualTreeHelper.GetChild(o, i);
            if (e as T is { } t || (t = Trouver<T>(e)!) != null) return t;
        }
        return null;
    }

    // --- modifications -----------------------------------------------------------------------------------
    void ToutRafraichir()
    {
        foreach (var v in lignes) v.Rafraichir();
        if (Details.ItemsSource is IEnumerable<VueChamp> champs) foreach (var c in champs) c.Rafraichir();
        if (doc != null && Sortes.SelectedItem != null) MettreTitre(Grille.Items.Count);
    }

    /// Après un ajout, un retrait ou une annulation : tout est relu, la ligne `sur` reste choisie.
    void Relire(Ligne? sur)
    {
        uint? sorte = (Sortes.SelectedItem as SorteLigne)?.Cle;
        bornes = null; // les numéros de lignes ont bougé
        MontrerSortes(sorte);
        if (sur == null || ((List<VueLigne>?)Grille.ItemsSource)?.Find(v => v.Ligne == sur) is not { } vue) return;
        ChoisirVue(vue);
    }

    void Agir(Func<Ligne, Ligne> action)
    {
        MainWindow.ValiderEnCours();
        if (doc == null || Grille.SelectedItem is not VueLigne) return;
        Ligne? sur = null;
        try { foreach (var l in Choisies.OrderBy(doc.Cfg.Lignes.IndexOf).ToArray()) sur = action(l); }
        catch (InvalidOperationException x) { Prevenir(x.Message); }
        if (sur != null) Relire(sur);
    }

    void Dupliquer(object sender, RoutedEventArgs e) => Agir(l => doc!.Dupliquer(l));
    void Retirer(object sender, RoutedEventArgs e) => Agir(l => { doc!.Retirer(l); return l; });
    void Annuler(object sender, RoutedEventArgs e)
    {
        var sur = (Grille.SelectedItem as VueLigne)?.Ligne;
        if (doc != null && doc.Annuler()) Relire(sur);
    }

    void BasculerNoms(object sender, RoutedEventArgs e)
    {
        Reglages.Actuels.MontrerNoms = MenuNoms.IsChecked;
        ToutRafraichir();
    }

    void Clavier(object sender, KeyEventArgs e)
    {
        bool ctrl = Keyboard.Modifiers == ModifierKeys.Control, texte = Keyboard.FocusedElement is TextBox;
        bool alt = Keyboard.Modifiers == ModifierKeys.Alt;
        if (alt && e.SystemKey == Key.Left) Reculer(this, e);
        else if (alt && e.SystemKey == Key.Right) Avancer(this, e);
        else if (e.Key == Key.F12 && Keyboard.Modifiers == ModifierKeys.Shift) UsagesCase(this, e);
        else if (e.Key == Key.F12) SuivreCase(this, e);
        else if (ctrl && e.Key == Key.D) Dupliquer(this, e);
        else if (ctrl && e.Key == Key.Z && !texte) Annuler(this, e); // dans un champ : annule la frappe
        else if (e.Key == Key.Delete && Grille.IsKeyboardFocusWithin) Retirer(this, e);
        else return;
        e.Handled = true;
    }

    void RemettreLigne(object sender, RoutedEventArgs e) => Agir(l =>
    {
        if (l.Origine == null) throw new InvalidOperationException("Cette ligne n'est pas dans le jeu : retire-la avec Suppr.");
        for (int c = 0; c < l.Valeurs.Length; c++) if (!doc!.Cfg.EstNombre(l, c)) doc.Modifier([l], c, l.Origine[c]);
        return l;
    });

    void RemettreTable(object sender, RoutedEventArgs e)
    {
        if (doc == null || MessageBox.Show(Fenetre, $"Abandonner tous les changements de « {doc.Titre} » ?", "Tables", MessageBoxButton.YesNo, MessageBoxImage.Warning,
                MessageBoxResult.No) != MessageBoxResult.Yes) return;
        doc.ToutRemettre();
        Relire(null);
        if (doc.PatchLu != null) MainWindow.Actuelle.Dire("Ctrl+S pour retirer aussi les changements du mod");
    }

    // --- enregistrement ----------------------------------------------------------------------------------
    void EnregistrerMod(object sender, RoutedEventArgs e) => MainWindow.Actuelle.Enregistrer();

    void ExporterPatch(object sender, RoutedEventArgs e)
    {
        MainWindow.ValiderEnCours();
        if (doc == null) return;
        string json;
        int n;
        string? attention;
        try { json = doc.ExporterPatch(out n, out attention); }
        catch (InvalidOperationException x) { Prevenir(x.Message); return; }
        if (n == 0) { Prevenir("Rien n'a changé dans cette table."); return; }
        string nom = (doc.Interieur ?? doc.Chemin!.Split('/')[^1]).Replace(".cfg.bin", "");
        if (!Destination(nom + ".json", "Patch de mod (*.json)|*.json", out string vers)) return;
        File.WriteAllText(vers, json);
        MainWindow.Actuelle.Dire($"{n} modification(s) dans {vers}");
        if (attention != null) Prevenir(attention);
    }

    void ExporterFichier(object sender, RoutedEventArgs e)
    {
        MainWindow.ValiderEnCours();
        if (doc == null) return;
        string nom = doc.Interieur ?? doc.Chemin?.Split('/')[^1] ?? doc.Titre;
        if (!Destination(nom, "Table Level-5 (*.cfg.bin)|*.cfg.bin", out string vers)) return;
        File.WriteAllBytes(vers, doc.Ecrire());
        if (doc.Chemin == null) { doc.Enregistre = true; Seance.Signaler(); }
        else Prevenir("Cette copie contient des données du jeu : garde-la pour toi. Pour distribuer un mod, exporte un patch.");
    }

    bool Destination(string nom, string filtre, out string vers)
    {
        var d = new SaveFileDialog { FileName = nom, Filter = filtre, InitialDirectory = Reglages.Actuels.DossierExport };
        vers = "";
        if (d.ShowDialog(Fenetre) != true) return false;
        vers = d.FileName;
        Reglages.Actuels.DossierExport = Path.GetDirectoryName(vers)!;
        return true;
    }

    // --- outils --------------------------------------------------------------------------------------------
    void ExprNouvelle(object sender, RoutedEventArgs e) => new ExprFenetre(Fenetre, null, null).ShowDialog();
    void ExprPresse(object sender, RoutedEventArgs e) => new ExprFenetre(Fenetre, Clipboard.ContainsText() ? Clipboard.GetText().Trim() : "", null).ShowDialog();

    void ExprLigne(object sender, RoutedEventArgs e)
    {
        var v = (Details.ItemsSource as IEnumerable<VueChamp>)?.FirstOrDefault(c => c.EstExpr && !c.Fige);
        if (v == null) { Prevenir("La ligne choisie n'a pas de CExpression."); return; }
        var d = new ExprFenetre(Fenetre, v.Saisie, $"Utiliser dans {v.Champ.Nom}");
        if (d.ShowDialog() == true) v.Saisie = d.Base64!;
    }

    void ChercherUsages(object sender, RoutedEventArgs e)
    {
        var d = new ChoixNom(Fenetre, null);
        if (d.ShowDialog() == true) MainWindow.Actuelle.MontrerUsages(d.Choisi!.Id);
    }

    void ChercherNom(object sender, RoutedEventArgs e)
    {
        var d = new ChoixNom(Fenetre, null);
        if (d.ShowDialog() == true) RechercheLigne.Text = Reglages.Actuels.MontrerNoms ? d.Choisi!.Complet : $"0x{d.Choisi!.Id:X8}";
    }
}
