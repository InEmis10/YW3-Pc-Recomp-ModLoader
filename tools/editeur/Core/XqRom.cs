using System.Collections.Concurrent;
using System.Diagnostics;
using System.IO;
using System.Security.Cryptography;
using System.Text;

namespace YokaiWatch3Editor.Core;

/// Les scripts .xq de la ROM.
public static class XqRom
{
    public static readonly ParallelOptions Quatre = new() { MaxDegreeOfParallelism = 4 };

    public static IEnumerable<string> Chemins => Rom.Fichiers.Where(f => f.StartsWith("seq/", StringComparison.Ordinal) && f.EndsWith(".xq", StringComparison.Ordinal));

    /// Tous les scripts, lus un par un.
    public static IEnumerable<(string chemin, byte[] octets)> Tous()
    {
        foreach (string c in Chemins)
            if (Rom.Lire(c) is { } b) yield return (c, b);
    }

    static readonly string[] tables = ["fonctions", "sauts", "instructions", "arguments", "textes"];

    /// null si le script redonne les mêmes tables après décompilation et compilation, sinon ce qui change.
    static string? Comparer(byte[] original, XqJeu jeu, out string texte, out List<XqRemarque> remarques)
    {
        texte = "";
        remarques = [];
        try
        {
            texte = XqTexte.Decompiler(Xq.Lire(original), jeu.Noms);
            (Xq? x, remarques) = XqVerification.Verifier(texte, jeu);
            if (x == null) return $"ne compile pas, ligne {remarques[0].Ligne} : {remarques[0].Message}";
            byte[] refait = x.Ecrire();
            byte[][] avant = Xq.Tables(original, out int g1), apres = Xq.Tables(refait, out int g2);
            var ecarts = tables.Where((_, i) => !avant[i].AsSpan().SequenceEqual(apres[i])).ToList();
            if (g1 != g2) ecarts.Add("variables globales");
            return ecarts.Count > 0 ? "différent : " + string.Join(", ", ecarts) : null;
        }
        catch (Exception e) when (e is not OutOfMemoryException) { return e.Message; }
    }

    /// L'aller-retour de tous les scripts. Le détail va dans verif_xq.txt, sans rien du contenu des scripts.
    public static string Verifier()
    {
        var chrono = Stopwatch.StartNew();
        var scripts = Chemins.Select(c => (chemin: c, octets: Rom.Lire(c))).ToList(); // un par un : la ROM n'est ouverte qu'une fois
        var jeu = XqJeu.Apprendre(scripts.Where(s => s.octets != null).Select(s => (s.chemin, s.octets!)));
        var ecarts = new ConcurrentBag<string>();
        var empreintes = new ConcurrentBag<string>();
        var avis = new ConcurrentBag<(string chemin, XqRemarque r)>();
        Parallel.ForEach(scripts, Quatre, s =>
        {
            string texte = "";
            List<XqRemarque> remarques = [];
            string erreur = s.octets == null ? "illisible dans la ROM" : Comparer(s.octets, jeu, out texte, out remarques) ?? "";
            foreach (XqRemarque r in remarques) avis.Add((s.chemin, r));
            if (erreur.Length > 0) ecarts.Add($"{s.chemin} : {erreur}");
            empreintes.Add(Convert.ToHexString(SHA256.HashData(Encoding.UTF8.GetBytes(texte))));
        });
        // la même que celle de xq_texte.py si les textes sont les mêmes, au caractère près
        string empreinte = Convert.ToHexString(SHA256.HashData(Encoding.ASCII.GetBytes(string.Concat(empreintes.Order(StringComparer.Ordinal)))))[..16];
        string bilan = $"{scripts.Count - ecarts.Count} scripts identiques sur {scripts.Count}, {jeu.Fonctions.Count} fonctions, {chrono.Elapsed.TotalSeconds:0} s.\n" +
                       $"Empreinte des textes : {empreinte}\n" +
                       $"Avertissements : {avis.Count}, dans {avis.Select(a => a.chemin).Distinct().Count()} scripts";
        var rates = XqVerification.Essayer(jeu);
        bilan += $"\nErreurs bien signalées : {XqVerification.NombreEssais - rates.Count} essais sur {XqVerification.NombreEssais}";
        var completion = XqCompletion.Essayer(jeu);
        bilan += $"\nComplétion : {XqCompletion.NombreEssais - completion.Count} essais sur {XqCompletion.NombreEssais}";
        foreach (string r in rates.Concat(completion)) ecarts.Add(r);
        string fichier = Path.Combine(AppContext.BaseDirectory, "verif_xq.txt");
        File.WriteAllLines(fichier, [bilan, .. ecarts.Order(StringComparer.Ordinal), "",
            .. avis.OrderBy(a => a.chemin, StringComparer.Ordinal).ThenBy(a => a.r.Ligne).Select(a => $"{a.chemin}, ligne {a.r.Ligne} : {a.r.Message}")]);
        return $"{bilan}\n\n{string.Join("\n", ecarts.Order(StringComparer.Ordinal).Take(10))}\nDétails : {fichier}";
    }
}
