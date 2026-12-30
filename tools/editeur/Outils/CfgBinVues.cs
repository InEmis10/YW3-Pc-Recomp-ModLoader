using System.ComponentModel;
using System.Windows;
using YokaiWatch3Editor.Core;

namespace YokaiWatch3Editor.Outils;

/// Une table de la liste de gauche.
public sealed record Fiche(string Chemin, string Titre, string Detail, string Cherche);

/// Une sorte de ligne de la table ouverte.
public sealed record SorteLigne(uint Cle, string Nom, int Nombre, int Profondeur)
{
    public Thickness Marge => new(Profondeur * 12, 0, 0, 0);
}

/// Une ligne dans la grille : this[colonne] = ce que la case montre.
public sealed class VueLigne(Document doc, Ligne ligne, string nom) : INotifyPropertyChanged
{
    public Ligne Ligne => ligne;
    public event PropertyChangedEventHandler? PropertyChanged;

    public string this[int c]
    {
        get
        {
            if (c >= ligne.Valeurs.Length) return "";
            var ch = Champs.De(nom, c);
            string? sens = Reglages.Actuels.MontrerNoms ? Valeur.Sens(doc.Cfg, ligne, c, ch) : null;
            string s = sens ?? Valeur.Saisie(doc.Cfg, ligne, c, ch);
            return s.Length > 160 ? s[..160] + "..." : s;
        }
    }

    public ModifsLigne Modifs => new(ligne);
    public bool Retiree => ligne.Retiree;
    public bool Ajoutee => ligne.Origine == null;
    public void Rafraichir() => PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(null));

    public bool Contient(string mot)
    {
        for (int c = 0; c < ligne.Valeurs.Length; c++)
            if (this[c].Contains(mot, StringComparison.CurrentCultureIgnoreCase)
                || ligne.Type(c) == TypeValeur.Entier && mot.StartsWith("0x", StringComparison.OrdinalIgnoreCase) && $"0x{ligne.Valeurs[c]:X8}".Contains(mot, StringComparison.OrdinalIgnoreCase))
                return true;
        return false;
    }
}

public sealed class ModifsLigne(Ligne l)
{
    public bool this[int c]
    {
        get
        {
            var avant = l.Origine ?? l.Source?.Valeurs;
            return avant != null && c < l.Valeurs.Length && l.Valeurs[c] != avant[c];
        }
    }
}

/// Un champ du panneau de droite. Une valeur changée s'applique à toutes les lignes choisies.
/// `titre` : un nom plus clair que celui de la colonne (fiche Yo-kai).
public sealed class VueChamp(Document doc, Ligne[] lignes, Champ champ, string? titre = null) : INotifyPropertyChanged
{
    public event PropertyChangedEventHandler? PropertyChanged;
    readonly Ligne l = lignes[0];
    public Champ Champ => champ;
    public TypeValeur Type => l.Type(champ.Numero);
    public bool Fige => doc.Cfg.EstNombre(l, champ.Numero) || l.Retiree;
    public string Titre => titre ?? champ.Nom;
    public string Numero => titre == null ? champ.Numero.ToString() : "";
    public uint Valeur32 => l.Valeurs[champ.Numero];

    // aller d'une ligne à l'autre
    bool EstId => Type == TypeValeur.Entier && !Differentes && Liens.EstId(Valeur32) && !champ.Valeurs.ContainsKey((int)Valeur32);
    bool Numerotee => champ.LigneLiee != null && !Differentes && (int)Valeur32 >= 0;
    public bool ALien => doc.Chemin != null && (Numerotee || EstId && (champ.Hexa || Noms.Trouver(Valeur32) is { Sorte: not ("fichier" or "drapeau") }));
    public bool AUsages => EstId && (champ.Hexa || Noms.Trouver(Valeur32) != null);
    public Visibility LienVisible => ALien ? Visibility.Visible : Visibility.Collapsed;
    public Visibility UsagesVisible => AUsages ? Visibility.Visible : Visibility.Collapsed;

    /// La ligne que ce champ désigne. null : aucune ne porte cet identifiant.
    public async Task<Lien?> Cible() => Numerotee ? new Lien(doc.Chemin!, doc.Interieur, champ.LigneLiee!, (int)Valeur32)
        : await Liens.Definition(Valeur32, champ.Sorte, doc.LienDe(l));
    public string Erreur { get; private set; } = "";
    public Visibility ErreurVisible => Erreur.Length > 0 ? Visibility.Visible : Visibility.Collapsed;

    bool Differentes => lignes.Any(x => x.Valeurs[champ.Numero] != l.Valeurs[champ.Numero]);

    public string Infobulle
    {
        get
        {
            string s = $"Colonne {champ.Numero}, {Type switch { TypeValeur.Texte => "texte", TypeValeur.Decimal => "nombre à virgule", _ => "entier" }}";
            if (champ.Colonne != null) s += $"\nDans un patch : \"{champ.Colonne}\"";
            if (champ.Aide.Length > 0) s += "\n" + champ.Aide;
            if (champ.Valeurs.Count > 0) s += "\nValeurs : " + string.Join(", ", champ.Valeurs.Select(v => $"{v.Key} {v.Value}"));
            return s;
        }
    }

    public string Sens
    {
        get
        {
            if (Differentes) return "valeurs différentes dans les lignes choisies";
            if (doc.Cfg.EstNombre(l, champ.Numero)) return "nombre d'éléments, tenu à jour tout seul";
            if (Type == TypeValeur.Texte && doc.Cfg.Texte(l.Valeurs[champ.Numero]) == null) return "aucun texte";
            if (Valeur.Sens(doc.Cfg, l, champ.Numero, champ) is not { } s) return "";
            return champ.Valeurs.ContainsKey((int)l.Valeurs[champ.Numero]) || Type == TypeValeur.Texte
                ? s : $"{s}  ({Noms.Trouver(l.Valeurs[champ.Numero], champ.Sorte)?.Sorte})";
        }
    }
    public Visibility SensVisible => Sens.Length > 0 ? Visibility.Visible : Visibility.Collapsed;

    public bool EstExpr => Type == TypeValeur.Texte && (Expr.Est(doc.Cfg.Texte(l.Valeurs[champ.Numero])) || champ.Nom.Contains("Cond"));
    public string Bouton => EstExpr ? "Expression..." : "...";
    public Visibility BoutonVisible => !Fige && (EstExpr || Type == TypeValeur.Entier
        && (champ.Valeurs.Count > 0 || champ.Hexa || champ.Sorte != null || Noms.Trouver(l.Valeurs[champ.Numero]) != null)) ? Visibility.Visible : Visibility.Collapsed;

    public string Saisie
    {
        get => Valeur.Saisie(doc.Cfg, l, champ.Numero, champ);
        set
        {
            Erreur = "";
            if (value != Saisie)
                try
                {
                    uint v = Valeur.Lire(doc.Cfg, Type, champ, value, l.Valeurs[champ.Numero] == CfgBin.SansTexte);
                    doc.Modifier(lignes, champ.Numero, v);
                }
                catch (FormatException x) { Erreur = x.Message; }
            Rafraichir();
        }
    }

    public void Rafraichir() => PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(null));
}
