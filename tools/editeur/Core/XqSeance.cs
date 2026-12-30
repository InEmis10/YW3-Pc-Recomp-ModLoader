using System.IO;

namespace YokaiWatch3Editor.Core;

/// Un script ouvert dans l'éditeur.
public sealed class XqDocument(string chemin, string duJeu, string texte, string? dossier)
{
    public string Chemin => chemin;     // seq/event/ev10_2200.xq
    public string DuJeu => duJeu;       // celui de la ROM, décompilé
    public string? Dossier = dossier;   // le mod où il a été lu ou enregistré
    public bool Modifie;
    /// Les avertissements qui viennent déjà du jeu.
    public required HashSet<string> Connus { get; init; }
    public string? Attention { get; init; }

    /// Le texte affiché : l'éditeur le donne à la demande, sans le recopier à chaque lettre. Lignes séparées par \n.
    public Func<string> Lire = () => texte;
}

/// Les scripts ouverts, et leur enregistrement : le texte dans scripts\, sa version compilée dans include\ (les dossiers de
/// data/scripts/xq_mod.py). Le jeu ne lit que la seconde.
public static class XqSeance
{
    static readonly Dictionary<string, XqDocument> ouverts = [];
    static Task<XqJeu>? jeu;

    /// Ce que l'on sait de tous les scripts du jeu : quelques secondes la première fois. La ROM doit être ouverte.
    public static Task<XqJeu> Jeu() => jeu ??= Task.Run(() => XqJeu.Apprendre(XqRom.Tous()));

    public static List<XqDocument> AEnregistrer => ouverts.Values.Where(d => d.Modifie).ToList();
    public static bool Enregistre => AEnregistrer.Count == 0;
    public static bool EstOuvert(XqDocument d) => ouverts.GetValueOrDefault(d.Chemin) == d;

    static string CheminTexte(string mod, string chemin) => Path.Combine(mod, "scripts", Path.ChangeExtension(chemin, ".txt").Replace('/', '\\'));
    static string CheminJeu(string mod, string chemin) => Path.Combine(mod, "include", chemin.Replace('/', '\\'));

    /// Les scripts que le mod en cours remplace.
    public static HashSet<string> DuMod()
    {
        var r = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        if (Mod.Dossier is not { } d) return r;
        void Ajouter(string dossier, string fin)
        {
            string racine = Path.Combine(d, dossier);
            if (!Directory.Exists(Path.Combine(racine, "seq"))) return;
            foreach (string f in Directory.EnumerateFiles(Path.Combine(racine, "seq"), "*" + fin, SearchOption.AllDirectories))
                r.Add(Path.ChangeExtension(Path.GetRelativePath(racine, f), ".xq").Replace('\\', '/'));
        }
        Ajouter("scripts", ".txt");
        Ajouter("include", ".xq");
        return r;
    }

    /// Ceux dont le texte est plus récent que la version compilée : le jeu ne verrait pas les derniers changements.
    public static List<string> Perimes() => Mod.Dossier is not { } d ? [] : DuMod().Where(c =>
    {
        string txt = CheminTexte(d, c), xq = CheminJeu(d, c);
        return File.Exists(txt) && (!File.Exists(xq) || File.GetLastWriteTimeUtc(xq) < File.GetLastWriteTimeUtc(txt));
    }).Order(StringComparer.Ordinal).ToList();

    static string Lignes(string s) => s.Replace("\r\n", "\n");

    /// Ouvre un script : la version du mod s'il en a une, sinon celle du jeu. XqErreur s'il est illisible.
    public static async Task<XqDocument> Ouvrir(string chemin)
    {
        if (ouverts.TryGetValue(chemin, out var d)) return d;
        string? mod = Mod.Dossier;
        XqJeu j = await Jeu();
        d = await Task.Run(() =>
        {
            string duJeu = XqTexte.Decompiler(Xq.Lire(Rom.Lire(chemin) ?? throw new XqErreur("lecture impossible (détails dans editeur.log)")), j.Noms);
            string texte = duJeu;
            string? attention = null;
            if (mod != null)
                try
                {
                    if (File.Exists(CheminTexte(mod, chemin))) texte = Lignes(File.ReadAllText(CheminTexte(mod, chemin)));
                    else if (File.Exists(CheminJeu(mod, chemin))) texte = XqTexte.Decompiler(Xq.Lire(File.ReadAllBytes(CheminJeu(mod, chemin))), j.Noms);
                }
                catch (Exception x) when (x is IOException or UnauthorizedAccessException or XqErreur)
                {
                    attention = $"La version de {Path.GetFileName(mod)} est illisible : {x.Message}.\nCelle du jeu est ouverte à la place.";
                    mod = null; // avant de la remplacer, demander
                }
            return new XqDocument(chemin, duJeu, texte, mod)
            {
                Connus = XqVerification.Verifier(duJeu, j).remarques.Where(r => !r.Grave).Select(r => r.Message).ToHashSet(), Attention = attention,
            };
        });
        if (ouverts.TryGetValue(chemin, out var deja)) return deja; // demandé deux fois de suite
        return ouverts[chemin] = d;
    }

    /// Un autre mod est choisi : les scripts seront relus. `tout` faux : sauf ceux qui ont du travail.
    public static void Fermer(bool tout)
    {
        foreach (var (chemin, d) in ouverts.ToArray()) if (tout || !d.Modifie) ouverts.Remove(chemin);
    }

    /// Dans le mod en cours. Un script qui ne compile pas garde son texte, et le jeu garde sa version d'avant.
    /// `demander` : question par oui ou non. `tous` faux : l'utilisateur en a refusé un.
    public static string Enregistrer(Func<string, bool> demander, out bool tous)
    {
        string mod = Mod.Dossier!;
        var dits = new List<string>();
        tous = true;
        foreach (var d in AEnregistrer)
        {
            string txt = CheminTexte(mod, d.Chemin), xq = CheminJeu(mod, d.Chemin), nom = Path.GetFileNameWithoutExtension(d.Chemin), texte = d.Lire();
            if (d.Dossier != mod && (File.Exists(txt) || File.Exists(xq))
                && !demander($"{Mod.Nom} a déjà une version de ce script, qui n'est pas celle que tu as ouverte :\n{d.Chemin}\n\nLa remplacer ?")) { tous = false; continue; }
            if (texte == d.DuJeu) // revenu à celui du jeu : rien à garder
            {
                foreach (string f in new[] { txt, xq }) if (File.Exists(f)) File.Delete(f);
                dits.Add($"{nom} comme dans le jeu");
            }
            else
            {
                Directory.CreateDirectory(Path.GetDirectoryName(txt)!);
                File.WriteAllText(txt, texte);
                try
                {
                    byte[] b = XqCompilateur.Compiler(texte).Ecrire();
                    Directory.CreateDirectory(Path.GetDirectoryName(xq)!);
                    File.WriteAllBytes(xq, b);
                    dits.Add($"script {nom}");
                }
                catch (XqErreur x) { dits.Add($"script {nom}, qui ne compile pas ({x.Message}) : le jeu garde sa version d'avant"); }
            }
            (d.Dossier, d.Modifie) = (mod, false);
        }
        return dits.Count == 0 ? "aucun script" : string.Join(", ", dits);
    }
}
