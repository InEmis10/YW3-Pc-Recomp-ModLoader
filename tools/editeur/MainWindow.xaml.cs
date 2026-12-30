using System.ComponentModel;
using System.Diagnostics;
using System.IO;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Input;
using System.Windows.Media;
using YokaiWatch3Editor.Core;
using YokaiWatch3Editor.Outils;
using Microsoft.Win32;

namespace YokaiWatch3Editor;

public partial class MainWindow : Window
{
    readonly Dictionary<string, FrameworkElement> pages = [];

    /// La ROM est ouverte (noms : false), puis tous les noms sont lus (true).
    public static event Action<bool>? RomPrete;

    /// Un autre mod est choisi : relire ce qui est montré.
    public static event Action? ModChange;
    public static MainWindow Actuelle => (MainWindow)Application.Current.MainWindow;

    public MainWindow()
    {
        InitializeComponent();
        AppliquerMenu();
        Liste.ItemsSource = Registre.Outils;
        Liste.SelectedItem = Array.Find(Registre.Outils, o => o.Cle == Reglages.Actuels.DernierOutil) ?? Registre.Outils[0];
        Loaded += async (_, _) => await OuvrirRom();
    }

    void BasculerMenu(object sender, RoutedEventArgs e)
    {
        Reglages.Actuels.MenuReplie = !Reglages.Actuels.MenuReplie;
        AppliquerMenu();
    }

    /// Menu de gauche ouvert, ou replié sur ses icônes.
    void AppliquerMenu()
    {
        bool replie = Reglages.Actuels.MenuReplie;
        var textes = replie ? Visibility.Collapsed : Visibility.Visible;
        Cote.Width = replie ? 60 : 225;
        TitreMenu.Visibility = Etat.Visibility = textes;
        Liste.Tag = textes; // les noms des outils s'y attachent
        BoutonMenu.Content = replie ? "\uE72A" : "\uE72B"; // flèches droite, gauche
        BoutonMenu.ToolTip = replie ? "Ouvrir le menu" : "Replier le menu";
        DockPanel.SetDock(BoutonMenu, replie ? Dock.Left : Dock.Right);
        string etat = Mod.Nom is { } nom ? nom + (Mod.Desactive ? " (désactivé)" : "") : "aucun";
        Bouton(BoutonMod, "\uE8F1", $"Mod : {etat}", $"Mod en cours : {etat}\nTes changements s'y enregistrent. Clique pour en changer ou en créer un.");
        Bouton(BoutonVerifier, "\uE73E", "Vérifier le mod", "Applique les patchs sans lancer le jeu, et montre les erreurs et les conflits entre mods");
        Bouton(BoutonLancer, "\uE768", "Tester en jeu", "Enregistre, puis lance le jeu avec tes mods");
        Bouton(BoutonJeu, "\uE8B7", "Dossier du jeu...", "Dossier du jeu");
        // replié, l'état de la ROM (et ses erreurs) reste lisible au survol
        if (replie) BoutonJeu.SetBinding(ToolTipProperty, new Binding("Text") { Source = Etat });

        void Bouton(Button b, string icone, string texte, string aide)
        {
            var t = (TextBlock)b.Content;
            t.Text = replie ? icone : texte;
            if (replie) t.FontFamily = new FontFamily("Segoe Fluent Icons, Segoe MDL2 Assets");
            else t.ClearValue(TextBlock.FontFamilyProperty);
            b.ToolTip = aide;
        }
    }

    // --- d'un outil à l'autre ------------------------------------------------------------------------------
    public void Dire(string s) => Info.Text = s;

    /// Le champ en cours de frappe compte aussi, même si l'on clique tout de suite sur un bouton.
    public static void ValiderEnCours()
    {
        if (Keyboard.FocusedElement is TextBox { DataContext: VueChamp } t) t.GetBindingExpression(TextBox.TextProperty)?.UpdateSource();
    }

    /// Montre une ligne dans la page des tables.
    public void Aller(Lien l)
    {
        Page<CfgBinPage>("cfgbin").Aller(l);
        Activate();
    }

    T Page<T>(string cle) where T : FrameworkElement
    {
        Liste.SelectedItem = Array.Find(Registre.Outils, o => o.Cle == cle);
        return (T)pages[cle];
    }
    public void MontrerEnchainement(Placement p) => Page<EnchainementPage>("enchainements").Aller(p);
    public void MontrerSurLaCarte(Placement p) => Page<CartePage>("cartes").Aller(p);
    public void MontrerLesCartes() => Page<CartePage>("cartes");

    /// Ouvre la ligne que désigne un champ.
    public async void Suivre(VueChamp v)
    {
        ValiderEnCours();
        Dire("Recherche de la ligne...");
        var cible = await v.Cible();
        Dire(cible == null ? "Aucune autre ligne du jeu ne définit cet identifiant : essaie « Où est-ce utilisé ? » (Maj+F12)" : "");
        if (cible != null) Aller(cible);
    }

    public void MontrerUsages(uint id)
    {
        ValiderEnCours();
        new UsagesFenetre(this, id).Show();
    }

    void Clavier(object sender, KeyEventArgs e)
    {
        if (e.Key != Key.S || Keyboard.Modifiers != ModifierKeys.Control) return;
        Enregistrer();
        e.Handled = true;
    }

    // --- mod en cours, essai en jeu ----------------------------------------------------------------------
    /// Tout ce qui a changé, dans tous les outils. Faux : pas fait (annulé, ou erreur déjà montrée).
    public bool Enregistrer()
    {
        ValiderEnCours();
        bool ok = Seance.Enregistrer(this, out string message);
        Dire(message);
        return ok;
    }

    void CliquerMod(object sender, RoutedEventArgs e)
    {
        ValiderEnCours();
        // le travail ouvert appartient au mod actuel : l'enregistrer ou l'abandonner avant d'en changer
        if (Mod.Dossier != null && !Seance.PeutFermer(this, false)) return;
        ChoisirMod(Mod.Dossier != null);
    }

    /// Demande le mod où enregistrer. `tout` : relire aussi les tables qui ont du travail. Faux : annulé.
    public bool ChoisirMod(bool tout = false)
    {
        bool ok = new ChoixMod(this).ShowDialog() == true;
        AppliquerMenu();
        if (!ok) return false;
        Seance.Fermer(tout);
        if (Noms.Prets) Creation.NommerAjouts();
        ModChange?.Invoke();
        return true;
    }

    /// Enregistre et vérifie que le lanceur est là et que le mod sera lu. Faux : inutile de continuer.
    bool PretPourLeJeu(string titre, string dejaLance)
    {
        if (!Enregistrer()) return false;
        AppliquerMenu(); // le mod a pu être activé ou désactivé en jeu
        void Prevenir(string s) => MessageBox.Show(this, s, titre, MessageBoxButton.OK, MessageBoxImage.Information);
        string lanceur = Path.Combine(Reglages.Actuels.DossierJeu, "YW3Mods.exe");
        if (!File.Exists(lanceur))
        {
            Prevenir("YW3Mods.exe n'est pas dans le dossier du jeu : installe d'abord le chargeur (cible « deploy »).");
            return false;
        }
        if (!Placements.LanceurAJour(lanceur))
        {
            Prevenir("Le chargeur installé dans le jeu est plus ancien que l'éditeur : il ne connaît pas les enchaînements, et tes personnages resteraient muets.\n\nFerme le jeu, puis installe le nouveau (cible « deploy », ou chargeur\\installer.ps1 dans le SDK).");
            return false;
        }
        if (Process.GetProcessesByName("YW3Mods").Length > 0) { Prevenir(dejaLance); return false; }
        if (Mod.Dossier != null && !Mod.DansLeJeu) Prevenir($"« {Mod.Nom} » n'est pas dans Data\\mods\\yw3 : copie-le dans le jeu (cible « deploy ») pour voir ses changements.");
        if (XqSeance.Perimes() is { Count: > 0 } faux)
            Prevenir($"Ces scripts ne compilent pas encore : le jeu garde leur version d'avant.\n{string.Join("\n", faux.Take(8).Select(s => "- " + s))}{(faux.Count > 8 ? "\n..." : "")}\n\nOuvre-les dans « Scripts du jeu » pour voir leurs erreurs.");
        if (Mod.DansLeJeu && Mod.Desactive) Prevenir($"« {Mod.Nom} » est désactivé : active-le en jeu (F10) pour voir ses changements.");
        return true;
    }

    async void Verifier(object sender, RoutedEventArgs e)
    {
        const string titre = "Vérifier le mod";
        if (!PretPourLeJeu(titre, "Le jeu tourne : ferme-le d'abord, car la vérification refait les fichiers qu'il lit.")) return;
        BoutonVerifier.IsEnabled = BoutonLancer.IsEnabled = false;
        Dire("Vérification des mods...");
        string? erreur;
        try { erreur = await ControleFenetre.Verifier(this, Reglages.Actuels.DossierJeu); }
        catch (Exception x) when (x is Win32Exception or IOException or UnauthorizedAccessException) { erreur = x.Message; }
        finally { BoutonVerifier.IsEnabled = BoutonLancer.IsEnabled = true; }
        Dire("");
        if (erreur != null) MessageBox.Show(this, erreur, titre, MessageBoxButton.OK, MessageBoxImage.Warning);
    }

    void Lancer(object sender, RoutedEventArgs e)
    {
        if (!PretPourLeJeu("Tester en jeu", "Le jeu tourne déjà et tes changements sont enregistrés.\nDans le jeu : F10, puis « Redémarrer » pour les appliquer.")) return;
        string jeu = Reglages.Actuels.DossierJeu;
        Process.Start(new ProcessStartInfo(Path.Combine(jeu, "YW3Mods.exe")) { WorkingDirectory = jeu, UseShellExecute = true })?.Dispose();
    }

    async Task OuvrirRom()
    {
        string jeu = Reglages.Actuels.DossierJeu;
        if (jeu.Length == 0) { Etat.Text = "Choisis le dossier du jeu (celui d'Engine.exe) pour lire ses tables."; return; }
        Etat.Text = "Ouverture de la ROM...";
        if (await Task.Run(() => Rom.Ouvrir(jeu)) is { } erreur) { Etat.Text = erreur; return; }
        Reglages.Enregistrer();
        int tables = Rom.Fichiers.Count(f => f.EndsWith(".cfg.bin"));
        Etat.Text = $"{tables} tables. Lecture des noms...";
        RomPrete?.Invoke(false);
        await Task.Run(Noms.Charger);
        Creation.NommerAjouts();
        Etat.Text = $"{tables} tables, {Noms.Nombre} identifiants connus (textes : {Noms.Langue})";
        RomPrete?.Invoke(true);
        _ = Noms.LireScenes();
    }

    async void ChoisirJeu(object sender, RoutedEventArgs e)
    {
        var d = new OpenFolderDialog { Title = "Dossier du jeu (contient Engine.exe)", InitialDirectory = Reglages.Actuels.DossierJeu };
        if (d.ShowDialog(this) != true) return;
        Reglages.Actuels.DossierJeu = d.FolderName;
        Reglages.Enregistrer();
        if (Rom.Ouverte) Etat.Text = "Dossier retenu : il sera utilisé au prochain lancement de l'éditeur.";
        else await OuvrirRom();
    }

    void Changer(object sender, SelectionChangedEventArgs e)
    {
        if (Liste.SelectedItem is not Outil o) return;
        if (!pages.TryGetValue(o.Cle, out var page)) pages[o.Cle] = page = o.Page();
        Contenu.Content = page;
        Reglages.Actuels.DernierOutil = o.Cle;
    }

    protected override void OnClosing(CancelEventArgs e)
    {
        ValiderEnCours();
        if (!Seance.PeutFermer(this, true)) { e.Cancel = true; return; }
        Reglages.Enregistrer();
        foreach (var s in pages.Values.OfType<IDisposable>()) s.Dispose();
        base.OnClosing(e);
    }
}
