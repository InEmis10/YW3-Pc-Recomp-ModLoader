using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Shapes;
using System.Text.Json.Nodes;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Ce qui se passe, étape par étape, quand on parle à un personnage ou qu'on entre dans une zone.
/// Le schéma se range tout seul : chaque étape est sous la sortie qui y mène en premier, les autres retours sont écrits « va à ».
public partial class EnchainementPage : UserControl
{
    const double Large = 200, Haut = 62, Ecart = 24, Descente = 74;

    Placement? choisi;
    JsonObject? etape;      // celle que montre la fiche ; null : le bloc de départ
    bool enSilence, prevu;

    public EnchainementPage()
    {
        InitializeComponent();
        MainWindow.RomPrete += _ => Prevoir();
        MainWindow.ModChange += () => { choisi = null; Choisir(null); };
        Placements.Change += Prevoir;
        IsVisibleChanged += (_, _) => { if (IsVisible) Choisir(etape); };
        Choisir(null);
    }

    /// Montre l'enchaînement d'un placement (depuis la page « Cartes »).
    public void Aller(Placement p)
    {
        choisi = p;
        Choisir(null);
    }

    // --- mise à jour ---------------------------------------------------------------------------------------------
    /// Une saisie fait plusieurs changements de suite : on redessine une fois, quand tout est écrit.
    void Prevoir()
    {
        if (prevu || !IsVisible) return;
        prevu = true;
        Dispatcher.BeginInvoke(() => { prevu = false; Rafraichir(); });
    }

    sealed record PoseFiche(Placement P)
    {
        public string Titre => P.Titre;
        public string Detail => P.Detail;
    }

    void Rafraichir()
    {
        var l = Placements.Liste.Where(p => p.Type is "personnage" or "zone").Select(p => new PoseFiche(p)).ToList();
        if (choisi != null && !l.Exists(f => f.P == choisi)) choisi = null;
        if (choisi == null && etape != null) { Choisir(null); return; }
        enSilence = true;
        Poses.ItemsSource = l;
        Poses.SelectedItem = l.Find(f => f.P == choisi);
        enSilence = false;
        bool ouvert = choisi?.Enchaine == true;
        Montrer(Accueil, !ouvert);
        Montrer(BoutonCreer, choisi is { Enchaine: false });
        TexteAccueil.Text = Placements.Erreur ?? (choisi != null
            ? "Il a seulement un dialogue et une action. En enchaînement, tu choisis ce qui vient après : réponses, combat gagné ou perdu, scène, cadeau, condition...\n\nCe qu'il fait déjà est repris."
            : l.Count == 0 ? "Pose d'abord un personnage ou une zone sur une carte : son enchaînement se règle ensuite ici."
            : "Choisis un personnage ou une zone à gauche.");
        Dessiner();
        Avertir();
    }

    static void Montrer(UIElement e, bool oui) => e.Visibility = oui ? Visibility.Visible : Visibility.Collapsed;

    void ChoisirPose(object sender, SelectionChangedEventArgs e)
    {
        if (enSilence || Poses.SelectedItem is not PoseFiche f) return;
        choisi = f.P;
        Choisir(null);
    }

    void AllerAuxCartes(object sender, RoutedEventArgs e) => MainWindow.Actuelle.MontrerLesCartes();
    void Creer(object sender, RoutedEventArgs e) { choisi?.Enchainer(); Choisir(null); }

    // --- schéma --------------------------------------------------------------------------------------------------
    Dictionary<string, int> numeros = [];

    static SolidColorBrush Pinceau(string c) { var b = new SolidColorBrush((Color)ColorConverter.ConvertFromString(c)); b.Freeze(); return b; }
    static readonly Brush fondBloc = Pinceau("#2B3038"), trait = Pinceau("#66FFFFFF"), clair = Pinceau("#FFC857"), blanc = Pinceau("#FFFFFF"), doux = Pinceau("#9AA3AE"), rouge = Pinceau("#FF8080");

    static T Mettre<T>(Canvas ou, T e, double x, double y, double largeur) where T : FrameworkElement
    {
        e.Width = largeur;
        Canvas.SetLeft(e, x);
        Canvas.SetTop(e, y);
        ou.Children.Add(e);
        return e;
    }

    /// Une étape et tout ce qu'elle mène à dessiner sous elle.
    sealed class Noeud(Etape e)
    {
        public Etape E = e;
        public List<(Sortie s, Noeud? n)> Suites = []; // n null : fin, ou une étape déjà dessinée ailleurs
        public double Largeur;
    }

    void Dessiner()
    {
        Dessin.Children.Clear();
        (Dessin.Width, Dessin.Height) = (0, 0);
        if (choisi is not { Enchaine: true } p) return;
        var toutes = p.Etapes;
        numeros = [];
        for (int i = 0; i < toutes.Count; i++) numeros.TryAdd(toutes[i].Nom, i + 1);
        var vues = new HashSet<string>();

        Noeud? Construire(string nom)
        {
            if (p.Etape(nom) is not { } e || !vues.Add(nom)) return null;
            var n = new Noeud(e);
            foreach (var s in e.Sorties) n.Suites.Add((s, Construire(s.Vers)));
            n.Largeur = Math.Max(Large, n.Suites.Sum(x => x.n?.Largeur ?? (n.Suites.Count > 1 ? 130 : Large)) + Ecart * (n.Suites.Count - 1));
            return n;
        }

        double gauche = 0, bas = 0;
        double racines = Haut + Descente;
        if (toutes.Count > 0 && Construire(toutes[0].Nom) is { } premier)
        {
            Placer(premier, 0, racines);
            gauche = premier.Largeur + 60;
        }
        double milieu = Math.Max(gauche - 60, Large) / 2;
        Bloc(null, milieu - Large / 2, 0, p.Titre, p.Type == "zone" ? p.Touche ? "Le joueur appuie sur A" : "Le joueur entre dans la zone" : "Le joueur lui parle", "#9AA3AE", null);
        Fil(milieu, Haut, milieu, racines);
        Plus(milieu, Haut + Descente / 2, "Ajouter une étape au départ", () => Menu(null, false));

        // ce que rien n'atteint : gardé, mais jamais fait
        bool titre = false;
        foreach (var e in toutes)
            if (!vues.Contains(e.Nom) && Construire(e.Nom) is { } n)
            {
                if (!titre) Mettre(Dessin, new TextBlock { Text = "Jamais atteint", Foreground = clair, FontWeight = FontWeights.SemiBold }, gauche, racines - 26, Large);
                titre = true;
                Placer(n, gauche, racines);
                gauche += n.Largeur + 60;
            }
        Dessin.Width = Math.Max(gauche - 60, Large);
        Dessin.Height = bas + 20;

        void Placer(Noeud n, double x, double y)
        {
            double centre = x + n.Largeur / 2;
            Bloc(n.E.Json, centre - Large / 2, y, $"{numeros[n.E.Nom]}. {n.E.Fiche.Nom}", n.E.Resume, n.E.Fiche.Couleur, n.E.Probleme);
            bas = Math.Max(bas, y + Haut);
            double total = n.Suites.Sum(s => s.n?.Largeur ?? (n.Suites.Count > 1 ? 130 : Large)) + Ecart * (n.Suites.Count - 1);
            double cx = centre - total / 2, dessous = y + Haut + Descente;
            foreach (var (s, suite) in n.Suites)
            {
                double l = suite?.Largeur ?? (n.Suites.Count > 1 ? 130 : Large), c = cx + l / 2;
                Fil(centre, y + Haut, c, suite != null ? dessous : y + Haut + 46);
                if (s.Titre.Length > 0 || n.Suites.Count > 1)
                    Mettre(Dessin, new Border
                    {
                        Background = Pinceau("#1E2126"),
                        Child = new TextBlock { Text = s.Titre.Length > 0 ? s.Titre : "(vide)", TextAlignment = TextAlignment.Center, TextTrimming = TextTrimming.CharacterEllipsis, FontSize = 11, ToolTip = s.Titre },
                    }, c - 60, y + Haut + 20, 120);
                double yPlus = y + Haut + 48;
                bas = Math.Max(bas, yPlus + 40);
                if (suite != null) Placer(suite, cx, dessous);
                else if (p.Etape(s.Vers) is { } vers) Renvoi(vers, c, yPlus + 14);
                Plus(c, yPlus, suite != null ? "Insérer une étape ici" : "Ajouter une suite", () => Menu(s, s.Vers.Length > 0));
                cx += l + Ecart;
            }
        }
    }

    void Fil(double x1, double y1, double x2, double y2)
    {
        double m = y1 + 14;
        Dessin.Children.Insert(0, new Polyline { Points = [new(x1, y1), new(x1, m), new(x2, m), new(x2, y2)], Stroke = trait, StrokeThickness = 1.5 });
    }

    void Bloc(JsonObject? json, double x, double y, string titre, string resume, string couleur, string? probleme)
    {
        var textes = new StackPanel { Margin = new Thickness(10, 7, 8, 7) };
        textes.Children.Add(new TextBlock { Text = titre, FontWeight = FontWeights.SemiBold, TextTrimming = TextTrimming.CharacterEllipsis, Foreground = blanc });
        textes.Children.Add(new TextBlock { Text = probleme ?? resume, TextTrimming = TextTrimming.CharacterEllipsis, FontSize = 12, Margin = new Thickness(0, 3, 0, 0), Foreground = probleme != null ? rouge : doux });
        var b = Mettre(Dessin, new Border
        {
            Height = Haut, CornerRadius = new CornerRadius(5), Background = fondBloc, Cursor = Cursors.Hand,
            BorderThickness = new Thickness(json == etape ? 2 : 1), BorderBrush = json == etape ? clair : trait,
            ToolTip = probleme ?? resume,
            Child = new DockPanel { Children = { new Border { Width = 5, Background = Pinceau(couleur), CornerRadius = new CornerRadius(4, 0, 0, 4) }, textes } },
        }, x, y, Large);
        b.MouseLeftButtonDown += (_, e) =>
        {
            Defile.Focus();
            Choisir(json);
            e.Handled = true;
        };
    }

    void Renvoi(Etape vers, double x, double y)
    {
        var t = Mettre(Dessin, new TextBlock
        {
            Text = $"va à {numeros[vers.Nom]}. {vers.Fiche.Nom}", Foreground = Pinceau(vers.Fiche.Couleur), TextAlignment = TextAlignment.Center,
            TextTrimming = TextTrimming.CharacterEllipsis, FontSize = 12, Cursor = Cursors.Hand,
        }, x - 65, y, 130);
        t.MouseLeftButtonDown += (_, _) => Choisir(vers.Json);
    }

    void Plus(double x, double y, string aide, Func<ContextMenu> menu)
    {
        var b = Mettre(Dessin, new Button { Content = "+", Height = 22, Padding = new Thickness(0), ToolTip = aide, FontWeight = FontWeights.Bold }, x - 11, y - 11, 22);
        b.MinWidth = b.MinHeight = 0;
        b.Click += (_, _) =>
        {
            var m = menu();
            m.PlacementTarget = b;
            m.IsOpen = true;
        };
    }

    /// Ce qu'on peut mettre au bout d'une sortie (null : au départ).
    ContextMenu Menu(Sortie? sortie, bool suivie)
    {
        var m = new ContextMenu();
        if (choisi is not { } p) return m;
        void Ligne(ItemsControl ou, string texte, string? aide, Action faire)
        {
            var i = new MenuItem { Header = new TextBlock { Text = texte }, ToolTip = aide };
            i.Click += (_, _) => faire();
            ou.Items.Add(i);
        }
        foreach (var s in Etape.Sortes) Ligne(m, s.Nom, s.Aide, () => Choisir(p.Ajouter(s.Cle, sortie).Json));
        if (sortie == null) return m;
        m.Items.Add(new Separator());
        var vers = new MenuItem { Header = "Aller à une étape existante" };
        foreach (var e in p.Etapes)
            Ligne(vers, $"{numeros.GetValueOrDefault(e.Nom)}. {e.Fiche.Nom} : {Court(e.Resume)}", null, () => { sortie.Vers = e.Nom; Remplir(); });
        m.Items.Add(vers);
        if (suivie) Ligne(m, "Couper ici", "Rien ne se passe après ; les étapes qui suivaient restent, à part", () => { sortie.Vers = ""; Remplir(); });
        return m;
    }
    static string Court(string s) => s.Length > 40 ? s[..40] + "..." : s;

    void Zoomer(object sender, MouseWheelEventArgs e)
    {
        if (Keyboard.Modifiers != ModifierKeys.Control) return;
        Echelle.ScaleX = Echelle.ScaleY = Math.Clamp(Echelle.ScaleX * (e.Delta > 0 ? 1.1 : 1 / 1.1), 0.3, 1.5);
        e.Handled = true;
    }

    void Clavier(object sender, KeyEventArgs e)
    {
        if (e.Key != Key.Delete || !Defile.IsKeyboardFocused || Courante is not { } c) return;
        Retirer(c);
        e.Handled = true;
    }

    // --- fiche de droite -------------------------------------------------------------------------------------------
    Etape? Courante => etape == null ? null : choisi?.Etapes.Find(e => e.Json == etape);

    void Retirer(Etape e)
    {
        choisi!.Retirer(e);
        Choisir(null);
    }

    void Choisir(JsonObject? json)
    {
        etape = json;
        if (Courante == null) etape = null;
        Remplir();
        Rafraichir();
    }

    void Avertir()
    {
        var l = new List<string>();
        if (choisi is { Enchaine: true } p)
        {
            if (Courante is { } e)
            {
                if (e.Probleme is { } s) l.Add(s);
                else if (p.ProblemeEtapes is { } autre && autre.ou?.Json == e.Json) l.Add(autre.texte);
                if (e.Choix.Exists(c => c.Length > 31)) l.Add("Une réponse dépasse 31 caractères, la plus longue du jeu.");
            }
            else
            {
                if (p.Probleme is { } s) l.Add(s);
                if (p.Disparait && !p.Etapes.Exists(x => x.Genre == "fin")) l.Add("Pour qu'il disparaisse, il faut une étape « Terminé pour de bon ».");
            }
        }
        Alerte.Text = string.Join("\n", l);
        Montrer(Alerte, l.Count > 0);
    }

    // La fiche se construit selon le genre : quelques champs seulement à chaque fois.
    void Etiquette(string t) => Fiche.Children.Add(new TextBlock { Text = t, Style = (Style)FindResource("Etiquette") });

    void Champ(string titre, string valeur, Action<string> ecrire)
    {
        Etiquette(titre);
        var t = new TextBox { Text = valeur };
        t.TextChanged += (_, _) => ecrire(t.Text);
        Fiche.Children.Add(t);
    }

    void Bulles(string titre, List<string> valeur, Action<List<string>> ecrire)
    {
        Etiquette(titre);
        var v = new BullesVue { Bulles = valeur };
        v.Change += () => ecrire(v.Bulles);
        Fiche.Children.Add(v);
    }

    void Entier(string titre, int valeur, int min, int max, Action<int> ecrire) =>
        Champ(titre, valeur.ToString(), s => { if (int.TryParse(s.Trim(), out int v)) ecrire(Math.Clamp(v, min, max)); });

    Button Bouton(string texte, Action faire, string? aide = null)
    {
        var b = new Button { Content = new TextBlock { Text = texte, TextTrimming = TextTrimming.CharacterEllipsis }, HorizontalAlignment = HorizontalAlignment.Stretch, Margin = new Thickness(0, 6, 0, 0), ToolTip = aide };
        b.Click += (_, _) => faire();
        Fiche.Children.Add(b);
        return b;
    }

    void Liste(IEnumerable<(string cle, string nom)> choix, string valeur, Action<string> ecrire)
    {
        var c = new ComboBox { DisplayMemberPath = "Value", SelectedValuePath = "Key", HorizontalAlignment = HorizontalAlignment.Stretch, Margin = new Thickness(0, 6, 0, 0) };
        c.ItemsSource = choix.Select(x => KeyValuePair.Create(x.cle, x.nom)).ToList();
        c.SelectedValue = valeur;
        c.SelectionChanged += (_, _) => { if (c.SelectedValue is string s) ecrire(s); };
        Fiche.Children.Add(c);
    }

    void Case(string texte, bool valeur, Action<bool> ecrire, string? aide = null)
    {
        var c = new CheckBox { Content = texte, IsChecked = valeur, Margin = new Thickness(0, 10, 0, 0), ToolTip = aide };
        c.Click += (_, _) => ecrire(c.IsChecked == true);
        Fiche.Children.Add(c);
    }

    uint Demander(string sorte, Func<Nom, bool>? garder = null)
    {
        var d = new ChoixNom(Window.GetWindow(this), sorte, garder ?? (n => n.Sorte == sorte));
        return d.ShowDialog() == true && d.Choisi != null ? d.Choisi.Id : 0;
    }

    void Remplir()
    {
        Fiche.Children.Clear();
        Titre.Text = choisi?.Titre ?? "";
        Note.Text = "";
        if (choisi is not { Enchaine: true } p) return;
        if (Courante is { } e) RemplirEtape(p, e);
        else RemplirDepart(p);
    }

    void RemplirDepart(Placement p)
    {
        Note.Text = p.Type == "zone" ? "Le départ : quand le joueur entre dans la zone, ou y appuie sur A."
            : "Le départ : quand on lui parle. La première étape est un dialogue, ou une condition qui y mène.";
        if (p.Type == "zone")
        {
            Etiquette("Qui parle dans les dialogues");
            Bouton(Noms.Trouver(p.Qui, "base")?.Complet ?? "Choisir...", () => { if (Demander("base") is > 0 and var id) { p.Qui = id; Remplir(); } }, "Il n'a pas besoin d'être sur la carte");
            Champ("Son nom affiché (vide : le sien)", p.Nom, s => p.Nom = s.Trim());
        }
        else
        {
            Bulles("Ce qu'il dit une fois l'enchaînement terminé (vide : le premier dialogue)", p.Apres, l => p.Apres = l);
            Case("Il disparaît une fois terminé", p.Disparait, v => p.Disparait = v, "Au prochain chargement de la carte ; après un combat, tout de suite");
        }
        Bouton("Voir sur la carte", () => MainWindow.Actuelle.MontrerSurLaCarte(p)).Margin = new Thickness(0, 16, 0, 0);
        Bouton("Revenir à un placement simple", () =>
        {
            if (MessageBox.Show(MainWindow.Actuelle, "Les étapes seront perdues ; seul le premier dialogue reste.", "Enchaînements", MessageBoxButton.OKCancel, MessageBoxImage.Warning) != MessageBoxResult.OK) return;
            p.Simplifier();
            Choisir(null);
        });
    }

    void RemplirEtape(Placement p, Etape e)
    {
        Titre.Text = $"{numeros.GetValueOrDefault(e.Nom, p.Etapes.FindIndex(x => x.Json == e.Json) + 1)}. {e.Fiche.Nom}";
        Note.Text = e.Fiche.Aide + ".";
        switch (e.Genre)
        {
            case "dialogue":
                Bulles("Ce qui est dit", e.Pages, l => e.Pages = l);
                RemplirReponses(p, e);
                break;
            case "combat":
                Etiquette("Combat");
                // un combat d'une autre carte demanderait d'y aller : ceux du départ, des cartes où l'on téléporte, et les communs
                var cartes = p.Etapes.Where(x => x.Genre == "teleportation").Select(x => CfgBin.Crc(x.Carte)).Append(CfgBin.Crc(p.Carte)).Append(0u).ToHashSet();
                Cible(e, n => n.Sorte == "combat" && cartes.Contains(Noms.CarteDuCombat.GetValueOrDefault(n.Id)));
                break;
            case "scene":
                Etiquette("Scène");
                Bouton(e.Scene.Length == 0 ? "Choisir..." : e.Resume, async () =>
                {
                    MainWindow.Actuelle.Dire("Lecture des scènes...");
                    await Noms.LireScenes();
                    MainWindow.Actuelle.Dire("");
                    if (Demander("scene") is > 0 and var id && Noms.Trouver(id, "scene") is { } n) { e.Scene = n.Texte.Split(' ')[0]; Remplir(); }
                }, "Cherche par numéro (ev10_2200) ou par le début de son texte");
                break;
            case "si":
                Etiquette("Condition");
                Liste(Etape.Tests, e.Test, t =>
                {
                    e.Test = t;
                    e.Json.Remove("id");
                    e.Nombre = t == "argent" ? 1000 : 1;
                    Remplir();
                });
                if (e.Test == "quete") RemplirQuete(e);
                else if (e.Test != "argent") Cible(e);
                if (e.Test is "objet" or "argent") Entier(e.Test == "argent" ? "Somme, au moins" : "Nombre, au moins", e.Nombre, 1, e.Test == "argent" ? 999999 : 99, v => e.Nombre = v);
                break;
            case "objet":
                Etiquette("Objet");
                Cible(e);
                Entier("Nombre (négatif : en reprendre)", e.Nombre, -99, 99, v => e.Nombre = v);
                break;
            case "argent": Entier("Somme (négative : en reprendre)", e.Nombre, -999999, 999999, v => e.Nombre = v); break;
            case "yokai":
                Etiquette("Yo-kai");
                Cible(e);
                Entier("Niveau", e.Nombre, 1, 99, v => e.Nombre = v);
                break;
            case "drapeau":
                Etiquette("Drapeau");
                Cible(e);
                Liste([("1", "L'allumer"), ("0", "L'éteindre")], e.Nombre != 0 ? "1" : "0", s => e.Nombre = s == "1" ? 1 : 0);
                break;
            case "quete" or "proposer" or "terminer":
                Etiquette("Quête");
                RemplirQuete(e);
                break;
            case "teleportation": RemplirArrivee(e); break;
            case "message": Champ("Message", e.Texte, s => e.Texte = s.Trim()); break;
        }
        if (e.Choix.Count == 0)
        {
            Etiquette("Ensuite");
            var sorties = e.Sorties;
            for (int i = 0; i < sorties.Count; i++) Fiche.Children.Add(Suite(p, e, i, sorties[i].Titre));
        }
        bool depart = p.Etapes[0].Json == e.Json;
        if (!depart) Bouton("Commencer par cette étape", () => { p.Commencer(e); Remplir(); }).Margin = new Thickness(0, 16, 0, 0);
        var r = Bouton("Retirer cette étape", () => Retirer(e), "Touche Suppr. Sa première suite prend sa place");
        if (depart) r.Margin = new Thickness(0, 16, 0, 0);
    }

    void Cible(Etape e, Func<Nom, bool>? garder = null) =>
        Bouton(e.Id == 0 ? "Choisir..." : Noms.Trouver(e.Id, e.SorteId)?.Complet ?? $"0x{e.Id:x8}", () =>
        {
            if (Demander(e.SorteId, garder) is > 0 and var id) { e.Id = id; Remplir(); }
        });

    /// Une quête du jeu se choisit ; celle d'un mod s'écrit comme dans son patch.
    void RemplirQuete(Etape e)
    {
        Cible(e);
        Champ("Ou celle d'un mod (son \"id\")", e.IdEcrit.StartsWith("crc:") ? e.IdEcrit : "crc:", s =>
        {
            if (s.Trim() is { Length: > 4 } id && id.StartsWith("crc:")) e.IdEcrit = id;
        });
        if (e.Genre is "proposer" or "terminer") return;
        Entier(e.Genre == "si" ? "Étape, au moins (1 disponible, 2 acceptée, 255 finie)" : "Étape (1 disponible, 2 acceptée, 255 finie)", e.Nombre, e.Genre == "si" ? 1 : 0, 255, v => e.Nombre = v);
    }

    /// Les réponses après le dialogue, chacune avec ce qui vient ensuite.
    void RemplirReponses(Placement p, Etape e)
    {
        Etiquette("Réponses au choix");
        var c = e.Choix;
        if (c.Count == 0) Fiche.Children.Add(new TextBlock { Text = "Aucune : le joueur lit, puis la suite se fait toute seule.", TextWrapping = TextWrapping.Wrap, Foreground = doux });
        for (int i = 0; i < c.Count; i++)
        {
            int n = i;
            var t = new TextBox { Text = c[i], ToolTip = "Ce que le joueur peut répondre" };
            t.TextChanged += (_, _) => e.EcrireChoix(n, t.Text.Trim());
            var b = new Button { Content = "Retirer", Margin = new Thickness(6, 0, 0, 0) };
            b.Click += (_, _) => { e.RetirerChoix(n); Remplir(); };
            DockPanel.SetDock(b, Dock.Right);
            var bloc = new StackPanel { Children = { new DockPanel { Children = { b, t } }, Suite(p, e, n, "Ensuite") } };
            Fiche.Children.Add(new Border
            {
                BorderBrush = trait, BorderThickness = new Thickness(1), CornerRadius = new CornerRadius(4), Padding = new Thickness(8), Margin = new Thickness(0, 0, 0, 8), Child = bloc,
            });
        }
        if (c.Count > 0) Fiche.Children.Add(new TextBlock { Text = "La touche B choisit la dernière réponse.", Foreground = doux });
        if (c.Count < 5)
            Bouton("+ Ajouter une réponse", () =>
            {
                e.Choix = c.Count == 0 ? ["Oui", "Non"] : [.. e.Choix, $"Réponse {c.Count + 1}"];
                Remplir();
            });
    }

    /// Où mène une sortie : rien, un nouveau dialogue, ou une étape qui existe déjà. « Ouvrir » va à cette étape.
    DockPanel Suite(Placement p, Etape e, int sortie, string titre)
    {
        var etapes = p.Etapes;
        string vers = p.Etape(e.Sorties[sortie].Vers)?.Nom ?? "";
        var choix = new List<KeyValuePair<string, string>> { new("", "Rien : ça s'arrête là"), new("+", "Nouveau dialogue...") };
        choix.AddRange(etapes.Select((x, i) => KeyValuePair.Create(x.Nom, $"{i + 1}. {x.Fiche.Nom} : {Court(x.Resume)}")));
        var c = new ComboBox { DisplayMemberPath = "Value", SelectedValuePath = "Key", HorizontalAlignment = HorizontalAlignment.Stretch, ItemsSource = choix, SelectedValue = vers };
        c.SelectionChanged += (_, _) =>
        {
            if (c.SelectedValue is not string s || s == vers) return;
            // la fiche se refait : une fois la liste refermée
            Dispatcher.BeginInvoke(() =>
            {
                if (s == "+") { Choisir(p.Ajouter("dialogue", e.Sorties[sortie]).Json); return; }
                e.Sorties[sortie].Vers = s;
                Remplir();
            });
        };
        var ligne = new DockPanel { Margin = new Thickness(0, 6, 0, 0) };
        var t = new TextBlock { Text = titre, MinWidth = 54, Margin = new Thickness(0, 0, 8, 0), VerticalAlignment = VerticalAlignment.Center, Foreground = doux };
        DockPanel.SetDock(t, Dock.Left);
        ligne.Children.Add(t);
        if (vers.Length > 0)
        {
            var b = new Button { Content = "Ouvrir", Margin = new Thickness(6, 0, 0, 0), ToolTip = "Régler cette étape" };
            b.Click += (_, _) => { if (p.Etape(vers) is { } v) Choisir(v.Json); };
            DockPanel.SetDock(b, Dock.Right);
            ligne.Children.Add(b);
        }
        ligne.Children.Add(c);
        return ligne;
    }

    void RemplirArrivee(Etape e)
    {
        Etiquette("Carte d'arrivée");
        Bouton(e.Carte.Length == 0 ? "Choisir..." : e.Resume, () =>
        {
            if (Demander("carte") is not (> 0 and var id) || Carte.Liste().FirstOrDefault(c => CfgBin.Crc(c) == id) is not { } c) return;
            if (c != e.Carte) e.Position = null;
            e.Carte = c;
            Remplir();
        });
        Fiche.Children.Add(new TextBlock
        {
            Text = e.Position is { } o ? $"Arrivée : x {o.x:0.#}  y {o.y:0.#}  z {o.z:0.#}" : "Arrivée : l'endroit habituel de la carte",
            Foreground = doux, TextWrapping = TextWrapping.Wrap, Margin = new Thickness(0, 6, 0, 0),
        });
        Bouton(e.Position != null ? "Revenir à l'endroit habituel" : "Coller la position copiée", () =>
        {
            if (e.Position != null) e.Position = null;
            else if (CartePage.PositionCopiee is { } c) (e.Carte, e.Position) = (c.carte, (c.x, c.y, c.z));
            else MainWindow.Actuelle.Dire("Aucune position copiée : dans « Cartes », choisis un repère, puis « Copier la position »");
            Remplir();
        });
    }
}
