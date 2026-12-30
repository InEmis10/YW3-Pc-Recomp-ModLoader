using System.IO;
using System.Text.RegularExpressions;

namespace YokaiWatch3Editor.Core;

/// Une ligne de la vérification. Grave : le script ne compile pas ; sinon, un simple avertissement.
public sealed record XqRemarque(int Ligne, bool Grave, string Message);

/// Une fonction des scripts du jeu. Le même nom peut exister dans plusieurs scripts, avec d'autres paramètres.
public sealed class XqConnue(string nom)
{
    public string Nom => nom;
    public SortedSet<int> Params { get; } = [];
    public SortedSet<string> Scripts { get; } = new(StringComparer.Ordinal);
}

/// Ce que les scripts du jeu apprennent : leurs fonctions, et comment ils appellent les commandes du moteur.
public sealed class XqJeu
{
    public Dictionary<uint, XqConnue> Fonctions { get; } = [];
    /// Numéro de commande (ou d'instruction) -> nombre d'arguments -> combien de fois.
    public Dictionary<ushort, SortedDictionary<int, int>> Commandes { get; } = [];
    /// CRC32 -> nom : le jeu n'appelle une fonction que par son CRC32.
    public Dictionary<uint, string> Noms { get; } = [];

    /// CRC32 d'une fonction -> combien d'appels dans le jeu.
    public Dictionary<uint, int> Appels { get; } = [];
    /// Les commandes du moteur dont on ne connaît que le numéro.
    public List<ushort> SansNom { get; private set; } = [];

    static readonly Lazy<HashSet<int>> table = new(() => // la table des commandes du jeu, à 0x00933ddc
        [.. Regex.Matches(File.ReadAllText(Champs.Donnees("yw3_script.h")), @"YW3_CMD_ADDR_(\d+)").Select(m => int.Parse(m.Groups[1].Value))]);

    public static XqJeu Apprendre(IEnumerable<(string chemin, byte[] octets)> scripts)
    {
        var jeu = new XqJeu();
        Parallel.ForEach(scripts, XqRom.Quatre, s =>
        {
            Xq x;
            try { x = Xq.Lire(s.octets); }
            catch (XqErreur) { return; } // script illisible : ses noms manqueront, rien de plus
            var commandes = x.Fonctions.SelectMany(f => f.Corps).CountBy(i => (i.Type, i.Args.Length)).ToList();
            var appels = x.Fonctions.SelectMany(f => f.Corps).Where(i => i.Type == XqTexte.Appel && i.Args.Length > 0 && i.Args[0].Type == Xq.Ident).CountBy(i => i.Args[0].V).ToList();
            lock (jeu)
            {
                foreach (XqFonction f in x.Fonctions)
                {
                    string nom = XqTexte.Sjis(f.Nom);
                    if (!jeu.Fonctions.TryGetValue(f.Crc, out var c)) jeu.Fonctions[f.Crc] = c = new(nom);
                    c.Params.Add(f.Params);
                    c.Scripts.Add(s.chemin);
                    if (XqTexte.EstNom(nom)) jeu.Noms[f.Crc] = nom;
                }
                foreach (var (crc, fois) in appels) jeu.Appels[crc] = jeu.Appels.GetValueOrDefault(crc) + fois;
                foreach (var ((type, n), fois) in commandes)
                {
                    if (!jeu.Commandes.TryGetValue(type, out var c)) jeu.Commandes[type] = c = [];
                    c[n] = c.GetValueOrDefault(n) + fois;
                }
            }
        });
        // sous 1000, ce sont les opérations (+, if, goto...)
        jeu.SansNom = jeu.Commandes.Keys.Union(table.Value.Select(n => (ushort)n)).Where(n => n >= 1000 && !XqTexte.Commandes.ContainsKey(n)).Order().ToList();
        return jeu;
    }

    public bool CommandeExiste(ushort type) => Commandes.ContainsKey(type) || XqTexte.Commandes.ContainsKey(type) || table.Value.Contains(type);
}

/// Dit ce qui ne va pas dans le texte d'un script, ligne par ligne.
public static class XqVerification
{
    /// Le script est null s'il y a une erreur grave. Les remarques sont dans l'ordre des lignes.
    public static (Xq? script, List<XqRemarque> remarques) Verifier(string texte, XqJeu jeu)
    {
        var erreurs = new List<XqErreur>();
        Xq? x = XqCompilateur.Essayer(texte, erreurs, out var appels);
        var remarques = erreurs.Select(e => new XqRemarque(e.Ligne, true, e.Raison)).ToList();
        // après une erreur, les fonctions du script ne sont pas toutes lues : les appels se vérifieront ensuite
        if (x != null)
        {
            var miennes = x.Fonctions.ToDictionary(f => f.Crc);
            foreach (var (mot, i) in appels)
                if (Appel(mot, i, miennes, jeu) is { } message) remarques.Add(new(mot.Ligne, false, message));
        }
        return (x, remarques.OrderBy(r => r.Ligne).ToList());
    }

    /// Petits scripts faux, et ce qu'il faut en dire : (texte, [(ligne, morceau du message)]). Lancés par XqRom.Verifier.
    static readonly (string texte, (int ligne, string message)[] attendu)[] essais =
    [
        ("A()\n{\n\t$local1 = WaitFrame(3);\n}", []),
        ("A()\n{\n\t$local1 = WaitFram(3);\n}", [(3, "voulais-tu écrire WaitFrame ?")]),
        ("A()\n{\n\t$local1 = WaitFrame(3, 4);\n}", [(3, "2 arguments au lieu de 1")]),
        ("A($param0)\n{\n\t$local1 = A();\n}", [(3, "aucun argument au lieu de 1")]),
        ("A()\n{\n\t$local1 = unk64000(1);\n}", [(3, "pas de commande 64000")]),
        ("A()\n{\n\t$foo1 = 2;\n\t$local1 = 1\n\tgoto \"x\";\n}", [(3, "$foo1"), (4, "« ; »"), (5, "étiquette absente")]),
        ("A()\n{\n\t$local1 = log(\"é\");\n}", [(3, "« é »")]),
        ("A()\n{\n}\nA()\n{\n}", [(4, "fonction en double")]),
        ("A()\n{\n\tyield;", [(3, "fin du script")]),
        ("A()\n{\n\t$local1 = 2.5;\n}", [(3, "2.5f")]),
    ];

    /// Les essais ratés, avec ce qui a été répondu.
    public static List<string> Essayer(XqJeu jeu) => essais.Select(e => (e, r: Verifier(e.texte, jeu).remarques))
        .Where(x => x.r.Count != x.e.attendu.Length || x.r.Zip(x.e.attendu).Any(p => p.First.Ligne != p.Second.ligne || !p.First.Message.Contains(p.Second.message)))
        .Select(x => $"essai {Array.IndexOf(essais, x.e) + 1} raté : " + string.Join(" / ", x.r.Select(r => $"ligne {r.Ligne}, {r.Message}"))).ToList();

    public static int NombreEssais => essais.Length;

    static string Arguments(int n) => n == 0 ? "aucun argument" : n == 1 ? "1 argument" : $"{n} arguments";
    static string Liste(IEnumerable<int> n) => string.Join(" ou ", n);

    static string? Appel(XqMot mot, XqInstruction i, Dictionary<uint, XqFonction> miennes, XqJeu jeu)
    {
        int n = i.Args.Length;
        if (i.Type != XqTexte.Appel)
        {
            if (!jeu.CommandeExiste(i.Type)) return $"le jeu n'a pas de commande {i.Type}";
            if (!jeu.Commandes.TryGetValue(i.Type, out var vus) || vus.ContainsKey(n)) return null; // jamais vue : rien à comparer
            if (vus.Count >= 5 && n > vus.Keys.First()) return null;                                // nombre libre, comme log
            return $"{mot.Texte} : {Arguments(n)}, alors que le jeu en donne {Liste(vus.Keys)} ({vus.Values.Sum()} appels)";
        }
        if (n == 0 || i.Args[0].Type != Xq.Ident) return null; // fonction choisie pendant le jeu
        n--;
        uint crc = i.Args[0].V;
        if (miennes.TryGetValue(crc, out XqFonction? f))
            return f.Params == n ? null : $"{XqTexte.Sjis(f.Nom)} : {Arguments(n)} au lieu de {f.Params}";
        if (jeu.Fonctions.TryGetValue(crc, out XqConnue? c))
            return c.Params.Contains(n) ? null : $"{c.Nom} : {Arguments(n)} au lieu de {Liste(c.Params)}";
        if (mot.Texte == XqTexte.Commandes.GetValueOrDefault(XqTexte.Appel)) return $"aucune fonction connue n'a l'identifiant 0x{crc:X8}";

        string nom = mot.Texte[(mot.Texte.LastIndexOf('.') + 1)..];
        string? proche = Proche(nom, miennes.Values.Select(m => XqTexte.Sjis(m.Nom)).Concat(jeu.Noms.Values).Concat(XqTexte.NumeroCommande.Keys));
        return $"fonction inconnue : {nom}" + (proche != null ? $" (voulais-tu écrire {proche} ?)" : "");
    }

    /// Le nom qui demande le moins de lettres à changer. null si aucun ne ressemble assez.
    static string? Proche(string nom, IEnumerable<string> noms)
    {
        string? mieux = null;
        int limite = Math.Min(3, nom.Length / 3) + 1;
        foreach (string n in noms)
            if (Math.Abs(n.Length - nom.Length) < limite && Ecart(nom, n) is var e && e < limite) (mieux, limite) = (n, e);
        return mieux;
    }

    /// Lettres à ajouter, retirer ou changer pour passer de a à b, sans tenir compte des majuscules.
    static int Ecart(string a, string b)
    {
        int[] avant = Enumerable.Range(0, b.Length + 1).ToArray(), ici = new int[b.Length + 1];
        for (int i = 1; i <= a.Length; i++)
        {
            ici[0] = i;
            for (int j = 1; j <= b.Length; j++)
                ici[j] = Math.Min(Math.Min(avant[j], ici[j - 1]) + 1, avant[j - 1] + (char.ToLowerInvariant(a[i - 1]) == char.ToLowerInvariant(b[j - 1]) ? 0 : 1));
            (avant, ici) = (ici, avant);
        }
        return avant[b.Length];
    }
}
