using System.IO;
using System.Windows;
using System.Windows.Controls;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Un Yo-kai dans la liste de gauche.
public sealed record YokaiFiche(uint Id, string Titre, string Detail, string Cherche);

/// Un cadre de la fiche : des champs d'une même ligne.
public sealed record Groupe(string Titre, string Note, Document Doc, Ligne Ligne, List<VueChamp> Champs)
{
    public string Table => $"{Doc.Titre}, {Doc.Cfg.Nom(Ligne)}";
    public Visibility NoteVisible => Note.Length > 0 ? Visibility.Visible : Visibility.Collapsed;
}

/// Un Yo-kai sur une seule page : ses lignes dans les tables chara_param, chara_base, battle_chara_param et les textes.
/// Les tables sont celles de Seance : ce qui change ici change aussi dans la page des tables.
public partial class YokaiPage : UserControl
{
    uint id;                 // 0 : aucun Yo-kai choisi
    List<YokaiFiche> fiches = [];
    bool perimee, enSilence;
    CreationVue? creation;   // le formulaire « Créer un Yo-kai », quand il est ouvert

    public YokaiPage()
    {
        InitializeComponent();
        MainWindow.RomPrete += noms => { if (noms) FaireListe(); };
        Seance.Change += () => { if (IsVisible) MettreAJour(); else perimee = true; };
        MainWindow.ModChange += () => { FaireListe(); if (creation == null) Montrer(); };
        IsVisibleChanged += (_, _) => { if (IsVisible && perimee) { FaireListe(); MettreAJour(); } };
        if (Noms.Prets) FaireListe();
        else Compte.Text = "Lecture des noms...";
    }

    static Document? Table(string debut)
    {
        try { return Noms.CheminTable(debut) is { } c ? Seance.Ouvrir(c, null, out _) : null; }
        catch (FormatException) { return null; }
    }
    static Document? Param => Table("data/res/character/chara_param_");
    static Document? Base => Table("data/res/character/chara_base_");
    static Document? Combat => Table("data/res/character/battle_chara_param_");

    static Document? Textes(string nom)
    {
        try { return Seance.Ouvrir($"data/res/text/{nom}_{Noms.Langue}.cfg.bin", null, out _); }
        catch (FormatException) { return null; }
    }

    static IEnumerable<Ligne> Lignes(Document? d, params string[] noms) => d == null ? [] : d.Cfg.Lignes.Where(l => !l.Retiree && noms.Contains(d.Cfg.Nom(l)));
    static Ligne? Trouver(Document? d, uint id, params string[] noms) => Lignes(d, noms).FirstOrDefault(l => l.Valeurs[0] == id);

    // --- liste ---------------------------------------------------------------------------------------------
    void FaireListe()
    {
        var param = Param;
        if (param == null) { Compte.Text = "Table des Yo-kai illisible."; return; }
        if (Noms.Prets) Creation.NommerAjouts(); // un nom a pu changer
        var ajoutes = Apparence.DuMod(Mod.Dossier).Keys.Select(Creation.IdFiche).ToHashSet();
        var bases = Lignes(Base, "CHARA_BASE_YOKAI_INFO").GroupBy(l => l.Valeurs[0]).ToDictionary(g => g.Key, g => g.First());
        fiches = Lignes(param, "CHARA_PARAM_INFO").Select(l =>
        {
            uint n = l.Valeurs[0];
            int numero = (int)l.Valeurs[3];
            string titre = Noms.Trouver(n, "yokai") is { Sorte: "yokai" } nom ? nom.Complet : $"0x{n:X8}";
            var d = new List<string>();
            if (ajoutes.Contains(n)) d.Add("ajouté");
            if (numero > 0) d.Add($"n° {numero}");
            if (bases.TryGetValue(l.Valeurs[1], out var b))
            {
                d.Add("rang " + Dit(b, 14));
                d.Add(Dit(b, 23));
            }
            return (numero, f: new YokaiFiche(n, titre, string.Join(" - ", d), $"{Noms.Normaliser(titre)} 0x{n:x8} {numero}"));

            string Dit(Ligne x, int c) => Champs.De("CHARA_BASE_YOKAI_INFO", c).Valeurs.GetValueOrDefault((int)x.Valeurs[c], "aucun");
        }).OrderBy(x => x.numero > 0 ? 0 : x.f.Titre.StartsWith("0x") ? 2 : 1).ThenBy(x => x.numero).ThenBy(x => x.f.Titre, StringComparer.CurrentCultureIgnoreCase).Select(x => x.f).ToList();
        Filtrer(this, null!);
    }

    void Filtrer(object sender, TextChangedEventArgs e)
    {
        string brut = Recherche.Text.Trim().ToLowerInvariant(), mot = Noms.Normaliser(brut);
        var vues = fiches.Where(f => f.Cherche.Contains(mot) || brut.Length > 0 && f.Cherche.Contains(brut)).ToList();
        enSilence = true;
        Liste.ItemsSource = vues;
        Liste.SelectedItem = vues.Find(f => f.Id == id);
        enSilence = false;
        Compte.Text = $"{vues.Count} Yo-kai";
    }

    void Choisir(object sender, SelectionChangedEventArgs e)
    {
        if (enSilence || Liste.SelectedItem is not YokaiFiche f) return;
        MainWindow.ValiderEnCours(); // le champ en cours de frappe appartient au Yo-kai d'avant
        if (creation != null) { creation.PartirDe(f.Id); return; } // le nouveau part d'un autre
        id = f.Id;
        Montrer();
        Defile.ScrollToTop();
    }

    // --- créer, supprimer ----------------------------------------------------------------------------------
    void Creer(object sender, RoutedEventArgs e)
    {
        if (!Noms.Prets) { MainWindow.Actuelle.Dire("Encore un instant : les noms du jeu sont en cours de lecture."); return; }
        MainWindow.ValiderEnCours();
        uint depart = id != 0 && Creation.ModelePossible(id) != null ? id : fiches.Find(f => Creation.ModelePossible(f.Id) != null)?.Id ?? 0;
        if (depart == 0) return;
        creation = new CreationVue(depart);
        creation.Fini += FinirCreation;
        Formulaire.Content = creation;
        Titre.Text = "Créer un Yo-kai";
        (Formulaire.Visibility, Defile.Visibility) = (Visibility.Visible, Visibility.Collapsed);
        BoutonUsages.Visibility = BoutonSupprimer.Visibility = Visibility.Collapsed;
        BoutonCreer.IsEnabled = false;
    }

    void FinirCreation(uint nouveau)
    {
        creation = null;
        Formulaire.Content = null;
        (Formulaire.Visibility, Defile.Visibility) = (Visibility.Collapsed, Visibility.Visible);
        BoutonCreer.IsEnabled = true;
        if (nouveau != 0)
        {
            id = nouveau;
            Recherche.Text = "";
        }
        FaireListe();
        if (Liste.SelectedItem != null) Liste.ScrollIntoView(Liste.SelectedItem);
        if (id == 0) Titre.Text = "Choisis un Yo-kai à gauche";
        Montrer();
        Defile.ScrollToTop();
    }

    void Supprimer(object sender, RoutedEventArgs e)
    {
        if (Creation.Ajoute(id) is not { } nom) return;
        int fichiers = Apparence.Tous(nom).Count;
        if (MessageBox.Show(MainWindow.Actuelle, $"Retirer « {Titre.Text} » de {Mod.Nom} ?\n\nSes lignes dans les tables{(fichiers > 0 ? $" et ses {fichiers} fichier(s) dans le mod" : "")} seront effacés, "
                + "et le mod enregistré. Une partie sauvegardée qui le contient peut mal se charger sans lui.",
                "Supprimer un Yo-kai", MessageBoxButton.YesNo, MessageBoxImage.Warning) != MessageBoxResult.Yes) return;
        try { Seance.EnBloc(() => Creation.Supprimer(nom)); }
        catch (Exception x) when (x is IOException or UnauthorizedAccessException or FormatException or InvalidOperationException)
        {
            MessageBox.Show(MainWindow.Actuelle, x.Message, "Supprimer un Yo-kai", MessageBoxButton.OK, MessageBoxImage.Error);
            return;
        }
        MainWindow.Actuelle.Enregistrer();
        id = 0;
        FaireListe();
        Groupes.ItemsSource = null;
        CadreFichiers.Visibility = BoutonUsages.Visibility = BoutonSupprimer.Visibility = Visibility.Collapsed;
        Titre.Text = "Choisis un Yo-kai à gauche";
    }

    // --- fiche ---------------------------------------------------------------------------------------------
    static readonly (int, string)[] stats =
    [
        (5, "PV, niveau 1"), (10, "PV, niveau 99"), (6, "Force, niveau 1"), (11, "Force, niveau 99"), (7, "Esprit, niveau 1"), (12, "Esprit, niveau 99"),
        (8, "Défense, niveau 1"), (13, "Défense, niveau 99"), (9, "Vitesse, niveau 1"), (14, "Vitesse, niveau 99"), (16, "Résiste à (probable)"), (17, "Faible à (probable)"),
    ];
    static readonly (int, string)[] attaques =
    [
        (19, "Attaque de base"), (20, "Fréquence, en %"), (21, "Technique"), (22, "Fréquence, en %"), (23, "Inspiritation"), (24, "Fréquence, en %"),
        (25, "Garde"), (26, "Fréquence, en %"), (27, "Technique ultime"), (28, "Capacité"),
    ];

    List<Groupe> Faire()
    {
        var sortie = new List<Groupe>();
        var param = Param;
        if (param == null || Trouver(param, id, "CHARA_PARAM_INFO") is not { } p) return sortie;
        void Groupe(string titre, Document? d, Ligne? l, string note, params (int col, string nom)[] champs)
        {
            if (d != null && l != null)
                sortie.Add(new Groupe(titre, note, d, l, champs.Where(c => c.col < l.Valeurs.Length).Select(c => new VueChamp(d, [l], Champs.De(d.Cfg.Nom(l), c.col), c.nom)).ToList()));
        }
        string Partage(IEnumerable<Ligne> autres)
        {
            var noms = autres.Where(l => l != p).Select(l => Noms.Trouver(l.Valeurs[0], "yokai")?.Complet ?? $"0x{l.Valeurs[0]:X8}").ToList();
            return noms.Count == 0 ? "" : "Change aussi pour : " + string.Join(", ", noms.Take(8)) + (noms.Count > 8 ? $" et {noms.Count - 8} autres" : "");
        }

        var memeBase = Lignes(param, "CHARA_PARAM_INFO").Where(l => l.Valeurs[1] == p.Valeurs[1]).ToList();
        string communs = Partage(memeBase);
        var apparence = Base;
        var b = Trouver(apparence, p.Valeurs[1], "CHARA_BASE_YOKAI_INFO", "CHARA_BASE_INFO");
        Groupe("Statistiques", param, p, "", stats);
        Groupe("Attaques", param, p, "", attaques);

        Groupe("Fusion et évolution", param, p, "", (37, "Sert d'ingrédient de fusion"), (38, "Ligne d'évolution (-1 : n'évolue pas)"));
        if (p.Valeurs.Length > 38 && (int)p.Valeurs[38] >= 0)
        {
            // le jeu compte aussi les lignes ajoutées, pas celles qui sont retirées
            var evolution = Lignes(param, "CHARA_EVOLVE_INFO").ElementAtOrDefault((int)p.Valeurs[38]);
            Groupe("Son évolution", param, evolution, Partage(Lignes(param, "CHARA_PARAM_INFO").Where(l => l.Valeurs.Length > 38 && l.Valeurs[38] == p.Valeurs[38])),
                (0, "Devient"), (1, "Au niveau"));
        }
        if (b != null && apparence!.Cfg.Nom(b) == "CHARA_BASE_YOKAI_INFO")
            Groupe("Rang, tribu et goûts", apparence, b, communs, (14, "Rang"), (23, "Tribu"), (19, "Aliment préféré"), (20, "Aliment détesté (probable)"));

        var combat = Combat;
        Groupe("Quand il est battu", combat, Trouver(combat, id, "BATTLE_CHARA_PARAM_INFO"), "",
            (3, "Expérience (probable)"), (4, "Argent en centimes (probable)"), (5, "Objet laissé"), (6, "Chance, en %"), (7, "Second objet"), (8, "Chance, en %"));

        if (b != null)
        {
            var noms = Textes("chara_text");
            foreach (var l in Lignes(noms, "NOUN_INFO").Where(l => l.Valeurs[0] == b.Valeurs[4])) Groupe($"Nom ({Noms.Langue})", noms, l, communs, (5, "Nom affiché"));
            if (apparence!.Cfg.Nom(b) == "CHARA_BASE_YOKAI_INFO")
            {
                var descriptions = Textes("chara_desc_text");
                Groupe($"Description ({Noms.Langue})", descriptions, Trouver(descriptions, b.Valeurs[10], "TEXT_INFO"), communs, (2, "Texte du médallium (\\n : à la ligne)"));
            }
        }
        return sortie;
    }

    void Montrer()
    {
        perimee = false;
        if (id == 0) return;
        Titre.Text = Noms.Trouver(id, "yokai")?.Complet ?? $"0x{id:X8}";
        BoutonUsages.Visibility = Visibility.Visible;
        string? ajoute = Creation.Ajoute(id);
        CadreFichiers.Visibility = BoutonSupprimer.Visibility = ajoute != null ? Visibility.Visible : Visibility.Collapsed;
        if (ajoute != null)
        {
            string comme = Apparence.DuMod(Mod.Dossier)[ajoute];
            Fichiers.Montrer(ajoute, comme, Noms.Trouver(Creation.IdFiche(comme), "yokai")?.Complet ?? comme);
        }
        Groupes.ItemsSource = Faire();
    }

    /// Une table a changé, ici ou ailleurs : mêmes lignes, les champs se relisent sur place (le curseur ne bouge pas) ;
    /// sinon (autre base, autre évolution, table remise à zéro) la fiche est refaite.
    void MettreAJour()
    {
        perimee = false;
        if (creation != null || id == 0 || Groupes.ItemsSource is not List<Groupe> avant) return;
        var apres = Faire();
        if (apres.Select(g => (g.Ligne, g.Note)).SequenceEqual(avant.Select(g => (g.Ligne, g.Note))))
            foreach (var c in avant.SelectMany(g => g.Champs)) c.Rafraichir();
        else Dispatcher.BeginInvoke(() => { Groupes.ItemsSource = apres; });
    }

    void Usages(object sender, RoutedEventArgs e) => MainWindow.Actuelle.MontrerUsages(id);
    void VoirLigne(object sender, RoutedEventArgs e)
    {
        var g = (Groupe)((Button)sender).DataContext;
        MainWindow.Actuelle.Aller(g.Doc.LienDe(g.Ligne));
    }
}
