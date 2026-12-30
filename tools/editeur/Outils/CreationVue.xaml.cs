using System.IO;
using System.Windows;
using System.Windows.Controls;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Formulaire « Créer un Yo-kai », à la place de la fiche.
public partial class CreationVue : UserControl
{
    uint modele;

    /// Fini : l'identifiant du nouveau Yo-kai, 0 si c'est annulé.
    public event Action<uint>? Fini;

    public CreationVue(uint depart)
    {
        InitializeComponent();
        Numero.Text = Creation.NumeroLibre().ToString();
        PartirDe(depart);
        Loaded += (_, _) => Nom.Focus();
    }

    /// Un autre Yo-kai de départ. Ce qui est déjà rempli reste.
    public void PartirDe(uint depart)
    {
        if (Creation.ModelePossible(depart) is not { } nom)
        {
            Erreur.Text = $"{Dit(depart)} ne peut pas servir de départ : il n'est pas dans le médallium, il lui manque des données.";
            return;
        }
        modele = depart;
        Depart.Text = Dit(depart);
        Erreur.Text = "";
        Fichiers.Montrer(null, nom, Dit(depart));
    }

    static string Dit(uint id) => Noms.Trouver(id, "yokai")?.Complet ?? $"0x{id:X8}";

    void ChangerNumero(object sender, TextChangedEventArgs e)
    {
        if (!int.TryParse(Numero.Text.Trim(), out int n) || !Creation.NumeroPossible(n))
        {
            Identifiants.Text = $"De {Creation.Premier} à 899, ou de 907 à {Creation.Dernier}";
            return;
        }
        string nom = Creation.Fichiers(n);
        Identifiants.Text = $"Fichiers {nom} ; identifiants 0x{Creation.IdFiche(nom):x8} (fiche) et 0x{Creation.IdBase(nom):x8} (apparence).\n"
                            + "Choisis un numéro que personne d'autre n'utilise si tu veux publier ton mod.";
    }

    void Annuler(object sender, RoutedEventArgs e) => Fini?.Invoke(0);

    void Creer(object sender, RoutedEventArgs e)
    {
        if (modele == 0) return;
        if (Mod.Dossier == null && !MainWindow.Actuelle.ChoisirMod()) { Erreur.Text = "Choisis ou crée d'abord un mod : c'est là que le Yo-kai sera rangé."; return; }
        var d = new Demande(modele, int.TryParse(Numero.Text.Trim(), out int n) ? n : 0, Nom.Text, Description.Text, Accueil.Text, Fichiers.Fichiers, Fichiers.Mouvements);
        try
        {
            if (Creation.Verifier(d) is { } non) { Erreur.Text = non; return; }
            uint id = 0;
            Seance.EnBloc(() => id = Creation.Creer(d));
            bool ok = MainWindow.Actuelle.Enregistrer();
            if (ok) MainWindow.Actuelle.Dire($"{d.Nom.Trim()} est ajouté à {Mod.Nom}. Pour l'avoir en jeu : menu de débogage (F6), onglet Yo-kai ; ou place-le dans une rencontre ou un combat.");
            Fini?.Invoke(id);
        }
        catch (Exception x) when (x is IOException or UnauthorizedAccessException or FormatException or InvalidOperationException or NotSupportedException)
        {
            Erreur.Text = "Pas créé : " + x.Message;
        }
    }
}
