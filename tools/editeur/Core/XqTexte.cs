using System.Globalization;
using System.IO;
using System.Text;

namespace YokaiWatch3Editor.Core;

/// L'écriture des scripts .xq : les noms, et .xq -> texte. Le retour est dans XqCompilateur.
public static class XqTexte
{
    public const ushort Yield = 10, Return = 11, Appel = 20, If = 30, Goto = 31, IfNot = 33, Affecter = 100, Oppose = 112, Negation = 120,
        Inverse = 110, Nouveau = 530, Case = 531;

    public static readonly (ushort type, string signe)[] Binaires =
    [
        (121, "and"), (122, "or"), (130, "=="), (131, "!="), (132, ">="), (133, "<="), (134, ">"), (135, "<"), (150, "+"), (151, "-"),
        (152, "*"), (153, "/"), (154, "%"), (160, "&"), (161, "|"), (170, "<<"), (171, ">>"),
    ];
    public static readonly (ushort type, string signe)[] Affectations =
        [(Affecter, "="), (250, "+="), (251, "-="), (252, "*="), (253, "/="), (254, "%="), (260, "&="), (261, "|="), (262, "^=")];
    public static readonly (ushort type, string signe)[] Pas = [(240, "++"), (241, "--")];
    public static readonly (ushort type, string signe)[] Conversions = [(511, "int"), (513, "float")];
    public static readonly (string nom, int debut)[] Variables = [("unk", 0), ("local", Xq.Local), ("object", Xq.Objet), ("param", Xq.Param), ("global", Xq.Globale)];
    static readonly HashSet<string> motsCles = ["if", "not", "goto", "return", "yield", "new", "and", "or"];

    /// Numéro -> nom, et tous les noms acceptés (une commande peut en avoir deux).
    public static readonly Dictionary<ushort, string> Commandes = [];
    public static readonly Dictionary<string, ushort> NumeroCommande = [];

    public static string? Signe((ushort type, string signe)[] liste, ushort type) => Array.Find(liste, x => x.type == type).signe;
    public static ushort Type((ushort type, string signe)[] liste, string signe) => Array.Find(liste, x => x.signe == signe).type;

    /// La destination de ces instructions ne sert pas : elle vaut toujours la même chose dans le jeu. 0 : instruction ordinaire.
    public static ushort DestFixe(ushort type) => type switch { Yield or If or Goto => 1001, Return => 1000, IfNot => 1002, _ => 0 };

    public static void Charger()
    {
        foreach (string l in File.ReadLines(Champs.Donnees("commandes.txt")))
        {
            string[] p = l.Split('|').Select(x => x.Trim()).ToArray();
            if (l.StartsWith('#') || p.Length < 2) continue;
            ushort n = ushort.Parse(p[0], CultureInfo.InvariantCulture);
            Commandes[n] = p[1];
            NumeroCommande[p[1]] = n;
        }
    }

    // --- textes du jeu : Shift-JIS, comme Windows (cp932) ----------------------------------------------
    static readonly Encoding sjis = Ouvrir();
    static readonly string[] ecrits = new string[0x10000]; // octet ou paire -> son écriture, remplis au fur et à mesure

    static Encoding Ouvrir()
    {
        Encoding.RegisterProvider(CodePagesEncodingProvider.Instance);
        return Encoding.GetEncoding(932, EncoderFallback.ExceptionFallback, DecoderFallback.ExceptionFallback);
    }

    /// null : un caractère n'existe pas en Shift-JIS.
    public static byte[]? Octets(string s)
    {
        try { return sjis.GetBytes(s); }
        catch (EncoderFallbackException) { return null; }
    }

    static bool Visible(char c) => c is ' ' or '\u3000' || char.GetUnicodeCategory(c) is not (UnicodeCategory.Control or UnicodeCategory.Format
        or UnicodeCategory.Surrogate or UnicodeCategory.PrivateUse or UnicodeCategory.OtherNotAssigned or UnicodeCategory.LineSeparator
        or UnicodeCategory.ParagraphSeparator or UnicodeCategory.SpaceSeparator);

    /// Le caractère, ou null s'il ne redonnerait pas exactement les mêmes octets.
    static string? Caractere(byte[] octets)
    {
        try
        {
            string s = sjis.GetString(octets);
            return s.Length == 1 && Visible(s[0]) && sjis.GetBytes(s).AsSpan().SequenceEqual(octets) ? s : null;
        }
        catch (ArgumentException) { return null; } // les deux erreurs de conversion en héritent
    }

    /// Les octets d'un texte, sans guillemets. Ce qui ne se relirait pas à l'identique s'écrit \xNN.
    public static string Sjis(byte[] b)
    {
        var s = new StringBuilder(b.Length);
        for (int i = 0; i < b.Length; i++)
        {
            byte c = b[i];
            if (c is (>= 0x81 and <= 0x9F) or (>= 0xE0 and <= 0xFC) && i + 1 < b.Length) // premier octet d'une paire
            {
                string deux = ecrits[c << 8 | b[i + 1]] ??= Caractere([c, b[i + 1]]) ?? "";
                if (deux.Length > 0) i++;
                s.Append(deux.Length > 0 ? deux : $"\\x{c:X2}");
                continue;
            }
            s.Append(ecrits[c] ??= c switch
            {
                (byte)'\\' => "\\\\", (byte)'"' => "\\\"", (byte)'\n' => "\\n", (byte)'\r' => "\\r", (byte)'\t' => "\\t",
                _ => Caractere([c]) ?? $"\\x{c:X2}",
            });
        }
        return s.ToString();
    }

    static string Citer(byte[] b) => $"\"{Sjis(b)}\"";

    // --- valeurs ---------------------------------------------------------------------------------------
    /// Lettres ASCII, chiffres et « _ », sans chiffre au début.
    public static bool EstNom(string? s) => s is { Length: > 0 } && !char.IsAsciiDigit(s[0]) && s.All(c => char.IsAsciiLetterOrDigit(c) || c == '_');

    /// Le numéro de « unk13014 » ou « sub13014 » (l'écriture de XtractQuery), sinon -1.
    public static int NumeroInconnu(string nom) =>
        (nom.StartsWith("unk", StringComparison.Ordinal) || nom.StartsWith("sub", StringComparison.Ordinal)) && nom.Length > 3 && nom.Skip(3).All(char.IsAsciiDigit)
            ? int.TryParse(nom.AsSpan(3), NumberStyles.None, CultureInfo.InvariantCulture, out int n) ? n : int.MaxValue : -1;

    public static string Variable(int v)
    {
        foreach (var (nom, debut) in Variables)
            if (v >= debut && v < debut + 1000) return $"${nom}{v - debut}";
        return $"$var{v}";
    }

    /// Le moins de chiffres possible, tant que le nombre relu est exactement le même.
    static string Decimal(uint bits)
    {
        if ((bits >> 23 & 255) == 255) return $"0x{bits:X8}hf"; // infini ou « pas un nombre »
        var ic = CultureInfo.InvariantCulture;
        double v = BitConverter.UInt32BitsToSingle(bits);
        string s = "";
        int chiffres = 1;
        for (; chiffres <= 9; chiffres++)
        {
            s = v.ToString("E" + (chiffres - 1), ic); // -1.25E+003
            if (BitConverter.SingleToUInt32Bits((float)double.Parse(s, ic)) == bits) break;
        }
        int e = s.IndexOf('E'), exposant = int.Parse(s.AsSpan(e + 1), NumberStyles.AllowLeadingSign, ic);
        return exposant is > -7 and < 10
            ? v.ToString("F" + Math.Max(0, Math.Min(chiffres, 9) - 1 - exposant), ic) + "f"
            : $"{s[..e]}e{(exposant < 0 ? '-' : '+')}{Math.Abs(exposant):00}f";
    }

    // --- .xq -> texte ----------------------------------------------------------------------------------
    /// `noms` : CRC32 -> nom des fonctions de tous les scripts (XqJeu.Noms).
    public static string Decompiler(Xq x, IReadOnlyDictionary<uint, string> noms)
    {
        var miens = new Dictionary<uint, string>();
        foreach (XqFonction f in x.Fonctions)
            if (Sjis(f.Nom) is var n && EstNom(n)) miens[f.Crc] = n;
        string? NomDe(uint crc) => miens.TryGetValue(crc, out string? n) || noms.TryGetValue(crc, out n) ? n : null;

        string Valeur(XqArg a) => a.Type switch
        {
            Xq.Entier => ((int)a.V).ToString(CultureInfo.InvariantCulture),
            Xq.Ident => NomDe(a.V) is { } n ? $"\"{n}\"h" : $"0x{a.V:X8}h",
            Xq.Decimal => Decimal(a.V),
            Xq.Variable => Variable((int)a.V),
            Xq.Texte => Citer(a.Texte!),
            _ => throw new XqErreur($"type d'argument inconnu ({a.Type})"),
        };

        string Ligne(XqInstruction i, Dictionary<uint, string> etiquettes)
        {
            string[] v = i.Args.Select(Valeur).ToArray();
            string d = Variable(i.Dest);
            string Index(int saute) => string.Concat(v.Skip(saute).Select(y => $"[{y}]"));
            bool fixe = DestFixe(i.Type) == i.Dest, crc = v.Length > 0 && i.Args[0].Type == Xq.Ident;
            string? saut = crc ? etiquettes.GetValueOrDefault(i.Args[0].V) : null;
            switch (i.Type)
            {
                case Yield when fixe && v.Length == 0: return "yield";
                case Return when fixe && v.Length == 1: return $"return {v[0]}";
                case Goto when fixe && v.Length == 1 && saut != null: return $"goto {saut}";
                case If when fixe && v.Length == 2 && saut != null: return $"if {v[1]} goto {saut}";
                case IfNot when fixe && v.Length == 2 && saut != null: return $"if not {v[1]} goto {saut}";
                case Appel when crc && NomDe(i.Args[0].V) is { } n && !motsCles.Contains(n) && !NumeroCommande.ContainsKey(n) && NumeroInconnu(n) < 0:
                    return $"{d} = {n}({string.Join(", ", v.Skip(1))})";
                case Negation when v.Length == 1: return $"{d} = not {v[0]}";
                case Inverse when v.Length == 1 && i.Args[0].Type == Xq.Variable: return $"{d} = ~{v[0]}";
                case Oppose when v.Length == 1 && i.Args[0].Type == Xq.Variable: return $"{d} = -{v[0]}";
                case Nouveau when v.Length > 0: return $"{d} = new{Index(0)}";
                case Case when v.Length > 1 && i.Args[0].Type == Xq.Variable: return $"{d} = {v[0]}{Index(1)}";
            }
            if (v.Length > 0 && Signe(Affectations, i.Type) is { } a) return $"{d}{Index(1)} {a} {v[0]}";
            if (Signe(Pas, i.Type) is { } p) return $"{d}{Index(0)}{p}";
            if (v.Length == 2 && Signe(Binaires, i.Type) is { } b) return $"{d} = {v[0]} {b} {v[1]}";
            if (v.Length == 1 && Signe(Conversions, i.Type) is { } c) return $"{d} = ({c}){v[0]}";
            return $"{d} = {Commandes.GetValueOrDefault(i.Type) ?? $"unk{i.Type}"}({string.Join(", ", v)})";
        }

        var s = new StringBuilder();
        if (x.Globales != Xq.Compter(x.Fonctions.SelectMany(f => f.Corps), Xq.Globale)) s.Append($"#globales {x.Globales}\n\n");
        foreach (XqFonction f in x.Fonctions)
        {
            if (f != x.Fonctions[0]) s.Append('\n');
            s.Append(miens.GetValueOrDefault(f.Crc) ?? Citer(f.Nom)).Append('(')
             .AppendJoin(", ", Enumerable.Range(0, f.Params).Select(i => $"$param{i}")).Append(")\n{\n");
            if (f.Locales != Xq.CompterLocales(f.Corps)) s.Append($"\t#locales {f.Locales}\n");
            if (f.Objets != Xq.Compter(f.Corps, Xq.Objet)) s.Append($"\t#objets {f.Objets}\n");
            var etiquettes = new Dictionary<uint, string>();
            foreach (var (nom, _) in f.Etiquettes) etiquettes[Xq.Crc(nom)] = Citer(nom);
            var places = f.Etiquettes.ToLookup(e => e.Ou, e => Citer(e.Nom));
            for (int i = 0; i <= f.Corps.Count; i++)
            {
                foreach (string e in places[i].Order(StringComparer.Ordinal)) s.Append(e).Append(":\n");
                if (i < f.Corps.Count) s.Append('\t').Append(Ligne(f.Corps[i], etiquettes)).Append(";\n");
            }
            s.Append("}\n");
        }
        return s.ToString();
    }
}
