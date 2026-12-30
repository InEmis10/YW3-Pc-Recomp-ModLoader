using System.IO;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;
using YokaiWatch3Editor.Core;
using Microsoft.Win32;

namespace YokaiWatch3Editor.Outils;

/// D'où vient un fichier : du Yo-kai de départ, d'un gabarit de l'éditeur, ou de l'utilisateur.
public enum Source { Depart, Gabarit, Choisi }

/// Un fichier à fournir. `Emplacement` null : les animations et caméras, plusieurs à la fois.
public sealed record FichierVue(Emplacement? Emplacement, string Nom, string Aide, string Etat, Source Source, string? Bouton, string BoutonAide)
{
    public Visibility BoutonVisible => Bouton != null ? Visibility.Visible : Visibility.Collapsed;
    public Brush Couleur => (Brush)Application.Current.Resources[Source == Source.Choisi ? "Ajoute" : "Doux"];
}

/// Le modèle, les images et les animations d'un Yo-kai ajouté. Deux usages : pendant la création, les choix sont
/// gardés ici (Fichiers, Mouvements) ; sur la fiche d'un Yo-kai déjà créé, ils vont tout de suite dans le mod.
/// Les animations désignent les os d'un modèle : celles des gabarits ne vont qu'avec le modèle gabarit.
public partial class FichiersVue : UserControl
{
    string? nom;         // y813000 ; null pendant la création
    string origine = "", comme = "";

    readonly Dictionary<string, string> choisis = [];
    readonly List<string> mouvements = [];
    readonly HashSet<string> duDepart = []; // création : emplacements où l'on préfère le Yo-kai de départ au gabarit

    public FichiersVue() => InitializeComponent();

    /// `yokai` : son nom de fichiers, null s'il reste à créer. `depart` : celui dont il reprend les fichiers.
    public void Montrer(string? yokai, string depart, string nomDepart)
    {
        (nom, origine, comme) = (yokai, Creation.Origine(depart), nomDepart);
        bool gabarits = nom == null && Gabarits.Dossier != null;
        Explication.Text = (gabarits
                               ? "Tout est facultatif : ce que tu ne choisis pas prend un gabarit, le personnage d'exemple de l'éditeur, à remplacer plus tard. "
                                 + $"Tu peux aussi garder les fichiers de {comme}, qui ne sont pas copiés dans le mod. "
                               : $"Tout est facultatif : ce que tu ne fournis pas est repris de {comme}, sans être copié dans le mod. ")
                           + "Les fichiers sont copiés aux mêmes endroits que ceux du jeu (dossiers include et images du mod).";
        Tous.Visibility = gabarits ? Visibility.Visible : Visibility.Collapsed;
        BoutonDepart.Content = $"Tout de {comme}";
        Refaire();
    }

    // --- création : ce qui sera rangé --------------------------------------------------------------------
    string? Gabarit(Emplacement e) => !duDepart.Contains(e.Cle) && Gabarits.De(e.Cle) is { } g && Creation.Refuser(e, origine, g) == null ? g : null;

    bool ModeleGabarit => !choisis.ContainsKey("modele") && Gabarit(Apparence.Emplacements[0]) != null;

    /// Un fichier par emplacement : celui de l'utilisateur, sinon le gabarit. Rien : repris du Yo-kai de départ.
    public Dictionary<string, string> Fichiers => Apparence.Emplacements.Select(e => (e.Cle, f: choisis.GetValueOrDefault(e.Cle) ?? Gabarit(e)))
        .Where(x => x.f != null).ToDictionary(x => x.Cle, x => x.f!);

    /// Celles de l'utilisateur, complétées par les gabarits si le modèle en est un.
    public List<string> Mouvements
    {
        get
        {
            var fournis = mouvements.Select(f => Apparence.DestinationMouvement("y813000", f)).ToHashSet();
            return ModeleGabarit ? [.. Gabarits.Mouvements().Where(f => !fournis.Contains(Apparence.DestinationMouvement("y813000", f))), .. mouvements] : [.. mouvements];
        }
    }

    void ToutEnGabarits(object sender, RoutedEventArgs e) { duDepart.Clear(); Refaire(); }

    void ToutDuDepart(object sender, RoutedEventArgs e) { duDepart.UnionWith(Apparence.Emplacements.Select(x => x.Cle)); Refaire(); }

    // --- affichage ---------------------------------------------------------------------------------------
    void Refaire()
    {
        var l = Apparence.Emplacements.Select(e => nom == null ? VueCreation(e) : VueMod(e)).ToList();
        l.Insert(2, nom == null ? MouvementsCreation() : MouvementsMod());
        Liste.ItemsSource = l;
    }

    FichierVue VueCreation(Emplacement e)
    {
        if (choisis.TryGetValue(e.Cle, out var fichier)) return new(e, e.Nom, e.Aide, fichier + (e.Cle == "texture" && ModeleGabarit ? " (posée sur le modèle gabarit)" : ""), Source.Choisi, "Retirer", "Ne plus prendre ce fichier");
        if (e.Cle == "texture") return new(e, e.Nom, e.Aide, ModeleGabarit ? $"Celle du modèle gabarit. Pour la repeindre : {Path.Combine(Gabarits.Dossier!, "texture.png")}" : "Celle du modèle", Source.Depart, null, "");
        if (Gabarit(e) != null) return new(e, e.Nom, e.Aide, "Gabarit", Source.Gabarit, "Celui du départ", $"Garder celui de {comme}");
        return new(e, e.Nom, e.Aide, $"Repris de {comme}", Source.Depart, Gabarits.De(e.Cle) is { } g && Creation.Refuser(e, origine, g) == null ? "Gabarit" : null, "Prendre le gabarit de l'éditeur");
    }

    FichierVue VueMod(Emplacement e)
    {
        if (Apparence.Presents(e, nom!).FirstOrDefault() is { } fichier)
        {
            bool gabarit = Gabarits.Est(fichier, Gabarits.De(e.Cle));
            return new(e, e.Nom, e.Aide, (gabarit ? "Gabarit : " : "") + Path.GetRelativePath(Mod.Dossier!, fichier), gabarit ? Source.Gabarit : Source.Choisi, "Retirer", "Reprendre celui du Yo-kai de départ");
        }
        return e.Cle == "texture" ? new(e, e.Nom, e.Aide, "Celle du modèle", Source.Depart, null, "")
            : new(e, e.Nom, e.Aide, $"Repris de {comme}", Source.Depart, Gabarits.De(e.Cle) != null ? "Gabarit" : null, "Prendre le gabarit de l'éditeur");
    }

    const string NomMouvements = "Animations et caméras",
                 AideMouvements = "Un ou plusieurs .xc et .xv, au nom comme y152000_p10.xc : c'est la fin (_p10) qui dit laquelle";

    FichierVue MouvementsCreation()
    {
        string miens = string.Join(", ", mouvements.Select(f => Path.GetFileName(f)));
        string reste = ModeleGabarit ? "gabarits" : $"reprises de {comme}";
        string etat = miens.Length > 0 ? $"{miens} ; les autres : {reste}"
            : ModeleGabarit ? "Gabarits, avec le modèle"
            : choisis.ContainsKey("modele") ? $"Reprises de {comme} : elles ne vont à ton modèle que s'il a les mêmes os" : $"Reprises de {comme}";
        return new(null, NomMouvements, AideMouvements, etat, miens.Length > 0 ? Source.Choisi : ModeleGabarit ? Source.Gabarit : Source.Depart, miens.Length > 0 ? "Retirer" : null, "Ne plus prendre ces fichiers");
    }

    FichierVue MouvementsMod()
    {
        var m = MouvementsDuMod();
        bool gabarits = m.Count > 0 && m.All(Gabarits.MouvementsRanges(nom!).Contains);
        return new(null, NomMouvements, AideMouvements, m.Count == 0 ? $"Reprises de {comme}" : (gabarits ? "Gabarits : " : "") + string.Join(", ", m.Select(f => Path.GetFileName(f))),
            m.Count == 0 ? Source.Depart : gabarits ? Source.Gabarit : Source.Choisi, m.Count > 0 ? "Retirer" : null, "Reprendre celles du Yo-kai de départ");
    }

    List<string> MouvementsDuMod()
    {
        string d = Path.Combine(Mod.Dossier ?? "", "include", "data", "character", nom!);
        return Mod.Dossier == null || !Directory.Exists(d) ? [] : Directory.GetFiles(d).Where(f => Creation.RefuserMouvement(f) == null).Order().ToList();
    }

    void Dire(string? erreur)
    {
        Erreur.Text = erreur ?? "";
        Erreur.Visibility = erreur == null ? Visibility.Collapsed : Visibility.Visible;
    }

    // --- boutons -----------------------------------------------------------------------------------------
    void Choisir(object sender, RoutedEventArgs e)
    {
        var v = (FichierVue)((Button)sender).DataContext;
        var d = new OpenFileDialog { Title = v.Nom, Multiselect = v.Emplacement == null, Filter = v.Emplacement?.Filtre ?? "Animations et caméras (*.xc;*.xv)|*.xc;*.xv" };
        if (d.ShowDialog(Window.GetWindow(this)) != true) return;
        string? refus = v.Emplacement is { } lieu ? Creation.Refuser(lieu, origine, d.FileName) : d.FileNames.Select(Creation.RefuserMouvement).FirstOrDefault(r => r != null);
        Dire(refus);
        if (refus != null) return;
        if (nom == null)
        {
            if (v.Emplacement != null) choisis[v.Emplacement.Cle] = d.FileName;
            else foreach (string f in d.FileNames) if (!mouvements.Contains(f)) mouvements.Add(f);
        }
        else Faire(() =>
        {
            if (v.Emplacement == null) Creation.RangerMouvements(nom, [.. d.FileNames]);
            else Ranger(v.Emplacement, d.FileName);
        }, "Fichier rangé dans le mod");
        Refaire();
    }

    void Ranger(Emplacement e, string fichier)
    {
        // un gabarit remplacé s'en va : un PNG à soi se pose sur l'image du Yo-kai de départ, pas sur la sienne
        foreach (string f in Apparence.Presents(e, nom!).Where(f => e.Cle != "texture" && Gabarits.Est(f, Gabarits.De(e.Cle)) && !Path.GetFullPath(f).Equals(Path.GetFullPath(fichier), StringComparison.OrdinalIgnoreCase)).ToList())
            File.Delete(f);
        Apparence.Ranger(e, nom!, fichier);
        if (e.Cle == "medaille") Creation.PetiteMedaille(nom!, fichier);
        if (e.Cle == "modele" && !Gabarits.Est(fichier, Gabarits.De(e.Cle))) RetirerMouvementsGabarits();
    }

    void RetirerMouvementsGabarits()
    {
        foreach (string f in Gabarits.MouvementsRanges(nom!)) File.Delete(f);
    }

    /// Le bouton du milieu : retirer le fichier, prendre le gabarit, ou revenir au Yo-kai de départ.
    void Changer(object sender, RoutedEventArgs e)
    {
        var v = (FichierVue)((Button)sender).DataContext;
        Dire(null);
        if (nom == null)
        {
            if (v.Emplacement == null) mouvements.Clear();
            else if (v.Source == Source.Choisi) choisis.Remove(v.Emplacement.Cle);
            else if (v.Source == Source.Gabarit) duDepart.Add(v.Emplacement.Cle);
            else duDepart.Remove(v.Emplacement.Cle);
        }
        else if (v.Source == Source.Depart)
        {
            string gabarit = Gabarits.De(v.Emplacement!.Cle)!;
            if (Creation.Refuser(v.Emplacement, origine, gabarit) is { } refus) { Dire(refus); return; }
            Faire(() =>
            {
                Ranger(v.Emplacement, gabarit);
                if (v.Emplacement.Cle != "modele") return;
                var deja = MouvementsDuMod().Select(f => Path.GetFileName(f)).ToHashSet();
                Creation.RangerMouvements(nom, Gabarits.Mouvements().Where(g => !deja.Contains(Path.GetFileName(Apparence.DestinationMouvement(nom, g)!))).ToList());
            }, "Gabarit rangé dans le mod");
        }
        else
        {
            var fichiers = v.Emplacement != null ? Apparence.Presents(v.Emplacement, nom) : MouvementsDuMod();
            if (v.Emplacement?.Cle == "modele") fichiers.AddRange(Gabarits.MouvementsRanges(nom)); // elles ne vont qu'avec lui
            if (MessageBox.Show(Window.GetWindow(this)!, "Effacer du mod ?\n" + string.Join("\n", fichiers.Select(f => Path.GetRelativePath(Mod.Dossier!, f))),
                    v.Nom, MessageBoxButton.YesNo, MessageBoxImage.Question) != MessageBoxResult.Yes) return;
            Faire(() =>
            {
                foreach (string f in fichiers) File.Delete(f);
                if (v.Emplacement?.Cle == "medaille") Creation.RetirerPetiteMedaille(nom);
            }, "Fichier retiré du mod");
        }
        Refaire();
    }

    void Faire(Action a, string message)
    {
        try
        {
            Seance.EnBloc(a);
            MainWindow.Actuelle.Dire(message + (Seance.AEnregistrer.Count > 0 ? " ; Ctrl+S pour enregistrer aussi les tables" : ""));
        }
        catch (Exception x) when (x is IOException or UnauthorizedAccessException or NotSupportedException or FormatException) { Dire(x.Message); }
    }
}
