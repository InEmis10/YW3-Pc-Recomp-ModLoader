using System.Globalization;
using System.Text;

namespace YokaiWatch3Editor.Core;

public enum XqSorte { Texte, TexteCrc, Crc, CrcDecimal, Entier, Decimal, Variable, Reglage, Nom, Signe, Fin }

/// Un mot du script, avec sa place dans le texte.
public readonly record struct XqMot(XqSorte Sorte, string Texte, int Ligne, int Debut);

/// Texte -> script.
public sealed class XqCompilateur
{
    readonly List<XqMot> mots;
    int p;
    List<(uint crc, string texte, int ligne)> sauts = [];

    readonly List<XqErreur>? erreurs; // null : la première erreur arrête tout
    readonly List<(XqMot mot, XqInstruction i)> appels = [];

    XqCompilateur(string texte, List<XqErreur>? erreurs = null) => (mots, this.erreurs) = (Decouper(texte), erreurs);

    /// Une erreur arrête tout, avec sa ligne (XqErreur).
    public static Xq Compiler(string texte) => new XqCompilateur(texte).Script();

    /// Continue après une erreur, pour les donner toutes. null s'il y en a. `appels` : les commandes et fonctions appelées par leur nom.
    public static Xq? Essayer(string texte, List<XqErreur> erreurs, out List<(XqMot mot, XqInstruction i)> appels)
    {
        appels = [];
        try
        {
            var c = new XqCompilateur(texte, erreurs);
            Xq x = c.Script();
            appels = c.appels;
            return erreurs.Count == 0 ? x : null;
        }
        catch (XqErreur e)
        {
            erreurs.Add(e);
            return null;
        }
    }

    void Signaler(XqErreur e)
    {
        if (erreurs == null) throw e;
        erreurs.Add(e);
    }

    /// Après une erreur dans l'instruction commencée au mot `debut` : passe à la ligne suivante, ou après le « ; ».
    void Reprendre(int debut)
    {
        bool NouvelleLigne(int k) => k > 0 && mots[k].Ligne != mots[k - 1].Ligne;
        if (p == debut) p++;
        while (mots[p].Sorte != XqSorte.Fin && !NouvelleLigne(p) && mots[p - 1].Texte != ";" && mots[p].Texte != "}") p++;
    }

    // --- découpage en mots -----------------------------------------------------------------------------
    static readonly string[] signes =
        ["<<", ">>", "==", "!=", "<=", ">=", "++", "--", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", .. "-+*/%&|~<>=(){}[],;:".Select(c => c.ToString())];

    static bool Lettre(char c) => char.IsAsciiLetterOrDigit(c) || c == '_';

    public static List<XqMot> Decouper(string t)
    {
        var mots = new List<XqMot>();
        int i = 0, ligne = 1;
        char C(int k) => k < t.Length ? t[k] : '\0';
        int Tant(int k, Func<char, bool> garder)
        {
            while (k < t.Length && garder(t[k])) k++;
            return k;
        }
        void Ajouter(XqSorte sorte, int fin, int coupe = 0)
        {
            mots.Add(new(sorte, t[i..(fin - coupe)], ligne, i));
            i = fin;
        }

        while (i < t.Length)
        {
            char c = t[i];
            if (c == '\n') { ligne++; i++; continue; }
            if (c is ' ' or '\t' or '\r' or '\uFEFF') { i++; continue; }
            if (c == '/' && C(i + 1) == '/') { i = Tant(i, x => x != '\n'); continue; }

            if (c == '"')
            {
                int k = i + 1;
                while (C(k) is not ('"' or '\n' or '\0')) k += C(k) == '\\' && C(k + 1) != '\n' ? 2 : 1;
                if (C(k) != '"') throw new XqErreur("il manque un guillemet à la fin du texte", ligne);
                k++;
                if (C(k) == 'h' && !Lettre(C(k + 1))) Ajouter(XqSorte.TexteCrc, k + 1, 1);
                else Ajouter(XqSorte.Texte, k);
                continue;
            }
            if (char.IsAsciiDigit(c) || c == '.' && char.IsAsciiDigit(C(i + 1)))
            {
                if (c == '0' && C(i + 1) is 'x' or 'X')
                {
                    int h = Tant(i + 2, char.IsAsciiHexDigit), n = h - i - 2;
                    if (n is >= 1 and <= 8)
                    {
                        if (C(h) == 'h' && !Lettre(C(h + 1))) { Ajouter(XqSorte.Crc, h + 1, 1); continue; }
                        if (C(h) == 'h' && C(h + 1) == 'f' && !Lettre(C(h + 2))) { Ajouter(XqSorte.CrcDecimal, h + 2, 2); continue; }
                        if (!Lettre(C(h))) { Ajouter(XqSorte.Entier, h); continue; }
                    }
                    throw new XqErreur($"nombre mal écrit : {t[i..Tant(i, Lettre)]} (0x puis 1 à 8 chiffres, et h pour un identifiant)", ligne);
                }
                int k = Tant(i, char.IsAsciiDigit), entier = k;
                if (C(k) == '.') k = Tant(k + 1, char.IsAsciiDigit);
                if (C(k) is 'e' or 'E')
                {
                    int e = C(k + 1) is '+' or '-' ? k + 2 : k + 1, fin = Tant(e, char.IsAsciiDigit);
                    if (fin > e) k = fin;
                }
                if (C(k) == 'f' && !Lettre(C(k + 1))) { Ajouter(XqSorte.Decimal, k + 1, 1); continue; }
                if (k == entier && !Lettre(C(k))) { Ajouter(XqSorte.Entier, k); continue; }
                throw new XqErreur($"nombre mal écrit : {t[i..Tant(k, Lettre)]} (un nombre à virgule finit par f : 2.5f)", ligne);
            }
            if (c is '$' or '#')
            {
                int k = Tant(i + 1, char.IsAsciiLetterLower), fin = c == '$' ? Tant(k, char.IsAsciiDigit) : k;
                if (k > i + 1 && (c == '#' || fin > k)) { Ajouter(c == '$' ? XqSorte.Variable : XqSorte.Reglage, fin); continue; }
            }
            if (char.IsAsciiLetter(c) || c == '_')
            {
                int k = Tant(i, Lettre);
                while (C(k) == '.' && Lettre(C(k + 1))) k = Tant(k + 1, Lettre); // yw3.seq.prog_common_001.WaitFrame
                Ajouter(XqSorte.Nom, k);
                continue;
            }
            string? signe = Array.Find(signes, s => string.CompareOrdinal(t, i, s, 0, s.Length) == 0);
            if (signe == null) throw new XqErreur($"écriture inattendue : {t[i..Math.Min(t.Length, i + 20)].Split('\n')[0]}", ligne);
            Ajouter(XqSorte.Signe, i + signe.Length);
        }
        mots.Add(new(XqSorte.Fin, "la fin du script", ligne, t.Length));
        return mots;
    }

    /// Les octets d'un texte entre guillemets.
    static byte[] Octets(XqMot m)
    {
        var sortie = new List<byte>();
        string s = m.Texte[1..^1];
        for (int i = 0; i < s.Length;)
        {
            if (s[i] != '\\')
            {
                int fin = s.IndexOf('\\', i);
                string morceau = fin < 0 ? s[i..] : s[i..fin];
                if (XqTexte.Octets(morceau) is not { } b)
                {
                    string mauvais = morceau.EnumerateRunes().Select(r => r.ToString()).First(r => XqTexte.Octets(r) == null);
                    throw new XqErreur($"le caractère « {mauvais} » n'existe pas dans les textes du jeu (Shift-JIS)", m.Ligne);
                }
                sortie.AddRange(b);
                i += morceau.Length;
                continue;
            }
            char c = s[i + 1];
            if (c == 'x' && i + 3 < s.Length && char.IsAsciiHexDigit(s[i + 2]) && char.IsAsciiHexDigit(s[i + 3]))
            {
                sortie.Add(Convert.ToByte(s.Substring(i + 2, 2), 16));
                i += 4;
                continue;
            }
            int k = "\\\"nrt".IndexOf(c);
            if (k < 0) throw new XqErreur($"« \\{c} » n'existe pas (pour une barre oblique, écrire \\\\)", m.Ligne);
            sortie.Add((byte)"\\\"\n\r\t"[k]);
            i += 2;
        }
        return sortie.Contains((byte)0) ? throw new XqErreur("un texte ne peut pas contenir \\x00", m.Ligne) : [.. sortie];
    }

    // --- lecture des mots ------------------------------------------------------------------------------
    XqMot Ici => mots[p];
    XqErreur Attendu(string quoi) => new($"{quoi}, trouvé {Ici.Texte}", Ici.Ligne);

    bool Voir(string s) => Ici.Sorte is XqSorte.Signe or XqSorte.Nom or XqSorte.Reglage && Ici.Texte == s;

    bool Si(string s)
    {
        bool oui = Voir(s);
        if (oui) p++;
        return oui;
    }

    void Exiger(string s)
    {
        if (Si(s)) return;
        throw s == ";" ? new XqErreur($"« ; » attendu après {mots[p - 1].Texte}", mots[p - 1].Ligne) : Attendu($"« {s} » attendu"); // oublié en fin de ligne
    }

    /// Le type de l'opération écrite ici, ou 0.
    ushort Operation((ushort type, string signe)[] liste)
    {
        ushort type = Ici.Sorte is XqSorte.Signe or XqSorte.Nom ? XqTexte.Type(liste, Ici.Texte) : (ushort)0;
        if (type != 0) p++;
        return type;
    }

    int Nombre()
    {
        if (Ici.Sorte != XqSorte.Entier || !int.TryParse(Ici.Texte, NumberStyles.None, CultureInfo.InvariantCulture, out int n)) throw Attendu("nombre attendu");
        p++;
        return n;
    }

    ushort Variable()
    {
        int k = Ici.Texte.AsSpan().IndexOfAnyInRange('0', '9');
        string sorte = Ici.Texte[1..k];
        if (int.TryParse(Ici.Texte.AsSpan(k), NumberStyles.None, CultureInfo.InvariantCulture, out int n))
        {
            int debut = Array.FindIndex(XqTexte.Variables, v => v.nom == sorte);
            if (debut >= 0 && n < 1000 || sorte == "var" && n <= 0xFFFF)
            {
                p++;
                return (ushort)(debut >= 0 ? XqTexte.Variables[debut].debut + n : n);
            }
        }
        throw new XqErreur($"variable inconnue : {Ici.Texte}", Ici.Ligne);
    }

    XqArg Valeur()
    {
        bool moins = Si("-");
        XqMot m = Ici;
        if (moins && m.Sorte is not (XqSorte.Entier or XqSorte.Decimal)) throw Attendu("nombre attendu après « - »");
        if (m.Sorte == XqSorte.Variable) return new(Xq.Variable, Variable());
        p++;
        switch (m.Sorte)
        {
            case XqSorte.Entier:
                bool hexa = m.Texte.StartsWith("0x", StringComparison.OrdinalIgnoreCase);
                bool lu = long.TryParse(hexa ? m.Texte.AsSpan(2) : m.Texte, hexa ? NumberStyles.AllowHexSpecifier : NumberStyles.None, CultureInfo.InvariantCulture, out long v);
                if (moins) v = -v;
                return lu && v is >= int.MinValue and <= uint.MaxValue ? new(Xq.Entier, (uint)v) : throw new XqErreur($"nombre trop grand : {m.Texte}", m.Ligne);
            case XqSorte.Decimal:
                float f = (float)double.Parse(m.Texte, NumberStyles.Float, CultureInfo.InvariantCulture);
                return float.IsFinite(f) ? new(Xq.Decimal, BitConverter.SingleToUInt32Bits(moins ? -f : f)) : throw new XqErreur($"nombre trop grand : {m.Texte}", m.Ligne);
            case XqSorte.Crc or XqSorte.CrcDecimal:
                return new(m.Sorte == XqSorte.Crc ? Xq.Ident : Xq.Decimal, Convert.ToUInt32(m.Texte[2..], 16));
            case XqSorte.Texte:
                return new(Xq.Texte, 0, Octets(m));
            case XqSorte.TexteCrc:
                // XtractQuery écrit le chemin du script devant le nom d'une fonction ; le jeu ne garde que le nom
                byte[] b = Octets(m);
                return new(Xq.Ident, Xq.Crc(b.AsSpan().StartsWith("yw3.seq."u8) ? b.AsSpan(b.AsSpan().LastIndexOf((byte)'.') + 1) : b));
        }
        p--;
        throw Attendu("valeur attendue");
    }

    List<XqArg> Index()
    {
        var v = new List<XqArg>();
        while (Si("["))
        {
            v.Add(Valeur());
            Exiger("]");
        }
        return v;
    }

    List<XqArg> Arguments()
    {
        var v = new List<XqArg>();
        Exiger("(");
        if (Si(")")) return v;
        do v.Add(Valeur());
        while (Si(","));
        Exiger(")");
        return v;
    }

    XqArg Saut()
    {
        if (Ici.Sorte is not (XqSorte.Texte or XqSorte.TexteCrc)) throw Attendu("étiquette attendue");
        XqMot m = mots[p++];
        uint crc = Xq.Crc(Octets(m));
        sauts.Add((crc, m.Texte, m.Ligne));
        return new(Xq.Ident, crc);
    }

    // --- instructions ----------------------------------------------------------------------------------
    static XqInstruction Faire(ushort dest, ushort type, params IEnumerable<XqArg> args) => new(dest, type, args.ToArray());
    static XqInstruction Fixe(ushort type, params IEnumerable<XqArg> args) => Faire(XqTexte.DestFixe(type), type, args);

    XqInstruction Instruction()
    {
        if (Ici.Sorte != XqSorte.Variable)
        {
            if (Si("yield")) return Fixe(XqTexte.Yield);
            if (Si("return")) return Fixe(XqTexte.Return, Valeur());
            if (Si("goto")) return Fixe(XqTexte.Goto, Saut());
            if (!Si("if")) throw Attendu("instruction attendue");
            ushort si = Si("not") ? XqTexte.IfNot : XqTexte.If;
            XqArg test = Valeur();
            Exiger("goto");
            return Fixe(si, Saut(), test);
        }
        ushort dest = Variable();
        List<XqArg> index = Index();
        if (Operation(XqTexte.Pas) is > 0 and var pas) return Faire(dest, pas, index);
        ushort op = Operation(XqTexte.Affectations);
        if (op == 0) throw Attendu("« = » attendu");
        return op != XqTexte.Affecter || index.Count > 0 ? Faire(dest, op, index.Prepend(Valeur())) : Calcul(dest);
    }

    /// Ce qui suit « $x = ».
    XqInstruction Calcul(ushort dest)
    {
        if (Si("not")) return Faire(dest, XqTexte.Negation, Valeur());
        if (Si("~")) return Faire(dest, XqTexte.Inverse, Valeur());
        if (Voir("-") && mots[p + 1].Sorte == XqSorte.Variable)
        {
            p++;
            return Faire(dest, XqTexte.Oppose, Valeur());
        }
        if (Si("("))
        {
            ushort conversion = Operation(XqTexte.Conversions);
            if (conversion == 0) throw Attendu("conversion attendue, (int) ou (float)");
            Exiger(")");
            return Faire(dest, conversion, Valeur());
        }
        if (Si("new"))
        {
            List<XqArg> tailles = Index();
            return tailles.Count > 0 ? Faire(dest, XqTexte.Nouveau, tailles) : throw Attendu("taille attendue, comme new[10]");
        }
        if (Ici.Sorte == XqSorte.Nom)
        {
            XqMot m = mots[p++];
            List<XqArg> args = Arguments();
            int n = XqTexte.NumeroInconnu(m.Texte);
            if (n > 0xFFFF) throw new XqErreur($"numéro trop grand : {m.Texte}", m.Ligne);
            // une fonction : le préfixe de XtractQuery (yw3.seq.prog_common_001.) ne compte pas
            XqInstruction i = n >= 0 ? Faire(dest, (ushort)n, args) : XqTexte.NumeroCommande.TryGetValue(m.Texte, out ushort commande) ? Faire(dest, commande, args)
                : Faire(dest, XqTexte.Appel, args.Prepend(new(Xq.Ident, Xq.Crc(Encoding.ASCII.GetBytes(m.Texte[(m.Texte.LastIndexOf('.') + 1)..])))));
            appels.Add((m, i));
            return i;
        }
        XqArg a = Valeur();
        if (a.Type == Xq.Variable && Index() is { Count: > 0 } index) return Faire(dest, XqTexte.Case, index.Prepend(a));
        return Operation(XqTexte.Binaires) is > 0 and var op ? Faire(dest, op, a, Valeur()) : Faire(dest, XqTexte.Affecter, a);
    }

    XqFonction Fonction()
    {
        if (Ici.Sorte is not (XqSorte.Nom or XqSorte.Texte)) throw Attendu("nom de fonction attendu");
        XqMot m = mots[p++];
        List<XqArg> parametres = Arguments();
        if (parametres.Where((a, i) => a.Type != Xq.Variable || a.V != Xq.Param + i).Any())
            throw new XqErreur("les paramètres s'écrivent $param0, $param1, dans l'ordre", m.Ligne);
        var f = new XqFonction { Nom = m.Sorte == XqSorte.Texte ? Octets(m) : Encoding.ASCII.GetBytes(m.Texte), Params = parametres.Count };
        int? locales = null, objets = null;
        sauts = [];
        var connues = new HashSet<uint>();
        Exiger("{");
        while (!Si("}"))
        {
            int debut = p;
            try
            {
                if (Si("#locales")) locales = Nombre();
                else if (Si("#objets")) objets = Nombre();
                else if (Ici.Sorte == XqSorte.Texte)
                {
                    XqMot e = mots[p++];
                    byte[] nom = Octets(e);
                    Exiger(":");
                    if (connues.Add(Xq.Crc(nom))) f.Etiquettes.Add((nom, f.Corps.Count));
                    else Signaler(new($"étiquette en double : {e.Texte}", e.Ligne));
                }
                else
                {
                    f.Corps.Add(Instruction());
                    Exiger(";");
                }
            }
            catch (XqErreur e) when (erreurs != null && Ici.Sorte != XqSorte.Fin)
            {
                erreurs.Add(e);
                Reprendre(debut);
            }
        }
        foreach (var (crc, texte, ligne) in sauts)
            if (!connues.Contains(crc)) Signaler(new($"étiquette absente de la fonction : {texte}", ligne));
        // une valeur écrite passe devant le calcul, mais jamais sous les variables utilisées
        f.Locales = locales is { } l ? Math.Max(l, Xq.DerniereLocale(f.Corps)) : Xq.CompterLocales(f.Corps);
        f.Objets = Math.Max(objets ?? 0, Xq.Compter(f.Corps, Xq.Objet));
        return f;
    }

    Xq Script()
    {
        var x = new Xq();
        var lignes = new Dictionary<uint, int>();
        while (Ici.Sorte != XqSorte.Fin)
        {
            if (Si("#globales")) { x.Globales = Nombre(); continue; }
            int ligne = Ici.Ligne;
            XqFonction f = Fonction();
            if (lignes.TryAdd(f.Crc, ligne)) x.Fonctions.Add(f);
            else Signaler(new($"fonction en double : {XqTexte.Sjis(f.Nom)} (déjà ligne {lignes[f.Crc]})", ligne));
        }
        x.Globales = Math.Max(x.Globales, Xq.Compter(x.Fonctions.SelectMany(f => f.Corps), Xq.Globale));
        return x;
    }
}
