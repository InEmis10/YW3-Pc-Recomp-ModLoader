using System.Buffers.Binary;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;

namespace YokaiWatch3Editor.Core;

/// Une erreur dans un script .xq. Ligne : celle du texte, ou 0 si elle touche tout le script.
public sealed class XqErreur(string message, int ligne = 0) : Exception(ligne > 0 ? $"ligne {ligne} : {message}" : message)
{
    public int Ligne => ligne;
    public string Raison => message; // sans la ligne
}

/// Un argument : son type (Xq.Entier...) et ses 32 bits. Un texte garde ses octets d'origine (Shift-JIS).
public readonly record struct XqArg(uint Type, uint V, byte[]? Texte = null);

/// Dest : la variable qui reçoit le résultat. Type : l'opération, ou le numéro de la commande.
public sealed record XqInstruction(ushort Dest, ushort Type, XqArg[] Args);

public sealed class XqFonction
{
    public required byte[] Nom;
    public int Params, Locales, Objets;             // Locales et Objets : la place réservée, pas toujours toute utilisée
    public List<XqInstruction> Corps = [];
    public List<(byte[] Nom, int Ou)> Etiquettes = []; // Ou : l'instruction qui suit, comptée depuis le début de la fonction

    public uint Crc => Xq.Crc(Nom);
}

/// Un script .xq (format XQ32) : cinq tables compressées, lues et réécrites sans rien perdre.
/// Même code que data/scripts/xq_texte.py, vérifié sur les 4 679 scripts du jeu : garder les deux pareils.
public sealed class Xq
{
    public const uint Entier = 1, Ident = 2, Decimal = 3, Variable = 4, Texte = 24;
    public const int Local = 1000, Objet = 2000, Param = 3000, Globale = 4000; // premier numéro de chaque sorte de variable
    const int TailleFonction = 24, TailleSaut = 12, TailleInstruction = 12, TailleArgument = 8;

    public int Globales;
    public List<XqFonction> Fonctions = []; // dans l'ordre du source

    // --- octets ----------------------------------------------------------------------------------------
    static readonly uint[] tableCrc = Enumerable.Range(0, 256).Select(i =>
    {
        uint c = (uint)i;
        for (int k = 0; k < 8; k++) c = (c & 1) != 0 ? 0xEDB88320 ^ (c >> 1) : c >> 1;
        return c;
    }).ToArray();

    public static uint Crc(ReadOnlySpan<byte> octets)
    {
        uint c = 0xFFFFFFFF;
        foreach (byte o in octets) c = tableCrc[(byte)(c ^ o)] ^ (c >> 8);
        return ~c;
    }

    static int U16(byte[] b, int p) => BinaryPrimitives.ReadUInt16LittleEndian(b.AsSpan(p));
    static uint U32(byte[] b, int p) => BinaryPrimitives.ReadUInt32LittleEndian(b.AsSpan(p));

    // --- lecture ---------------------------------------------------------------------------------------
    /// Les cinq tables décompressées : fonctions, sauts, instructions, arguments, textes.
    public static byte[][] Tables(byte[] b, out int globales)
    {
        if (b.Length < 32 || !b.AsSpan(0, 4).SequenceEqual("XQ32"u8)) throw new XqErreur("ce n'est pas un script XQ32");
        globales = U16(b, 20);
        return new[] { 6, 8, 12, 16, 22 }.Select(p =>
        {
            int debut = U16(b, p) * 4;
            if (debut + 4 > b.Length) throw new XqErreur("script tronqué");
            return U32(b, debut) >> 3 == 0 ? [] : Rom.Decompresser(b[debut..]) ?? throw new XqErreur("compression illisible");
        }).ToArray();
    }

    static byte[] Nom(byte[] textes, uint place)
    {
        int n = place < textes.Length ? textes.AsSpan((int)place).IndexOf((byte)0) : -1;
        return n >= 0 ? textes.AsSpan((int)place, n).ToArray() : throw new XqErreur("texte hors de sa table");
    }

    public static Xq Lire(byte[] b)
    {
        byte[][] t = Tables(b, out int globales);
        var (f, s, ins, a, textes) = (t[0], t[1], t[2], t[3], t[4]);
        var fonctions = new List<(int debut, int fin, int saut, XqFonction f)>();
        for (int p = 0; p + TailleFonction <= f.Length; p += TailleFonction)
        {
            var (debut, fin, saut, sauts) = (U16(f, p + 8), U16(f, p + 10), U16(f, p + 12), U16(f, p + 14));
            if (fin < debut || fin * TailleInstruction > ins.Length || (saut + sauts) * TailleSaut > s.Length) throw new XqErreur("table des fonctions abîmée");
            var x = new XqFonction { Nom = Nom(textes, U32(f, p)), Locales = U16(f, p + 16), Objets = U16(f, p + 18), Params = (int)U32(f, p + 20) };
            for (int i = saut; i < saut + sauts; i++)
                x.Etiquettes.Add((Nom(textes, U32(s, i * TailleSaut)), (int)U32(s, i * TailleSaut + 8) - debut));
            for (int i = debut; i < fin; i++)
            {
                int q = i * TailleInstruction, premier = U16(ins, q), n = U16(ins, q + 2);
                if ((premier + n) * TailleArgument > a.Length) throw new XqErreur("table des instructions abîmée");
                var args = new XqArg[n];
                for (int k = 0; k < n; k++)
                {
                    var (type, v) = (U32(a, (premier + k) * TailleArgument), U32(a, (premier + k) * TailleArgument + 4));
                    args[k] = type == Texte ? new(type, 0, Nom(textes, v)) : new(type, v);
                }
                x.Corps.Add(new((ushort)U16(ins, q + 4), (ushort)U16(ins, q + 6), args));
            }
            fonctions.Add((debut, fin, saut, x));
        }
        // le fichier les trie par CRC32 : l'ordre du source est celui des instructions
        return new Xq { Globales = globales, Fonctions = fonctions.OrderBy(x => (x.debut, x.fin, x.saut)).Select(x => x.f).ToList() };
    }

    // --- écriture --------------------------------------------------------------------------------------
    /// La table des textes. Un texte déjà là, ou qui finit un texte déjà là, n'est pas écrit deux fois.
    sealed class TableTextes
    {
        public readonly List<byte> Octets = [];
        readonly Dictionary<string, uint> connus = [];

        public uint Place(byte[] texte)
        {
            string cle = Encoding.Latin1.GetString(texte);
            if (connus.TryGetValue(cle, out uint place)) return place;
            byte[] fini = [.. texte, 0];
            int ou = CollectionsMarshal.AsSpan(Octets).IndexOf(fini);
            if (ou < 0)
            {
                ou = Octets.Count;
                Octets.AddRange(fini);
            }
            return connus[cle] = (uint)ou;
        }
    }

    static ushort Petit(int v) => v is >= 0 and <= 0xFFFF ? (ushort)v : throw new XqErreur("script trop grand pour le format");

    public byte[] Ecrire()
    {
        var parCrc = new SortedDictionary<uint, XqFonction>();
        foreach (XqFonction f in Fonctions)
            if (!parCrc.TryAdd(f.Crc, f)) throw new XqErreur($"fonction en double : {XqTexte.Sjis(f.Nom)}");

        // ordre des textes dans le jeu : noms des fonctions, des étiquettes, puis arguments
        var textes = new TableTextes();
        foreach (XqFonction f in parCrc.Values) textes.Place(f.Nom);
        using MemoryStream sauts = new(), instructions = new(), arguments = new(), fonctions = new();
        BinaryWriter s = new(sauts), ins = new(instructions), a = new(arguments), fo = new(fonctions);
        var debuts = new Dictionary<uint, (int instruction, int saut)>();
        int nIns = 0, nSauts = 0, nArgs = 0;
        foreach (XqFonction f in Fonctions)
        {
            debuts[f.Crc] = (nIns, nSauts);
            foreach (var (nom, ou) in f.Etiquettes.OrderBy(e => Crc(e.Nom)))
            {
                s.Write(textes.Place(nom));
                s.Write(Crc(nom));
                s.Write((uint)(nIns + ou));
            }
            nSauts += f.Etiquettes.Count;
            nIns += f.Corps.Count;
        }
        foreach (XqInstruction i in Fonctions.SelectMany(f => f.Corps))
        {
            ins.Write(Petit(nArgs));
            ins.Write(Petit(i.Args.Length));
            ins.Write(i.Dest);
            ins.Write(i.Type);
            ins.Write(0);
            foreach (XqArg x in i.Args)
            {
                a.Write(x.Type);
                a.Write(x.Texte != null ? textes.Place(x.Texte) : x.V);
            }
            nArgs += i.Args.Length;
        }
        foreach (var (crc, f) in parCrc)
        {
            var (instruction, saut) = debuts[crc];
            fo.Write(textes.Place(f.Nom));
            fo.Write(crc);
            foreach (int v in new[] { instruction, instruction + f.Corps.Count, saut, f.Etiquettes.Count, f.Locales, f.Objets }) fo.Write(Petit(v));
            fo.Write(f.Params);
        }

        using var sortie = new MemoryStream();
        sortie.Write(new byte[32]);
        var places = new List<int>();
        foreach (byte[] table in new[] { fonctions.ToArray(), sauts.ToArray(), instructions.ToArray(), arguments.ToArray(), textes.Octets.ToArray() })
        {
            places.Add((int)sortie.Length / 4);
            sortie.Write(Rom.Compresser(table) ?? throw new XqErreur("compression impossible"));
            sortie.Write(new byte[(4 - sortie.Length % 4) % 4]);
        }
        byte[] b = sortie.ToArray();
        "XQ32"u8.CopyTo(b);
        int p = 4;
        foreach (int v in new[] { Fonctions.Count, places[0], places[1], nSauts, places[2], nIns, places[3], nArgs, Globales, places[4] })
        {
            BinaryPrimitives.WriteUInt16LittleEndian(b.AsSpan(p), Petit(v));
            p += 2;
        }
        return b;
    }

    // --- place des variables ---------------------------------------------------------------------------
    static IEnumerable<int> Variables(XqInstruction i) => i.Args.Where(a => a.Type == Variable).Select(a => (int)a.V).Prepend(i.Dest);

    /// Combien de variables d'une sorte (Objet ou Globale) ce code demande.
    public static int Compter(IEnumerable<XqInstruction> corps, int sorte) =>
        corps.SelectMany(Variables).Where(v => v >= sorte && v < sorte + 1000).Select(v => v - sorte + 1).DefaultIfEmpty(0).Max();

    /// La plus grande $local utilisée. La destination de return, goto et if n'en est pas une.
    public static int DerniereLocale(IEnumerable<XqInstruction> corps) =>
        corps.SelectMany(i => Variables(i).Skip(XqTexte.DestFixe(i.Type) != 0 ? 1 : 0)).Where(v => v is >= Local and < Objet)
            .Select(v => v - Local).DefaultIfEmpty(0).Max();

    /// Variables temporaires à réserver, comme le compilateur du jeu dans 83 % des fonctions.
    /// Les arguments se calculent de gauche à droite : une variable garde sa place jusqu'au bout, une constante
    /// la rend aussitôt (un nombre négatif ou un CRC32 en prend deux).
    public static int CompterLocales(List<XqInstruction> corps)
    {
        static int Cout(ReadOnlySpan<XqArg> args)
        {
            int pris = 0, max = 0;
            foreach (XqArg a in args)
                if (a.Type == Variable) max = Math.Max(max, ++pris);
                else max = Math.Max(max, pris + (a.Type == Ident || a.Type is Entier or Decimal && a.V >> 31 != 0 ? 2 : 1));
            return max;
        }

        int total = DerniereLocale(corps);
        foreach (XqInstruction i in corps)
        {
            int local = i.Dest is >= Local and < Objet ? i.Dest - Local : 0, n = i.Args.Length;
            total = Math.Max(total, i.Type switch
            {
                XqTexte.Yield or XqTexte.Goto => 0,
                XqTexte.If or XqTexte.IfNot => 1 + Cout(i.Args.AsSpan(Math.Min(1, n))),
                XqTexte.Affecter when local == 0 && n > 0 => Cout(i.Args.AsSpan(0, n - 1)) + Math.Max(0, Cout(i.Args.AsSpan(n - 1)) - 1),
                XqTexte.Appel => local + Cout(i.Args.AsSpan(Math.Min(1, n))),
                _ => local + Cout(i.Args),
            });
        }
        return total;
    }
}
