using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Threading;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Éditeur des scripts .xq : lus dans la ROM, vérifiés pendant la frappe, enregistrés dans le mod en cours.
public partial class XqPage : UserControl
{
    const string Accueil = "Choisis un script dans la liste. Il s'ouvre en clair ; tes changements vont dans le mod en cours (Ctrl+S).";

    readonly Dictionary<string, XqEditeur> editeurs = [];
    readonly DispatcherTimer attente = new() { Interval = TimeSpan.FromMilliseconds(400) }; // vérifier quand la frappe s'arrête
    List<Fiche> fiches = [];
    XqEditeur? actuel;
    string marques = "";
    bool enSilence;
    int demande; // la dernière ouverture demandée : les autres sont oubliées

    public XqPage()
    {
        InitializeComponent();
        Titre.Text = "Scripts du jeu (.xq)";
        Dire(Accueil, "Doux");
        attente.Tick += (_, _) => { attente.Stop(); Verifier(); };
        MainWindow.RomPrete += noms => { if (noms) AvecScenes(); else FaireFiches(); };
        MainWindow.ModChange += SurMod;
        Seance.Change += () => { if (IsVisible) Marquer(); };
        IsVisibleChanged += (_, _) => { if (IsVisible) Marquer(); };
        if (Noms.Prets) AvecScenes();
        else if (Rom.Ouverte) FaireFiches();
    }

    Window Fenetre => Window.GetWindow(this)!;

    void Dire(string s, string couleur)
    {
        Bilan.Text = s;
        Bilan.Foreground = (Brush)FindResource(couleur);
    }

    // --- liste -----------------------------------------------------------------------------------------
    async void AvecScenes()
    {
        FaireFiches();
        await Noms.LireScenes(); // le début du texte de chaque scène
        FaireFiches();
    }

    static string Marques() => string.Join("|", XqSeance.AEnregistrer.Select(d => d.Chemin).Concat(XqSeance.DuMod().Order(StringComparer.Ordinal).Prepend(">")));

    void Marquer()
    {
        if (Rom.Ouverte && Marques() != marques) FaireFiches();
        Nommer();
    }

    void FaireFiches()
    {
        marques = Marques();
        var modifies = XqSeance.AEnregistrer.Select(d => d.Chemin).ToHashSet();
        var duMod = XqSeance.DuMod();
        var scenes = Noms.Liste("scene").DistinctBy(n => n.Id).ToDictionary(n => n.Id, n => n.Texte);
        fiches = XqRom.Chemins.Select(c =>
        {
            int p = c.LastIndexOf('/');
            string nom = c[(p + 1)..^3], carte = Noms.CarteDe(c[..^3]), scene = scenes.GetValueOrDefault(CfgBin.Crc(nom), "");
            if (scene.IndexOf(" : ", StringComparison.Ordinal) is >= 0 and var deux) scene = scene[(deux + 3)..];
            bool mod = duMod.Contains(c);
            string detail = string.Join(" - ", new[] { mod ? $"modifié par {Mod.Nom}" : "", carte, scene, c[..p] }.Where(x => x.Length > 0));
            return new Fiche(c, (modifies.Contains(c) ? "* " : mod ? "\u25CF " : "") + nom, detail, $"{c} {Noms.Normaliser(carte + " " + scene)}{(mod ? " modifie" : "")}".ToLowerInvariant());
        }).OrderBy(f => f.Titre[0] is '\u25CF' or '*' ? 0 : 1).ToList();
        Filtrer(this, null!);
    }

    void Filtrer(object sender, TextChangedEventArgs e)
    {
        string[] mots = Recherche.Text.ToLowerInvariant().Split(' ', StringSplitOptions.RemoveEmptyEntries);
        enSilence = true;
        var vues = fiches.Where(f => mots.All(m => f.Cherche.Contains(m) || Noms.Normaliser(m) is { Length: > 0 } n && f.Cherche.Contains(n))).ToList();
        Fichiers.ItemsSource = vues;
        Fichiers.SelectedItem = vues.Find(f => f.Chemin == actuel?.Doc.Chemin);
        TitreListe.Text = fiches.Count == 0 ? "Scripts du jeu" : $"Scripts du jeu ({vues.Count})";
        enSilence = false;
    }

    void Choisir(object sender, SelectionChangedEventArgs e)
    {
        if (!enSilence && Fichiers.SelectedItem is Fiche f) Ouvrir(f.Chemin);
    }

    // --- ouvrir ----------------------------------------------------------------------------------------
    /// `fonction` : où aller dans le script.
    async void Ouvrir(string chemin, string? fonction = null)
    {
        int moi = ++demande;
        if (!editeurs.TryGetValue(chemin, out var ed))
        {
            Dire(XqSeance.Jeu().IsCompleted ? "Ouverture..." : "Lecture de toutes les fonctions du jeu : quelques secondes, la première fois seulement...", "Doux");
            XqDocument doc;
            try { doc = await XqSeance.Ouvrir(chemin); }
            catch (XqErreur x)
            {
                if (moi == demande) Dire($"{chemin} : {x.Message}.", "Erreur");
                return;
            }
            if (!editeurs.TryGetValue(chemin, out ed)) // demandé deux fois
            {
                editeurs[chemin] = ed = new XqEditeur(doc, await XqSeance.Jeu());
                Preparer(ed);
                if (doc.Attention != null) MessageBox.Show(Fenetre, doc.Attention, "Scripts", MessageBoxButton.OK, MessageBoxImage.Information);
            }
            if (moi != demande) return; // un autre a été choisi entre-temps
        }
        actuel = ed;
        Place.Content = ed;
        BoutonRemettre.IsEnabled = Cherche.IsEnabled = true;
        Aide.Text = "";
        Nommer();
        enSilence = true;
        Fichiers.SelectedItem = (Fichiers.ItemsSource as List<Fiche>)?.Find(f => f.Chemin == chemin);
        enSilence = false;
        Verifier();
        if (fonction != null && XqCompletion.Place(ed.Texte.Text, fonction) is >= 0 and var ou) ed.Montrer(ou, fonction.Length);
    }

    void Preparer(XqEditeur ed)
    {
        ed.Change += () => { attente.Stop(); attente.Start(); };
        ed.Curseur += async () =>
        {
            if (ed == actuel) Aide.Text = XqCompletion.Aide(ed.Texte.Text, ed.Texte.CaretIndex, await XqSeance.Jeu());
        };
        var menu = new ContextMenu();
        void Ajouter(string titre, string touche, Action a)
        {
            var i = new MenuItem { Header = titre, InputGestureText = touche };
            i.Click += (_, _) => a();
            menu.Items.Add(i);
        }
        Ajouter("Ouvrir cette fonction", "F12", SuivreFonction);
        menu.Items.Add(new Separator());
        foreach (var c in new[] { ApplicationCommands.Cut, ApplicationCommands.Copy, ApplicationCommands.Paste }) menu.Items.Add(new MenuItem { Command = c, CommandTarget = ed.Texte });
        ed.Texte.ContextMenu = menu;
    }

    void Nommer()
    {
        if (actuel == null) return;
        Titre.Text = (actuel.Doc.Modifie ? "* " : "") + actuel.Doc.Chemin;
        Titre.ToolTip = actuel.Doc.Chemin;
    }

    /// Un autre mod : les scripts sans travail en cours sont relus.
    void SurMod()
    {
        foreach (var (chemin, ed) in editeurs.ToArray()) if (!XqSeance.EstOuvert(ed.Doc)) editeurs.Remove(chemin);
        if (Rom.Ouverte) FaireFiches();
        if (actuel != null && !editeurs.ContainsKey(actuel.Doc.Chemin)) Ouvrir(actuel.Doc.Chemin);
    }

    void Remettre(object sender, RoutedEventArgs e)
    {
        if (actuel == null || actuel.Doc.Lire() == actuel.Doc.DuJeu) return;
        if (MessageBox.Show(Fenetre, "Remettre ce script comme dans le jeu ? Ctrl+Z revient en arrière.\nCtrl+S retirera ensuite sa version du mod.", "Scripts",
                MessageBoxButton.YesNo, MessageBoxImage.Question) != MessageBoxResult.Yes) return;
        actuel.Texte.SelectAll();
        actuel.Texte.SelectedText = actuel.Doc.DuJeu.Replace("\n", "\r\n"); // pas .Text, qui oublierait Ctrl+Z
        actuel.Montrer(0, 0);
    }

    // --- vérification ----------------------------------------------------------------------------------
    async void Verifier()
    {
        if (actuel is not { } ed) return;
        string texte = ed.Doc.Lire();
        XqJeu jeu = await XqSeance.Jeu();
        var toutes = await Task.Run(() => XqVerification.Verifier(texte, jeu).remarques);
        if (ed != actuel || attente.IsEnabled) return; // déjà dépassée
        // le jeu a ses propres écarts : seuls les nouveaux comptent
        var liste = toutes.Where(r => r.Grave || !ed.Doc.Connus.Contains(r.Message)).ToList();
        int e = liste.Count(r => r.Grave), a = liste.Count - e, caches = toutes.Count - liste.Count;
        ed.Marquer(liste);
        Remarques.ItemsSource = liste;
        Dire((e > 0 ? $"Ne compile pas : {e} erreur(s)" : a > 0 ? $"Compile, avec {a} avertissement(s)" : "Compile sans remarque")
            + (caches > 0 ? $" ({caches} remarque(s) sur des appels déjà dans le jeu, cachées)" : ""), e > 0 ? "Erreur" : a > 0 ? "Change" : "Ajoute");
    }

    void AllerRemarque(object sender, MouseButtonEventArgs e)
    {
        if ((e.OriginalSource as FrameworkElement)?.DataContext is XqRemarque r) actuel?.AllerLigne(r.Ligne);
    }

    // --- clavier ---------------------------------------------------------------------------------------
    void Clavier(object sender, KeyEventArgs e)
    {
        if (actuel == null) return;
        if (e.Key == Key.F && Keyboard.Modifiers == ModifierKeys.Control)
        {
            if (actuel.Texte.SelectedText is { Length: > 0 and < 100 } s && !s.Contains('\n')) Cherche.Text = s;
            Cherche.Focus();
            Cherche.SelectAll();
        }
        else if (e.Key == Key.F3) Chercher(Keyboard.Modifiers == ModifierKeys.Shift);
        else if (e.Key == Key.F12) SuivreFonction();
        else return;
        e.Handled = true;
    }

    void ChercherEntree(object sender, KeyEventArgs e) { if (e.Key == Key.Enter) Chercher(Keyboard.Modifiers == ModifierKeys.Shift); }

    void Chercher(bool avant)
    {
        if (Cherche.Text.Length > 0 && actuel != null) MainWindow.Actuelle.Dire(actuel.Chercher(Cherche.Text, avant) ? "" : $"« {Cherche.Text} » n'est pas dans ce script");
    }

    /// Ouvre la fonction dont le nom est sous le curseur, dans ce script ou dans celui qui la contient.
    async void SuivreFonction()
    {
        if (actuel is not { } ed) return;
        string t = ed.Texte.Text, nom = XqCompletion.Mot(t, ed.Texte.SelectionStart);
        if (nom.Length == 0) return;
        if (XqCompletion.Place(t, nom) is >= 0 and var ou) { ed.Montrer(ou, nom.Length); return; }
        XqJeu jeu = await XqSeance.Jeu();
        if (!jeu.Fonctions.TryGetValue(CfgBin.Crc(nom), out var f))
        {
            MainWindow.Actuelle.Dire(XqTexte.NumeroCommande.ContainsKey(nom) || XqTexte.NumeroInconnu(nom) >= 0 ? $"{nom} est une commande du moteur : elle n'a pas de script" : $"Aucun script du jeu ne contient {nom}");
            return;
        }
        if (f.Scripts.Count == 1) { Ouvrir(f.Scripts.Min!, nom); return; }
        var menu = new ContextMenu { PlacementTarget = ed.Texte, Placement = System.Windows.Controls.Primitives.PlacementMode.MousePoint };
        foreach (string s in f.Scripts.Take(30))
        {
            var i = new MenuItem { Header = s.Replace("_", "__") }; // « _ » seul soulignerait la lettre suivante
            i.Click += (_, _) => Ouvrir(s, nom);
            menu.Items.Add(i);
        }
        if (f.Scripts.Count > 30) menu.Items.Add(new MenuItem { Header = $"et {f.Scripts.Count - 30} autres", IsEnabled = false });
        menu.IsOpen = true;
    }
}
