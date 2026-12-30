using System.Globalization;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Input;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Une carte dans la liste de gauche.
public sealed record CarteFiche(string Nom, string Titre, string Detail, string Cherche);

/// Poser des personnages, des zones et des coffres sur une carte vue de dessus, et déplacer ceux du jeu.
/// Tout va dans placements.json du mod (Placements) ; le lanceur et le chargeur font le reste.
public partial class CartePage : UserControl
{
    List<CarteFiche> fiches = [];
    Carte? carte;
    string? demandee;          // carte en cours de lecture, ou montrée
    Placement? choisi;
    ElementJeu? choisiJeu;
    bool enSilence, perimee;
    static (string carte, double x, double y, double z)? copiee;
    public static (string carte, double x, double y, double z)? PositionCopiee => copiee;
    static uint dernierQui, dernierObjet;

    public CartePage()
    {
        InitializeComponent();
        Genres.ItemsSource = Placement.Actions.Select(a => KeyValuePair.Create(a.cle, a.nom)).ToList();
        Dialogue.Change += () =>
        {
            if (enSilence || choisi is not { } p) return;
            p.Dialogue = Dialogue.Bulles;
            RemplirChoix();
        };
        Vue.Choisi += r => Choisir(r?.Pose, r?.Jeu);
        Vue.Deplace += Bouger;
        Vue.Pose += Poser;
        Vue.Position += (x, z) => Souris.Text = $"x {x:0}  z {z:0}";
        Vue.Ouvert += r => { if (r.Jeu?.Vers is { } v) Ouvrir(v); };
        MainWindow.RomPrete += noms => { if (noms) FaireListe(); };
        MainWindow.ModChange += () => { Choisir(null, null); Rafraichir(); };
        Placements.Change += () => { if (IsVisible) Rafraichir(); else perimee = true; };
        IsVisibleChanged += (_, _) => { if (IsVisible && perimee) Choisir(choisi, choisiJeu); };
        Choisir(null, null);
        if (Noms.Prets) FaireListe();
        else Compte.Text = "Lecture des noms...";
    }

    // --- cartes ----------------------------------------------------------------------------------------------
    void FaireListe()
    {
        fiches = Carte.Liste().Select(c =>
        {
            string titre = Noms.Trouver(CfgBin.Crc(c), "carte") is { Sorte: "carte" } n && n.Texte != c ? n.Texte[..n.Texte.LastIndexOf('(')].Trim() : c;
            string genre = c.Length > 4 ? c[4] switch { 'g' => "extérieur", 'i' => "intérieur", 'd' => "donjon", _ => "autre" } : "autre";
            return new CarteFiche(c, titre, $"{c} - {genre}", $"{Noms.Normaliser(titre)} {c}");
        }).OrderBy(f => f.Titre == f.Nom).ThenBy(f => f.Nom, StringComparer.Ordinal).ToList();
        Filtrer(this, null!);
        Rafraichir();
        if (demandee == null && fiches.Exists(f => f.Nom == "t101g00")) Ouvrir("t101g00");
    }

    void Filtrer(object sender, TextChangedEventArgs e)
    {
        string brut = Recherche.Text.Trim().ToLowerInvariant(), mot = Noms.Normaliser(brut);
        var vues = fiches.Where(f => f.Cherche.Contains(mot) || brut.Length > 0 && f.Cherche.Contains(brut)).ToList();
        enSilence = true;
        Cartes.ItemsSource = vues;
        Cartes.SelectedItem = vues.Find(f => f.Nom == demandee);
        enSilence = false;
        Compte.Text = $"{vues.Count} cartes";
    }

    void ChoisirCarte(object sender, SelectionChangedEventArgs e)
    {
        if (!enSilence && Cartes.SelectedItem is CarteFiche f) Ouvrir(f.Nom);
    }

    /// Montre une carte, puis `ensuite` (un placement à choisir).
    async void Ouvrir(string nom, Placement? ensuite = null)
    {
        if (nom != demandee)
        {
            demandee = nom;
            carte = null;
            Choisir(null, null);
            Arreter();
            Vue.Montrer(null);
            Attente.Text = "Lecture de la carte...";
            enSilence = true;
            Cartes.SelectedItem = (Cartes.ItemsSource as List<CarteFiche>)?.Find(f => f.Nom == nom);
            if (Cartes.SelectedItem != null) Cartes.ScrollIntoView(Cartes.SelectedItem);
            enSilence = false;
            Carte? lue = null;
            try { lue = await Task.Run(() => Carte.Lire(nom)); }
            catch (Exception x) when (x is FormatException or ArgumentException or IndexOutOfRangeException)
            {
                if (demandee == nom) Attente.Text = $"Carte illisible : {x.Message}";
                return;
            }
            if (demandee != nom) return; // une autre a été choisie entre-temps
            carte = lue;
            Attente.Text = "";
            Vue.Montrer(carte);
            Aide.Text = "Molette : zoom ; glisser : se déplacer" + (carte.Image == null ? " ; cette carte n'a pas d'image, voici son relief" : "");
            AjoutPersonnage.IsEnabled = carte.Personnages;
            AjoutCoffre.IsEnabled = carte.Coffres;
            Rafraichir();
        }
        if (ensuite != null && carte != null)
        {
            Choisir(ensuite, null);
            Vue.Centrer(ensuite.X, ensuite.Z);
        }
    }

    /// Montre un placement sur sa carte.
    public void Aller(Placement p) => Ouvrir(p.Carte, p);

    void OuvrirEnchainement(object sender, RoutedEventArgs e) 
    {
        if (choisi is not { } p) return;
        p.Enchainer();
        MainWindow.Actuelle.MontrerEnchainement(p);
    }

    void Ajuster(object sender, RoutedEventArgs e) => Vue.Ajuster();
    void ChangerCalques(object sender, RoutedEventArgs e) { Vue.Relief = VoirRelief.IsChecked == true; Rafraichir(); }

    // --- repères -----------------------------------------------------------------------------------------------
    static Repere Repere(Placement p) => new(p.Type switch { "zone" => Genre.Zone, "coffre" => Genre.Coffre, _ => Genre.Personnage },
        p.Titre, p.X, p.Y, p.Z, p.Type == "zone" ? null : p.Angle, p.Type == "zone" ? p.Rayon : 0, null, p);
    static Repere Repere(ElementJeu e) => new(e.Genre, e.Titre + (e.Genre == Genre.CoffreJeu ? " : " + e.Detail.Replace("\n", ", ") : ""), e.X, e.Y, e.Z, e.Angle, 0, e, null);

    bool Visible(ElementJeu e) => e.Genre switch
    {
        Genre.CoffreJeu => VoirCoffres.IsChecked == true,
        Genre.Passage => VoirPassages.IsChecked == true,
        _ => VoirPersonnages.IsChecked == true,
    };

    void Rafraichir()
    {
        perimee = false;
        var poses = Placements.Liste;
        if (carte != null)
        {
            var ici = poses.Where(p => p.Carte == carte.Nom).ToList();
            var deplaces = ici.Where(p => p.Type == "deplace").Select(p => p.Cible).ToHashSet();
            // les zones d'abord : elles sont grandes et cacheraient le reste
            var l = ici.Where(p => p.Type == "zone").Select(Repere)
                .Concat(carte.Elements.Where(e => Visible(e) && (e.Cible == null || !deplaces.Contains(e.Cible))).Select(Repere))
                .Concat(ici.Where(p => p.Type != "zone").Select(Repere)).ToList();
            Vue.Reperes(l);
            Vue.Selection = l.Find(r => choisi != null ? r.Pose == choisi : choisiJeu != null && r.Jeu == choisiJeu);
        }
        TitrePoses.Text = $"Posés par {Mod.Nom ?? "ce mod"} ({poses.Count})";
        enSilence = true;
        // Placement est gardé tel quel : la liste ne se redessine que si on la remplace
        Poses.ItemsSource = poses.Select(p => new PoseFiche(p)).ToList();
        Poses.SelectedItem = (Poses.ItemsSource as List<PoseFiche>)!.Find(f => f.P == choisi);
        enSilence = false;
        if (choisi != null) Avertir();
        else if (Placements.Erreur is { } err) Alerte.Text = err;
    }

    sealed record PoseFiche(Placement P)
    {
        public string Titre => P.Titre;
        public string Detail => P.Detail;
    }

    void ChoisirPose(object sender, SelectionChangedEventArgs e)
    {
        if (!enSilence && Poses.SelectedItem is PoseFiche f) Ouvrir(f.P.Carte, f.P);
    }

    // --- ajouter, déplacer ---------------------------------------------------------------------------------------
    ToggleButton[] Boutons => [AjoutPersonnage, AjoutZone, AjoutCoffre];

    void PreparerAjout(object sender, RoutedEventArgs e)
    {
        var b = (ToggleButton)sender;
        if (b.IsChecked != true) { Arreter(); return; }
        foreach (var autre in Boutons) if (autre != b) autre.IsChecked = false;
        if (carte == null || Mod.Dossier == null && !MainWindow.Actuelle.ChoisirMod()) { Arreter(); return; }
        if (Placements.Liste is not null && Placements.Erreur is { } err)
        {
            MessageBox.Show(MainWindow.Actuelle, err + "\n\nCorrige-le ou retire-le avant de poser autre chose.", "Cartes", MessageBoxButton.OK, MessageBoxImage.Warning);
            Arreter();
            return;
        }
        Vue.Ajout = (string)b.Tag;
        Aide.Text = "Clique sur la carte à l'endroit voulu (Échap : annuler)";
    }

    void Arreter()
    {
        foreach (var b in Boutons) b.IsChecked = false;
        Vue.Ajout = null;
        Aide.Text = "Molette : zoom ; glisser : se déplacer";
    }

    void Poser(double x, double z)
    {
        string type = Vue.Ajout!;
        Arreter();
        if (carte == null) return;
        uint quoi = 0;
        if (type != "zone")
        {
            uint dernier = type == "coffre" ? dernierObjet : dernierQui;
            var d = new ChoixNom(Window.GetWindow(this), type == "coffre" ? "item" : "base", Garder(type == "coffre" ? "item" : "base"));
            if (Noms.Trouver(dernier, type == "coffre" ? "item" : "base") is { } n) d.Proposer(n);
            if (d.ShowDialog() != true || d.Choisi == null) return;
            quoi = d.Choisi.Id;
        }
        var p = Placements.Ajouter(type, carte.Nom, x, carte.Hauteur(x, z), z);
        if (type == "personnage") { p.Qui = dernierQui = quoi; p.Angle = 0; if (carte.Dialogues) p.Dialogue = ["Bonjour !"]; }
        else if (type == "coffre") { p.Objet = dernierObjet = quoi; p.Nombre_ = 1; p.Angle = 0; }
        else p.Rayon = 30;
        Choisir(p, null);
    }

    static Func<Nom, bool> Garder(string sorte) => n => n.Sorte == sorte;

    void Bouger(Placement p, double x, double z)
    {
        double avant = p.Y;
        if (p != choisi) Choisir(p, null);
        p.X = x;
        p.Z = z;
        if (carte != null) p.Y = carte.Hauteur(x, z, avant);
        RemplirPosition();
    }

    void DeplacerElement(object sender, RoutedEventArgs e)
    {
        if (carte == null || choisiJeu is not { Cible: not null } j) return;
        if (Mod.Dossier == null && !MainWindow.Actuelle.ChoisirMod()) return;
        Choisir(Placements.Deplacer(j, carte.Nom), null);
    }

    void OuvrirPassage(object sender, RoutedEventArgs e) { if (choisiJeu?.Vers is { } v) Ouvrir(v); }

    void Dupliquer(object sender, RoutedEventArgs e)
    {
        if (choisi != null) Choisir(Placements.Copier(choisi, choisi.X + 25, choisi.Z), null);
    }

    void Retirer(object sender, RoutedEventArgs e)
    {
        if (choisi is not { } p) return;
        Choisir(null, null);
        Placements.Retirer(p);
    }

    void CopierPosition(object sender, RoutedEventArgs e)
    {
        if (carte == null) return;
        if (choisi != null) copiee = (carte.Nom, choisi.X, choisi.Y, choisi.Z);
        else if (choisiJeu != null) copiee = (carte.Nom, choisiJeu.X, choisiJeu.Y, choisiJeu.Z);
        MainWindow.Actuelle.Dire("Position copiée : elle peut servir d'arrivée à une téléportation");
    }

    void Clavier(object sender, KeyEventArgs e)
    {
        if (e.Key == Key.Escape && Vue.Ajout != null) { Arreter(); e.Handled = true; }
        else if (e.Key == Key.Delete && choisi != null && Vue.IsKeyboardFocused) { Retirer(this, e); e.Handled = true; }
    }

    // --- fiche de droite -------------------------------------------------------------------------------------------
    static void Montrer(UIElement e, bool oui) => e.Visibility = oui ? Visibility.Visible : Visibility.Collapsed;
    static string Texte(double v) => v.ToString("0.##", CultureInfo.InvariantCulture);
    static bool Nombre_(TextBox t, out double v) =>
        double.TryParse(t.Text.Trim().Replace(',', '.'), NumberStyles.Float, CultureInfo.InvariantCulture, out v) && double.IsFinite(v) && Math.Abs(v) < 1e6;

    void Choisir(Placement? p, ElementJeu? j)
    {
        (choisi, choisiJeu) = (p, p == null ? j : null);
        Montrer(Formulaire, p != null);
        Montrer(BoutonDupliquer, p != null && p.Type != "deplace");
        Montrer(BoutonRetirer, p != null);
        BoutonRetirer.Content = p?.Type == "deplace" ? "Remettre à sa place" : "Retirer";
        Montrer(BoutonCopier, p != null || j != null);
        Montrer(BoutonDeplacer, choisiJeu?.Cible != null);
        Montrer(BoutonOuvrir, choisiJeu?.Vers != null);
        Alerte.Text = "";
        if (p != null) Remplir(p);
        else if (j != null)
        {
            Titre.Text = j.Titre;
            Note.Text = $"Dans le jeu.\n{j.Detail}\nx {j.X:0.#}  y {j.Y:0.#}  z {j.Z:0.#}";
        }
        else
        {
            Titre.Text = "Rien de choisi";
            Note.Text = "Clique sur un repère pour voir ce que c'est, ou pose quelque chose avec les boutons « + ».\n\nCe que tu poses est en vert, rouge ou orange. Clique plusieurs fois au même endroit pour passer d'un repère à l'autre.";
        }
        Rafraichir();
    }

    void Remplir(Placement p)
    {
        enSilence = true;
        Note.Text = p.Type switch
        {
            "zone" => "Invisible en jeu. Elle agit de nouveau quand le joueur en est sorti.",
            "deplace" => "Un élément du jeu que ton mod met ailleurs.",
            "coffre" => "S'ouvre une fois, comme ceux du jeu.",
            _ => "",
        };
        Montrer(Note, Note.Text.Length > 0);
        Montrer(CadrePersonnage, p.Type == "personnage");
        Montrer(CadreZone, p.Type == "zone");
        Montrer(CadreCoffre, p.Type == "coffre");
        Montrer(CadreAction, p.Type is "personnage" or "zone" && !p.Enchaine);
        Montrer(CadreDialogue, !p.Enchaine);
        Montrer(CadreEnchainement, p.Type is "personnage" or "zone");
        EtatEnchainement.Text = p.Enchaine ? $"{p.Etapes.Count} étape(s). Son dialogue et ses actions sont dans l'enchaînement."
            : "Pour des réponses au choix, une suite si le combat est gagné ou perdu, des conditions...";
        BoutonEnchainement.Content = p.Enchaine ? "Ouvrir l'enchaînement" : "Passer en enchaînement";
        Montrer(Disparait, p.Type == "personnage");
        Nom.Text = p.Nom;
        Dialogue.Bulles = p.Dialogue;
        Dialogue.IsEnabled = carte?.Dialogues != false;
        Rayon.Text = Texte(p.Rayon);
        Touche.IsChecked = p.Touche;
        Nombre.Text = p.Nombre_.ToString();
        UneFois.IsChecked = p.UneFois;
        Disparait.IsChecked = p.Disparait;
        TitreAction.Text = p.Type == "zone" ? "Ce qu'elle fait" : "Après le dialogue";
        Genres.SelectedValue = p.Action;
        RemplirChoix();
        enSilence = false;
        RemplirPosition();
    }

    /// Les boutons et les champs qui dépendent d'un choix.
    void RemplirChoix()
    {
        if (choisi is not { } p) return;
        bool avant = enSilence;
        enSilence = true;
        Titre.Text = p.Titre;
        Qui.Content = Noms.Trouver(p.Qui, "base")?.Complet ?? "Choisir...";
        Objet.Content = Noms.Trouver(p.Objet, "item")?.Complet ?? "Choisir...";
        string a = p.Action;
        Montrer(CibleAction, a is "combat" or "yokai" or "objet" or "teleportation");
        CibleAction.Content = (a == "teleportation" ? p.ActionCarte.Length > 0 ? Noms.Trouver(CfgBin.Crc(p.ActionCarte), "carte")?.Texte ?? p.ActionCarte : null
            : p.ActionId != 0 ? Noms.Trouver(p.ActionId, Sorte(a))?.Complet ?? $"0x{p.ActionId:x8}" : null) ?? "Choisir...";
        Montrer(CadreNombreAction, a is "yokai" or "objet" or "argent");
        TitreNombreAction.Text = a == "yokai" ? "Niveau" : a == "argent" ? "Somme" : "Nombre";
        if (!NombreAction.IsKeyboardFocused) NombreAction.Text = p.ActionNombre.ToString();
        Montrer(CadreArrivee, a == "teleportation");
        Arrivee.Text = p.ActionPosition is { } o ? $"Arrivée : x {o.x:0.#}  y {o.y:0.#}  z {o.z:0.#}" : "Arrivée : l'endroit habituel de la carte";
        BoutonArrivee.Content = p.ActionPosition != null ? "Revenir à l'endroit habituel" : "Coller la position copiée";
        Montrer(CadreTexteAction, a != "rien");
        TitreTexteAction.Text = a == "message" ? "Message" : a == "combat" ? "Message après la victoire (facultatif)" : "Message en plus (facultatif)";
        if (!TexteAction.IsKeyboardFocused) TexteAction.Text = p.ActionTexte;
        Montrer(UneFois, a != "rien");
        Montrer(Disparait, a != "rien" && p.Type == "personnage");
        enSilence = avant;
    }

    static string Sorte(string action) => action switch { "combat" => "combat", "yokai" => "yokai", "objet" => "item", _ => "carte" };

    void RemplirPosition()
    {
        if (choisi is not { } p) return;
        enSilence = true;
        PosX.Text = Texte(p.X);
        PosY.Text = Texte(p.Y);
        PosZ.Text = Texte(p.Z);
        bool tourne = p.Type != "zone";
        Angle.IsEnabled = Tourner.IsEnabled = tourne;
        Angle.Text = p.Angle is { } a ? Texte(a) : "";
        Tourner.Value = Tour(p.Angle ?? 0);
        enSilence = false;
        DireSol();
    }

    static double Tour(double a) => (a % 360 + 540) % 360 - 180;

    void DireSol()
    {
        if (choisi is not { } p || carte == null) return;
        var h = carte.Hauteurs(p.X, p.Z);
        Montrer(BoutonSol, h.Count > 1 || h.Count == 1 && Math.Abs(h[0] - p.Y) > 2);
        BoutonSol.Content = h.Count > 1 ? "Autre étage" : "Poser au sol";
        Sol.Text = h.Count == 0 ? "Aucun sol connu ici : vérifie en jeu qu'il ne flotte pas."
            : h.Exists(v => Math.Abs(v - p.Y) <= 2) ? h.Count > 1 ? $"Au sol ({h.Count} étages ici)" : "Au sol" : $"Pas au sol : il est à {string.Join(" ou ", h.Select(Texte))}";
    }

    void ChangerEtage(object sender, RoutedEventArgs e)
    {
        if (choisi is not { } p || carte?.Hauteurs(p.X, p.Z) is not { Count: > 0 } h) return;
        int i = h.FindIndex(v => Math.Abs(v - p.Y) <= 2);
        p.Y = h[(i + 1) % h.Count];
        RemplirPosition();
    }

    void Avertir()
    {
        if (choisi is not { } p) return;
        var l = new List<string>();
        if (p.Probleme is { } s) l.Add(s);
        if (p.Type == "personnage")
        {
            if (carte?.Dialogues == false) l.Add("Le jeu n'a pas de dialogues sur cette carte : on ne pourra pas lui parler.");
        }
        Alerte.Text = string.Join("\n", l);
    }

    // --- saisie ------------------------------------------------------------------------------------------------
    void Ecrire(object sender, RoutedEventArgs e)
    {
        if (enSilence || choisi is not { } p) return;
        double v;
        if (sender == Nom) p.Nom = Nom.Text.Trim();
        else if (sender == Touche) p.Touche = Touche.IsChecked == true;
        else if (sender == UneFois) p.UneFois = UneFois.IsChecked == true;
        else if (sender == Disparait) p.Disparait = Disparait.IsChecked == true;
        else if (sender == TexteAction) p.ActionTexte = TexteAction.Text.Trim();
        else if (sender == Angle && Angle.Text.Trim().Length == 0 && p.Type == "deplace") p.Angle = null; // garde celui du jeu
        else if (!Nombre_((TextBox)sender, out v)) return; // nombre pas fini d'être tapé
        else if (sender == Rayon) { if (v > 0) p.Rayon = v; }
        else if (sender == Nombre) { if (v >= 1) p.Nombre_ = (int)Math.Min(v, 99); }
        else if (sender == NombreAction) { if (v >= 1) p.ActionNombre = (int)Math.Min(v, p.Action == "argent" ? 999999 : 99); }
        else if (sender == PosX) p.X = v;
        else if (sender == PosY) p.Y = v;
        else if (sender == PosZ) p.Z = v;
        else if (sender == Angle)
        {
            p.Angle = v;
            enSilence = true;
            Tourner.Value = Tour(v);
            enSilence = false;
        }
        RemplirChoix();
        DireSol();
    }

    void TournerAngle(object sender, RoutedPropertyChangedEventArgs<double> e)
    {
        if (enSilence || choisi is not { } p) return;
        p.Angle = Tourner.Value;
        enSilence = true;
        Angle.Text = Texte(Tourner.Value);
        enSilence = false;
    }

    uint Demander(string sorte, Func<Nom, bool>? garder = null)
    {
        var d = new ChoixNom(Window.GetWindow(this), sorte, garder ?? Garder(sorte));
        return d.ShowDialog() == true && d.Choisi != null ? d.Choisi.Id : 0;
    }

    void ChoisirQui(object sender, RoutedEventArgs e)
    {
        if (choisi is { } p && Demander("base") is > 0 and var id) { p.Qui = dernierQui = id; RemplirChoix(); }
    }

    void ChoisirObjet(object sender, RoutedEventArgs e)
    {
        if (choisi is { } p && Demander("item") is > 0 and var id) { p.Objet = dernierObjet = id; RemplirChoix(); }
    }

    void ChangerAction(object sender, SelectionChangedEventArgs e)
    {
        if (enSilence || choisi is not { } p || Genres.SelectedValue is not string g) return;
        p.Action = g;
        if (g is "yokai" or "argent") p.ActionNombre = g == "yokai" ? 10 : 1000;
        if (g is "combat" or "yokai" or "objet" && p.Type == "personnage") p.UneFois = true;
        enSilence = true;
        UneFois.IsChecked = p.UneFois;
        enSilence = false;
        RemplirChoix();
        if (g is "combat" or "yokai" or "objet" or "teleportation") ChoisirCible(this, e);
    }

    void ChoisirCible(object sender, RoutedEventArgs e)
    {
        if (choisi is not { } p) return;
        string sorte = Sorte(p.Action);
        // un combat d'une autre carte demanderait d'y aller : seuls ceux de cette carte et les communs
        uint ici = CfgBin.Crc(p.Carte);
        uint id = Demander(sorte, sorte == "combat" ? n => n.Sorte == "combat" && Noms.CarteDuCombat.GetValueOrDefault(n.Id) is var c && (c == 0 || c == ici) : null);
        if (id == 0) return;
        if (p.Action != "teleportation") p.ActionId = id;
        else if (Carte.Liste().FirstOrDefault(c => CfgBin.Crc(c) == id) is { } c)
        {
            if (c != p.ActionCarte) p.ActionPosition = null;
            p.ActionCarte = c;
        }
        RemplirChoix();
    }

    void CollerArrivee(object sender, RoutedEventArgs e)
    {
        if (choisi is not { } p) return;
        if (p.ActionPosition != null) p.ActionPosition = null;
        else if (copiee is { } c)
        {
            p.ActionCarte = c.carte;
            p.ActionPosition = (c.x, c.y, c.z);
        }
        else MainWindow.Actuelle.Dire("Aucune position copiée : choisis un repère de la carte d'arrivée, puis « Copier la position »");
        RemplirChoix();
    }
}
