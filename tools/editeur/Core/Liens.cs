namespace YokaiWatch3Editor.Core;

/// Une ligne d'une table du jeu : la Rang-ième (à partir de 0) qui porte ce nom.
public sealed record Lien(string Chemin, string? Interieur, string Ligne, int Rang)
{
    public string Table => Interieur ?? Chemin[(Chemin.LastIndexOf('/') + 1)..];
}

/// Un endroit où un identifiant est utilisé.
public sealed record Usage(Lien Lien, string Champ, string Qui)
{
    public string Table { get; } = Lien.Table + (Noms.CarteDe(Lien.Chemin) is { Length: > 0 } c ? $" - {c}" : "");
    public string Lieu => $"{Lien.Ligne} {Lien.Rang}";
}

/// Ce qui relie les tables entre elles : qui définit un identifiant, et qui l'utilise.
/// `changees` (Seance.Changees, pris dans le fil de l'interface) : les tables qui ne sont plus celles de la ROM.
public static class Liens
{
    static (string chemin, string? interieur)[] tables = [];
    static uint[][] ids = []; // par table : ses identifiants, triés
    static Task? construction;

    public static bool EstId(uint v) => v is >= 0x10000 and <= 0xFFFF0000;

    /// L'index de toute la ROM, .pck compris, CExpressions comprises. Fait une seule fois (quelques secondes).
    static Task Construire() => construction ??= Task.Run(() =>
    {
        var par = new ParallelOptions { MaxDegreeOfParallelism = Math.Clamp(Environment.ProcessorCount / 2, 1, 6) };
        var listes = new List<(string, string?, uint[])>[Rom.Fichiers.Length];
        Parallel.For(0, Rom.Fichiers.Length, par, i =>
        {
            string f = Rom.Fichiers[i];
            bool pck = f.EndsWith(".pck");
            if (!pck && !f.EndsWith(".cfg.bin") || Rom.Lire(f) is not { } b) return;
            var l = listes[i] = [];
            if (!pck) l.Add((f, null, Identifiants(b)));
            else foreach (string n in Rom.NomsPck(b)) if (n.EndsWith(".cfg.bin") && Rom.LirePck(b, n) is { } t) l.Add((f, n, Identifiants(t)));
        });
        var tout = listes.Where(l => l != null).SelectMany(l => l).ToList();
        ids = tout.Select(t => t.Item3).ToArray();
        tables = tout.Select(t => (t.Item1, t.Item2)).ToArray();
    });

    static uint[] Identifiants(byte[] b)
    {
        CfgBin c;
        try { c = CfgBin.Lire(b); }
        catch (FormatException) { return []; }
        var s = new HashSet<uint>();
        var textes = new HashSet<uint>();
        foreach (var l in c.Lignes)
            for (int i = 0; i < l.Valeurs.Length; i++)
                if (l.Type(i) == TypeValeur.Entier) { if (EstId(l.Valeurs[i])) s.Add(l.Valeurs[i]); }
                else if (l.Type(i) == TypeValeur.Texte && textes.Add(l.Valeurs[i])) s.UnionWith(DansExpr(c.Texte(l.Valeurs[i])));
        return [.. s.Order()];
    }

    static IEnumerable<uint> DansExpr(string? s) =>
        s != null && s.StartsWith("AAAA", StringComparison.Ordinal) && Expr.Essayer(s) is { } n ? Expr.Identifiants(n) : [];

    /// Les tables où chercher : celles de la ROM qui ont l'identifiant, et toutes les changées.
    static HashSet<(string chemin, string? interieur)> Candidates(uint id, Dictionary<(string, string?), CfgBin> changees)
    {
        var vues = new HashSet<(string, string?)>(changees.Keys);
        for (int i = 0; i < tables.Length; i++) if (Array.BinarySearch(ids[i], id) >= 0) vues.Add(tables[i]);
        return vues;
    }

    static CfgBin? Lire((string, string?) t, Dictionary<(string, string?), CfgBin> changees) =>
        changees.TryGetValue(t, out var c) ? c : Seance.DeLaRom(t.Item1, t.Item2);

    /// Tous les usages d'un identifiant. `trop` : la liste est coupée.
    public static async Task<(List<Usage> usages, bool trop)> Usages(uint id)
    {
        var changees = Seance.Changees();
        await Construire();
        return await Task.Run(() =>
        {
            const int maximum = 3000;
            var sortie = new List<Usage>();
            foreach (var t in Candidates(id, changees).OrderBy(t => t.chemin.StartsWith("data/res/map") || t.chemin.StartsWith("data/txt") ? 1 : 0).ThenBy(t => t.chemin, StringComparer.Ordinal))
            {
                if (Lire(t, changees) is not { } c) continue;
                foreach (var (l, rang) in Numerotees(c))
                    for (int i = 0; i < l.Valeurs.Length; i++)
                    {
                        if (l.Type(i) == TypeValeur.Entier ? l.Valeurs[i] != id : l.Type(i) != TypeValeur.Texte || !DansExpr(c.Texte(l.Valeurs[i])).Contains(id)) continue;
                        if (sortie.Count >= maximum) return (sortie, true);
                        string nom = c.Nom(l);
                        string qui = l.Type(i) == TypeValeur.Texte ? Expr.Ecrire(Expr.Essayer(c.Texte(l.Valeurs[i])!)!, true)
                            : i == 0 ? "identifiant de la ligne" : Qui(c, l) ?? "";
                        sortie.Add(new Usage(new Lien(t.chemin, t.interieur, nom, rang), Champs.De(nom, i).Nom, qui));
                    }
            }
            return (sortie, false);
        });
    }

    /// Les lignes qui ne sont pas retirées, avec leur rang parmi celles du même nom.
    static IEnumerable<(Ligne, int)> Numerotees(CfgBin c)
    {
        var rangs = new Dictionary<uint, int>();
        foreach (var l in c.Lignes.ToArray())
        {
            int rang = rangs.GetValueOrDefault(l.Cle);
            rangs[l.Cle] = rang + 1;
            if (!l.Retiree) yield return (l, rang);
        }
    }

    /// Le nom d'une ligne : ce que désigne l'une de ses premières colonnes.
    public static string? Qui(CfgBin c, Ligne l)
    {
        string nom = c.Nom(l);
        for (int i = 0; i < Math.Min(l.Valeurs.Length, 4); i++)
            if (l.Type(i) == TypeValeur.Entier && Noms.Trouver(l.Valeurs[i], Champs.De(nom, i).Sorte) is { } n) return n.Complet;
        return null;
    }

    /// La ligne qui définit cet identifiant : celle dont il est la première colonne. `sauf` : d'où l'on vient.
    public static async Task<Lien?> Definition(uint id, string? sorte, Lien? sauf)
    {
        var changees = Seance.Changees();
        var nom = Noms.Trouver(id, sorte);
        if (nom != null && Noms.TableDe(nom.Sorte) is var (chemin, lignes) && Chercher(id, (chemin, null), lignes, sauf, changees) is { } l) return l;
        await Construire();
        return await Task.Run(() => Candidates(id, changees)
            .OrderBy(c => nom?.Sorte == "texte" && c.chemin.StartsWith("data/res/text/") ? 0 : c.chemin.StartsWith("data/res/") ? 1 : 2)
            .Select(c => Chercher(id, c, [], sauf, changees)).FirstOrDefault(x => x != null));
    }

    static Lien? Chercher(uint id, (string chemin, string? interieur) t, string[] lignes, Lien? sauf, Dictionary<(string, string?), CfgBin> changees)
    {
        if (Lire(t, changees) is not { } c) return null;
        foreach (var (l, rang) in Numerotees(c))
        {
            if (l.Valeurs.Length < 2 || l.Type(0) != TypeValeur.Entier || l.Valeurs[0] != id || c.Marque(l) != 0) continue;
            if (lignes.Length > 0 && !lignes.Contains(c.Nom(l))) continue;
            var r = new Lien(t.chemin, t.interieur, c.Nom(l), rang);
            if (r != sauf) return r;
        }
        return null;
    }
}
