using System.Runtime.InteropServices;
using System.Text;

namespace YokaiWatch3Editor.Core;

public enum TypeValeur : byte { Texte = 0, Entier = 1, Decimal = 2, Autre = 3 }

public sealed class Ligne
{
    public uint Cle;
    public byte[] Types = [];    // octets tels quels (2 bits par valeur)
    public uint[] Valeurs = [];  // un texte est sa position dans la zone des textes

    // Suivi des modifications (Document) ; jamais écrit dans le fichier
    public uint[]? Origine;      // valeurs lues dans la ROM ; null : ligne ajoutée
    public Ligne? Source;        // ligne ajoutée : celle qu'elle copie
    public int Ordre;            // 0 : ligne du jeu ; n : n-ième copie faite
    public bool TeteCopie;       // première ligne d'un élément copié
    public bool TeteRetiree;     // retirée elle-même...
    public bool Retiree;         // ... ou avec l'élément qui la contient

    public TypeValeur Type(int col) => (TypeValeur)(Types[col / 4] >> (col % 4 * 2) & 3);
}

/// Un .cfg.bin Level-5. Le même format et les mêmes règles que launcher/src/cfg_bin.cpp : un patch exporté
/// par l'éditeur doit donner chez le lanceur ce que l'on voit ici.
public sealed class CfgBin
{
    public const uint SansTexte = 0xFFFFFFFF;

    public readonly List<Ligne> Lignes = [];
    readonly Dictionary<uint, string> noms = [];
    readonly Dictionary<string, uint> textesConnus = [];
    readonly List<byte> textes = [];
    uint nombreTextes;
    byte[] fin = []; // table des noms de lignes, réécrite telle quelle

    static int Aligner(int n, int a) => (n + a - 1) & ~(a - 1);

    /// CRC32 du texte : l'identifiant de presque tout dans le jeu.
    public static uint Crc(string s)
    {
        uint c = 0xFFFFFFFF;
        foreach (byte o in Encoding.UTF8.GetBytes(s))
        {
            c ^= o;
            for (int k = 0; k < 8; k++) c = (c & 1) != 0 ? 0xEDB88320 ^ (c >> 1) : c >> 1;
        }
        return ~c;
    }

    public static CfgBin Lire(byte[] b)
    {
        uint U32(int p) => BitConverter.ToUInt32(b, p);
        if (b.Length < 16) throw new FormatException("fichier trop court");
        uint n = U32(0), debut = U32(4), taille = U32(8);
        if (debut > b.Length || taille > b.Length - debut || n > b.Length / 8) throw new FormatException("ce n'est pas un .cfg.bin (ou il est compressé)");
        var c = new CfgBin { nombreTextes = U32(12) };
        int p = 16;
        for (uint r = 0; r < n; r++)
        {
            if (p + 5 > debut) throw new FormatException("ligne tronquée");
            var l = new Ligne { Cle = U32(p) };
            int nb = b[p + 4], octets = (nb + 3) / 4, types = p + 5;
            p = Aligner(types + octets, 4);
            if (p + nb * 4 > debut) throw new FormatException("ligne tronquée");
            l.Types = b[types..(types + octets)];
            l.Valeurs = new uint[nb];
            for (int i = 0; i < nb; i++, p += 4) l.Valeurs[i] = U32(p);
            l.Origine = (uint[])l.Valeurs.Clone();
            c.Lignes.Add(l);
        }
        c.textes.AddRange(b.AsSpan((int)debut, (int)taille));
        for (int at = 0; at < c.textes.Count;)
        {
            int f = c.FinTexte(at);
            c.textesConnus.TryAdd(c.Texte((uint)at)!, (uint)at);
            at = f + 1;
        }
        int t = Aligner((int)(debut + taille), 16);
        if (t < b.Length) c.fin = b[t..];
        if (c.fin.Length >= 16)
        {
            uint nb = BitConverter.ToUInt32(c.fin, 4), at = BitConverter.ToUInt32(c.fin, 8);
            for (int i = 0; i < nb && 16 + (i + 1) * 8 <= c.fin.Length; i++)
            {
                long s = (long)at + BitConverter.ToUInt32(c.fin, 16 + i * 8 + 4);
                if (s >= c.fin.Length) continue;
                int e = Array.IndexOf(c.fin, (byte)0, (int)s);
                c.noms.TryAdd(BitConverter.ToUInt32(c.fin, 16 + i * 8), Encoding.UTF8.GetString(c.fin, (int)s, (e < 0 ? c.fin.Length : e) - (int)s));
            }
        }
        return c;
    }

    /// Le fichier complet, sans les lignes retirées.
    public byte[] Ecrire()
    {
        var o = new List<byte>();
        void U32(uint v) => o.AddRange(BitConverter.GetBytes(v));
        void Remplir(int a) { while (o.Count % a != 0) o.Add(0xFF); }
        var gardees = Lignes.Where(l => !l.Retiree).ToList();
        U32((uint)gardees.Count);
        U32(0); // début des textes, connu plus bas
        U32((uint)textes.Count);
        U32(nombreTextes);
        foreach (var l in gardees)
        {
            U32(l.Cle);
            o.Add((byte)l.Valeurs.Length);
            o.AddRange(l.Types);
            Remplir(4);
            foreach (uint v in l.Valeurs) U32(v);
        }
        Remplir(16);
        byte[] debut = BitConverter.GetBytes((uint)o.Count);
        for (int i = 0; i < 4; i++) o[4 + i] = debut[i];
        o.AddRange(textes);
        Remplir(16);
        o.AddRange(fin);
        return [.. o];
    }

    // --- textes --------------------------------------------------------------------------------------
    int FinTexte(int at)
    {
        int f = textes.IndexOf(0, at);
        return f < 0 ? textes.Count : f;
    }

    /// null : aucun texte.
    public string? Texte(uint pos) =>
        pos >= textes.Count ? null
            : Encoding.UTF8.GetString(CollectionsMarshal.AsSpan(textes).Slice((int)pos, FinTexte((int)pos) - (int)pos));

    /// Position d'un texte identique, sinon ajouté à la fin.
    public uint AjouterTexte(string s)
    {
        if (textesConnus.TryGetValue(s, out uint at)) return at;
        if (textes.Count > 0 && textes[^1] != 0) textes.Add(0);
        at = (uint)textes.Count;
        textes.AddRange(Encoding.UTF8.GetBytes(s));
        textes.Add(0);
        nombreTextes++;
        return textesConnus[s] = at;
    }

    // --- lignes et listes ----------------------------------------------------------------------------
    public string Nom(uint cle) => noms.TryGetValue(cle, out var n) ? n : $"0x{cle:x8}";
    public string Nom(Ligne l) => Nom(l.Cle);

    static readonly string[] debuts = ["_LIST_BEG", "_LIST_BEGIN", "_BEGIN", "_BEG"], fins = ["_LIST_END", "_END"];

    readonly System.Collections.Concurrent.ConcurrentDictionary<uint, (int, string)> marques = []; // la recherche lit dans un autre fil

    /// 1 : début de liste, -1 : fin, 0 : ligne ordinaire. `nom` : le nom des lignes de la liste.
    public int Marque(uint cle, out string nom)
    {
        if (!marques.TryGetValue(cle, out var m)) marques[cle] = m = Chercher(noms.GetValueOrDefault(cle, ""));
        nom = m.Item2;
        return m.Item1;

        static (int, string) Chercher(string n)
        {
            foreach (string f in debuts) if (n.EndsWith(f, StringComparison.Ordinal)) return (1, n[..^f.Length]);
            foreach (string f in fins) if (n.EndsWith(f, StringComparison.Ordinal)) return (-1, n[..^f.Length]);
            return (0, n);
        }
    }
    public int Marque(Ligne l) => Marque(l.Cle, out _);

    /// La liste X_LIST_BEG ... X_LIST_END dont la ligne X est un élément. false : elle n'en a pas.
    public bool ListeDe(int ligne, out int debut, out int fin)
    {
        debut = ligne; fin = 0;
        string nom;
        for (int d = 0; ;)
        {
            if (debut == 0) return false;
            int m = Marque(Lignes[--debut].Cle, out nom);
            if (m < 0) d++;
            else if (m > 0 && d-- == 0) break;
        }
        if (nom != Nom(Lignes[ligne])) return false; // ligne rattachée à un élément d'une autre liste
        for (int i = debut + 1, d = 0; i < Lignes.Count; i++)
        {
            int m = Marque(Lignes[i]);
            if (m > 0) d++;
            else if (m < 0 && d-- == 0) { fin = i; return true; }
        }
        return false;
    }

    /// Après la ligne et celles qui lui appartiennent.
    public int FinElement(int ligne)
    {
        if (!ListeDe(ligne, out _, out int fin)) return ligne + 1;
        for (int i = ligne + 1, d = 0; i < fin; i++)
        {
            if (d == 0 && Lignes[i].Cle == Lignes[ligne].Cle) return i;
            d += Marque(Lignes[i]);
        }
        return fin;
    }

    int Compter(int debut, int fin)
    {
        Marque(Lignes[debut].Cle, out string nom);
        uint cle = Crc(nom);
        int n = 0;
        for (int i = debut + 1, d = 0; i < fin; i++)
        {
            if (d == 0 && Lignes[i].Cle == cle && !Lignes[i].Retiree) n++;
            d += Marque(Lignes[i]);
        }
        return n;
    }

    /// Le nombre d'éléments est la dernière valeur de X_LIST_BEG. Quelques listes y rangent une capacité plus
    /// grande : elle ne change que si elle devient trop petite. À appeler après avoir ajouté ou retiré `ecart`.
    public void MettreAJourNombre(int ligne, int ecart)
    {
        if (!ListeDe(ligne, out int debut, out int fin)) return;
        var b = Lignes[debut];
        int k = b.Valeurs.Length - 1;
        if (k < 0 || b.Type(k) != TypeValeur.Entier) return;
        int apres = Compter(debut, fin);
        if (b.Valeurs[k] == apres - ecart || b.Valeurs[k] < apres) b.Valeurs[k] = (uint)apres;
    }

    /// Colonne tenue à jour toute seule (nombre d'éléments d'une liste).
    public bool EstNombre(Ligne l, int col) => col == l.Valeurs.Length - 1 && l.Type(col) == TypeValeur.Entier && Marque(l) > 0;
}
