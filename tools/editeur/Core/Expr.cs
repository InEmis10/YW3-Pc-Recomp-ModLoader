using System.Globalization;
using System.IO;
using System.Text;
using System.Text.RegularExpressions;

namespace YokaiWatch3Editor.Core;

public sealed class ExprErreur(string message) : Exception(message);

/// Une CExpression : la petite formule en Base64 que le jeu calcule pour ses conditions.
/// Format : https://ykw-modding.github.io/yo-docs/modding-resources/file-formats/expr.html
public abstract record Noeud;
public sealed record Nombre(byte Op, uint V) : Noeud;                       // 50 entier, 51 décimal, 52 identifiant
public sealed record Appel(uint Fonction, IReadOnlyList<Noeud> Args) : Noeud;
public sealed record Unaire(byte Op, Noeud A) : Noeud;
public sealed record Binaire(byte Op, Noeud A, Noeud B) : Noeud;
public sealed record Choix(Noeud Si, Noeud Alors, Noeud Sinon) : Noeud;
public sealed record Manquant : Noeud;                                       // opérande absent (expression abîmée)

public sealed record Fonction(string Nom, string Arguments, string Categorie, string Role)
{
    public string Signature => $"{Nom}({Arguments})";
    public string Aide => (Role.Length > 0 ? Role : "rôle pas encore étudié") + (Arguments == "?" ? " ; arguments inconnus, jamais vue dans une table" : "");
}

public static partial class Expr
{
    const byte Param = 40, Entier = 50, Decimal = 51, Ident = 52, Fonct = 53, Si = 150, Sinon = 151;

    /// (code, écriture, priorité) : la plus grande priorité se calcule en premier.
    public static readonly (byte op, string texte, int rang, string aide)[] Binaires =
    [
        (90, "*", 10, "multiplier"), (91, "/", 10, "diviser"), (92, "%", 10, "reste de la division"), (93, "+", 9, "ajouter"), (94, "-", 9, "soustraire"),
        (100, "<<", 8, "décaler les bits à gauche"), (101, ">>", 8, "décaler les bits à droite"),
        (110, "<", 7, "plus petit"), (111, "<=", 7, "plus petit ou égal"), (112, ">", 7, "plus grand"), (113, ">=", 7, "plus grand ou égal"),
        (120, "==", 6, "égal"), (121, "!=", 6, "différent"), (130, "&", 5, "et, bit à bit"), (132, "^", 4, "ou exclusif, bit à bit"), (131, "|", 3, "ou, bit à bit"),
        (143, "&&", 2, "et : les deux sont vrais"), (144, "||", 1, "ou : au moins un est vrai"),
    ];
    static readonly (byte op, string texte)[] unaires = [(70, "++"), (71, "--"), (80, "~"), (81, "(bool)")];

    public static readonly List<Fonction> Fonctions = [];
    static readonly Dictionary<uint, Fonction> parCrc = [];

    public static void Charger()
    {
        foreach (string l in File.ReadLines(Champs.Donnees("fonctions.txt")))
        {
            string[] p = l.Split('|').Select(x => x.Trim()).ToArray();
            if (l.StartsWith('#') || p.Length < 4) continue;
            var f = new Fonction(p[0], p[1], p[2], p[3]);
            Fonctions.Add(f);
            parCrc[CfgBin.Crc(f.Nom)] = f;
        }
    }

    // --- lecture du Base64 -----------------------------------------------------------------------------
    /// Vrai pour un texte de table qui est une CExpression.
    public static bool Est(string? s) => s != null && s.Length >= 12 && s.StartsWith("AAAA", StringComparison.Ordinal) && Essayer(s) != null;

    public static Noeud? Essayer(string s)
    {
        try { return Decoder(s); }
        catch (ExprErreur) { return null; }
    }

    public static Noeud Decoder(string base64)
    {
        byte[] b;
        string s = base64.Trim();
        try { b = Convert.FromBase64String(s.TrimEnd('=') + new string('=', (4 - s.TrimEnd('=').Length % 4) % 4)); }
        catch (FormatException) { throw new ExprErreur("ce n'est pas du Base64"); }
        if (b.Length < 7 || b[0] != 0 || b[1] != 0 || b[2] != 0) throw new ExprErreur("ce n'est pas une CExpression");
        return Section(b, 3, b.Length, out _);
    }

    static Noeud Section(byte[] b, int p, int fin, out int apres)
    {
        int n = Entete(b, ref p, fin, out apres);
        var pile = new Stack<Noeud>();
        Lire(b, p, apres, n, pile);
        if (pile.Count != 1) throw new ExprErreur(pile.Count == 0 ? "expression vide" : "expression incomplète : plusieurs résultats");
        return pile.Pop();
    }

    static int Entete(byte[] b, ref int p, int fin, out int apres)
    {
        if (p + 3 > fin) throw new ExprErreur("données coupées");
        apres = p + 2 + (b[p] << 8 | b[p + 1]);
        int n = b[p + 2];
        p += 3;
        if (apres < p || apres > fin) throw new ExprErreur("données coupées");
        return n;
    }

    static void Lire(byte[] b, int p, int fin, int n, Stack<Noeud> pile)
    {
        uint U32(int at) => at + 4 <= fin ? (uint)(b[at] << 24 | b[at + 1] << 16 | b[at + 2] << 8 | b[at + 3]) : throw new ExprErreur("données coupées");
        Noeud Prendre() => pile.Count > 0 ? pile.Pop() : new Manquant();
        while (p < fin && n > 0)
        {
            byte op = b[p++];
            switch (op)
            {
                case Param:
                    pile.Push(Section(b, p, fin, out p));
                    n--;
                    break;
                case Entier or Decimal or Ident:
                    pile.Push(new Nombre(op, U32(p)));
                    p += 4; n -= 2;
                    break;
                case Fonct:
                    uint f = U32(p);
                    p += 4;
                    int q = p, args = Entete(b, ref q, fin, out p);
                    var l = new List<Noeud>();
                    for (int i = 0; i < args; i++)
                    {
                        if (q >= p || b[q++] != Param) throw new ExprErreur("argument illisible");
                        l.Add(Section(b, q, p, out q));
                    }
                    pile.Push(new Appel(f, l));
                    n -= 2;
                    break;
                case Si:
                    var cond = Prendre();
                    var alors = Section(b, p, fin, out p);
                    if (p >= fin || b[p++] != Sinon) throw new ExprErreur("« ? » sans « : »");
                    pile.Push(new Choix(cond, alors, Section(b, p, fin, out p)));
                    n -= 2;
                    break;
                default:
                    n--;
                    if (unaires.Any(u => u.op == op)) pile.Push(new Unaire(op, Prendre()));
                    else if (Binaires.Any(x => x.op == op)) { var d = Prendre(); pile.Push(new Binaire(op, Prendre(), d)); }
                    else throw new ExprErreur($"opération {op} inconnue");
                    break;
            }
        }
        if (p != fin || n != 0) throw new ExprErreur("taille incohérente");
    }

    public static bool Abimee(Noeud n) => n switch
    {
        Manquant => true,
        Unaire u => Abimee(u.A),
        Binaire b => Abimee(b.A) || Abimee(b.B),
        Choix c => Abimee(c.Si) || Abimee(c.Alors) || Abimee(c.Sinon),
        Appel a => a.Args.Any(Abimee),
        _ => false,
    };

    public static IEnumerable<uint> Identifiants(Noeud n) => n switch
    {
        Nombre { Op: Ident } i => [i.V],
        Unaire u => Identifiants(u.A),
        Binaire b => Identifiants(b.A).Concat(Identifiants(b.B)),
        Choix c => Identifiants(c.Si).Concat(Identifiants(c.Alors)).Concat(Identifiants(c.Sinon)),
        Appel a => a.Args.SelectMany(Identifiants),
        _ => [],
    };

    // --- écriture en clair -----------------------------------------------------------------------------
    /// `lisible` : pour l'affichage (IsHaveItem(Riz)) ; sinon un texte que Lire(string) comprend.
    public static string Ecrire(Noeud n, bool lisible = false, int rang = 0)
    {
        switch (n)
        {
            case Manquant: return "??";
            case Nombre { Op: Entier } e: return ((int)e.V).ToString(CultureInfo.InvariantCulture);
            case Nombre { Op: Decimal } d:
                string s = BitConverter.UInt32BitsToSingle(d.V).ToString("R", CultureInfo.InvariantCulture);
                return s.Contains('.') || s.Contains('E') || !float.IsFinite(BitConverter.UInt32BitsToSingle(d.V)) ? s : s + ".0";
            case Nombre i:
                var nom = Noms.Trouver(i.V);
                if (lisible) return nom?.Complet ?? $"0x{i.V:X8}";
                if (nom == null) return $"0x{i.V:X8}";
                return Noms.EstReference(nom.Reference) && !nom.Texte.Contains('"') ? $"\"{nom.Reference}\"" : $"0x{i.V:X8} /* {nom.Texte.Replace("*/", "")} */";
            case Appel a:
                return (parCrc.TryGetValue(a.Fonction, out var f) ? f.Nom : $"fn_{a.Fonction:X8}") + "(" + string.Join(", ", a.Args.Select(x => Ecrire(x, lisible))) + ")";
            case Unaire u: return unaires.First(x => x.op == u.Op).texte + "(" + Ecrire(u.A, lisible) + ")";
            case Choix c: return $"({Ecrire(c.Si, lisible, 1)} ? {Ecrire(c.Alors, lisible)} : {Ecrire(c.Sinon, lisible)})";
            case Binaire b:
                var o = Binaires.First(x => x.op == b.Op);
                string t = $"{Ecrire(b.A, lisible, o.rang)} {o.texte} {Ecrire(b.B, lisible, o.rang + 1)}";
                return o.rang < rang ? $"({t})" : t;
        }
        return "";
    }

    // --- texte -> expression ---------------------------------------------------------------------------
    [GeneratedRegex("""\G(?:\s|/\*.*?\*/)*(?:(?<m>"[^"]*"|0[xX][0-9A-Fa-f]+|\d+(?:\.\d*)?(?:[eE][-+]?\d+)?|[A-Za-z_]\w*|\(bool\)|&&|\|\||<<|>>|<=|>=|==|!=|\+\+|--|[-+*/%<>&|^~!(),?:])|$)""", RegexOptions.Singleline)]
    private static partial Regex Mot();

    public static Noeud Lire(string texte)
    {
        var mots = new List<string>();
        for (int p = 0; p < texte.Length;)
        {
            var m = Mot().Match(texte, p);
            if (!m.Success) throw new ExprErreur($"« {texte[p..Math.Min(p + 12, texte.Length)].Trim()} » : écriture inconnue");
            if (m.Groups["m"].Success) mots.Add(m.Groups["m"].Value);
            p = m.Index + m.Length;
        }
        if (mots.Count == 0) throw new ExprErreur("écris une expression, par exemple GetWatchRank() >= 3");
        int i = 0;
        var e = Complet();
        if (i < mots.Count) throw new ExprErreur($"« {mots[i]} » en trop : il manque un opérateur ou une parenthèse ouvrante");
        return e;

        string? Voir() => i < mots.Count ? mots[i] : null;
        void Attendre(string m)
        {
            if (Voir() != m) throw new ExprErreur($"« {m} » attendu" + (Voir() is { } v ? $" avant « {v} »" : " à la fin"));
            i++;
        }

        Noeud Complet()
        {
            var a = Suite(1);
            if (Voir() != "?") return a;
            i++;
            var oui = Complet();
            Attendre(":");
            return new Choix(a, oui, Complet());
        }

        Noeud Suite(int rang)
        {
            var g = Un();
            while (Voir() is { } m && Array.Find(Binaires, x => x.texte == m) is { rang: > 0 } o && o.rang >= rang)
            {
                i++;
                g = new Binaire(o.op, g, Suite(o.rang + 1));
            }
            return g;
        }

        Noeud Un()
        {
            string m = Voir() ?? throw new ExprErreur("il manque une valeur à la fin");
            i++;
            if (m == "(") { var e = Complet(); Attendre(")"); return e; }
            if (m == "!") return new Binaire(120, Un(), new Nombre(Entier, 0)); // le jeu n'a pas de « non » : x == 0
            if (m == "-")
                return Un() switch
                {
                    Nombre { Op: Entier } n => new Nombre(Entier, (uint)-(int)n.V),
                    Nombre { Op: Decimal } n => new Nombre(Decimal, n.V ^ 0x80000000),
                    var x => new Binaire(94, new Nombre(Entier, 0), x),
                };
            foreach (var u in unaires) if (u.texte == m) return new Unaire(u.op, Un());
            if (m[0] == '"') return new Nombre(Ident, Texte(m[1..^1]));
            if (m.StartsWith("0x", StringComparison.OrdinalIgnoreCase))
                return uint.TryParse(m[2..], NumberStyles.HexNumber, null, out uint h) ? new Nombre(Ident, h) : throw new ExprErreur($"« {m} » : 8 chiffres au plus");
            if (char.IsDigit(m[0]))
            {
                if (m.IndexOfAny(['.', 'e', 'E']) >= 0) return new Nombre(Decimal, BitConverter.SingleToUInt32Bits(float.Parse(m, CultureInfo.InvariantCulture)));
                // 2147483648 : seulement pour écrire -2147483648
                return uint.TryParse(m, out uint v) && v <= 0x80000000 ? new Nombre(Entier, v) : throw new ExprErreur($"« {m} » : nombre trop grand");
            }
            if (char.IsLetter(m[0]) || m[0] == '_') return Fonction(m);
            throw new ExprErreur($"« {m} » : une valeur est attendue ici");
        }

        Noeud Fonction(string nom)
        {
            if (Voir() != "(") throw new ExprErreur($"« {nom} » : ajoute des parenthèses, {nom}()" );
            i++;
            var args = new List<Noeud>();
            while (Voir() != ")")
            {
                args.Add(Complet());
                if (Voir() == ",") { i++; if (Voir() == ")") throw new ExprErreur("argument vide après « , »"); }
                else if (Voir() != ")") Attendre(")");
            }
            i++;
            if (args.Count > 127) throw new ExprErreur($"{nom} : 127 arguments au plus");
            bool brut = nom.Length == 11 && nom.StartsWith("fn_");
            return new Appel(brut && uint.TryParse(nom[3..], NumberStyles.HexNumber, null, out uint h) ? h : CfgBin.Crc(nom), args);
        }

        static uint Texte(string s)
        {
            if (s.StartsWith("crc:")) return CfgBin.Crc(s[4..]);
            if (!Noms.EstReference(s)) return CfgBin.Crc(s);
            try { return Noms.Reference(s); }
            catch (FormatException e) { throw new ExprErreur(e.Message); }
        }
    }

    /// Ce qui est permis mais sans doute faux : fonction inconnue, mauvais nombre d'arguments.
    public static IEnumerable<string> Doutes(Noeud n)
    {
        IEnumerable<Noeud> dedans = n switch
        {
            Appel a => a.Args, Unaire u => [u.A], Binaire b => [b.A, b.B], Choix c => [c.Si, c.Alors, c.Sinon], _ => [],
        };
        if (n is Appel x)
        {
            if (!parCrc.TryGetValue(x.Fonction, out var f)) yield return "fonction inconnue du jeu : elle vaudra toujours 0 (vérifie l'orthographe et les majuscules)";
            else if (f.Arguments != "?" && (f.Arguments.Length == 0 ? 0 : f.Arguments.Split(',').Length) is var attendu && attendu != x.Args.Count)
                yield return $"{f.Nom} : {attendu} argument(s) dans les tables du jeu, ici {x.Args.Count}";
        }
        foreach (var d in dedans) foreach (string s in Doutes(d)) yield return s;
    }

    // --- expression -> Base64 --------------------------------------------------------------------------
    public static string Encoder(Noeud n)
    {
        byte[] s = Emballer(Corps(n));
        if (s.Length > 32767) throw new ExprErreur("expression trop longue pour le jeu");
        return Convert.ToBase64String([0, 0, 0, .. s]);
    }

    static byte[] U32(uint v) => [(byte)(v >> 24), (byte)(v >> 16), (byte)(v >> 8), (byte)v];

    static byte[] Emballer((byte[] octets, int nombre) c)
    {
        int t = c.octets.Length + 1;
        if (t > 32767) throw new ExprErreur("expression trop longue pour le jeu");
        return [(byte)(t >> 8), (byte)t, (byte)c.nombre, .. c.octets];
    }

    /// Le jeu compte 127 éléments au plus par section : au-delà, la plus grosse moitié va dans une section à elle.
    static (byte[], int) Coquille((byte[], int) c) => ([Param, .. Emballer(c)], 1);

    static (byte[] octets, int nombre) Corps(Noeud n)
    {
        switch (n)
        {
            case Nombre v: return ([v.Op, .. U32(v.V)], 2);
            case Appel a:
                byte[] args = a.Args.SelectMany(x => (byte[])[Param, .. Emballer(Corps(x))]).ToArray();
                return ([Fonct, .. U32(a.Fonction), .. Emballer((args, a.Args.Count))], 2);
            case Unaire u:
                var c = Corps(u.A);
                if (c.nombre > 126) c = Coquille(c);
                return ([.. c.octets, u.Op], c.nombre + 1);
            case Binaire b:
                var g = Corps(b.A);
                var d = Corps(b.B);
                while (g.nombre + d.nombre > 126)
                    if (g.nombre >= d.nombre) g = Coquille(g);
                    else d = Coquille(d);
                return ([.. g.octets, .. d.octets, b.Op], g.nombre + d.nombre + 1);
            case Choix x:
                var s = Corps(x.Si);
                if (s.nombre > 125) s = Coquille(s);
                return ([.. s.octets, Si, .. Emballer(Corps(x.Alors)), Sinon, .. Emballer(Corps(x.Sinon))], s.nombre + 2);
        }
        throw new ExprErreur("expression abîmée (?? = valeur absente) : complète-la avant de l'enregistrer");
    }
}
