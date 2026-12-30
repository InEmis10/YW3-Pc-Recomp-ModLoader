using System.IO;
using System.Windows;

namespace YokaiWatch3Editor.Core;

/// Les tables ouvertes, communes à tous les outils : deux pages qui montrent la même table partagent ses
/// changements, et tout s'enregistre ensemble dans le mod en cours.
public static class Seance
{
    static readonly Dictionary<(string, string?), Document> ouvertes = [];

    /// Une table a changé, ou vient d'être enregistrée.
    public static event Action? Change;
    public static void Signaler()
    {
        if (enBloc) attend = true;
        else Change?.Invoke();
    }

    /// Beaucoup de changements d'un coup : les pages ne se relisent qu'une fois, à la fin.
    public static void EnBloc(Action a)
    {
        (enBloc, attend) = (true, false);
        try { a(); }
        finally
        {
            enBloc = false;
            if (attend) Signaler();
        }
    }
    static bool enBloc, attend;

    public static List<Document> AEnregistrer => ouvertes.Values.Where(d => !d.Enregistre).ToList();

    static byte[]? Octets(string chemin, string? interieur) =>
        Rom.Lire(chemin) is not { } b ? null : interieur == null ? b : Rom.LirePck(b, interieur);

    /// Les tables ouvertes et celles du mod : les seules à pouvoir différer de la ROM.
    public static Dictionary<(string chemin, string? interieur), CfgBin> Changees()
    {
        var c = new Dictionary<(string, string?), CfgBin>();
        foreach (var d in ouvertes.Values) if (d.Chemin != null) c[(d.Chemin, d.Interieur)] = d.Cfg;
        foreach (var (chemin, interieur) in Mod.Tables())
            if (!c.ContainsKey((chemin, interieur)) && DeLaRom(chemin, interieur, true) is { } t) c[(chemin, interieur)] = t;
        return c;
    }

    /// Une table lue dans la ROM, avec ou sans le patch du mod. null : illisible.
    public static CfgBin? DeLaRom(string chemin, string? interieur, bool avecMod = false)
    {
        try
        {
            if (Octets(chemin, interieur) is not { } b) return null;
            return avecMod ? Creer(b, chemin, interieur, out _).Cfg : CfgBin.Lire(b);
        }
        catch (FormatException) { return null; }
    }

    static Document Creer(byte[] b, string chemin, string? interieur, out string? message)
    {
        message = null;
        Document Neuf() => new(b) { Titre = interieur ?? chemin[(chemin.LastIndexOf('/') + 1)..], Chemin = chemin, Interieur = interieur };
        var d = Neuf();
        if (Mod.CheminPatch(chemin, interieur) is not { } patch || !File.Exists(patch)) return d;
        try
        {
            d.Importer(File.ReadAllText(patch));
            d.PatchLu = patch;
        }
        catch (FormatException x)
        {
            d = Neuf(); // sans les modifs déjà rejouées
            message = $"Le patch {Path.GetFileName(patch)} de {Mod.Nom} n'est pas relu : {x.Message}.\nLa table du jeu est ouverte sans lui.";
        }
        return d;
    }

    /// Ouvre une table de la ROM avec les changements du mod. FormatException si elle est illisible.
    public static Document Ouvrir(string chemin, string? interieur, out string? message)
    {
        message = null;
        if (ouvertes.TryGetValue((chemin, interieur), out var d)) return d;
        byte[] b = Octets(chemin, interieur) ?? throw new FormatException("lecture impossible (détails dans editeur.log)");
        return ouvertes[(chemin, interieur)] = Creer(b, chemin, interieur, out message);
    }

    /// Un fichier du disque : sans mod ni patch.
    public static Document OuvrirDisque(string fichier) =>
        ouvertes.TryGetValue((fichier, "disque"), out var d) && !d.Enregistre ? d // du travail en cours : on y revient
            : ouvertes[(fichier, "disque")] = new Document(File.ReadAllBytes(fichier)) { Titre = Path.GetFileName(fichier) };

    /// Un autre mod est choisi : les tables de la ROM seront relues. `tout` faux : sauf celles qui ont du travail.
    public static void Fermer(bool tout)
    {
        foreach (var (cle, d) in ouvertes.ToArray()) if (d.Chemin != null && (tout || d.Enregistre)) ouvertes.Remove(cle);
        if (tout || Placements.Enregistre) Placements.Oublier();
        XqSeance.Fermer(tout);
    }

    static MessageBoxResult Demander(Window f, string s, MessageBoxButton b) => MessageBox.Show(f, s, "Enregistrer", b, MessageBoxImage.Warning);

    /// Chaque table changée devient un patch du mod (retiré s'il n'y a plus de changement). Faux : pas tout enregistré.
    public static bool Enregistrer(MainWindow f, out string message)
    {
        var liste = AEnregistrer.Where(d => d.Chemin != null).ToList();
        message = "Rien à enregistrer";
        bool poses = !Placements.Enregistre, scripts = !XqSeance.Enregistre, tousLesScripts = true;
        if (liste.Count == 0 && !poses && !scripts) return true;
        if (Mod.Dossier == null && !f.ChoisirMod()) { message = "Pas enregistré : aucun mod choisi"; return false; }
        int total = 0, faites = 0;
        var aussi = new List<string>();
        if (poses)
            try { aussi.Add($"{Placements.Enregistrer()} élément(s) sur les cartes"); }
            catch (Exception x) when (x is IOException or UnauthorizedAccessException)
            {
                Demander(f, $"Les éléments posés sur les cartes ne sont pas enregistrés.\n{x.Message}", MessageBoxButton.OK);
                message = "Pas enregistré : " + x.Message;
                return false;
            }
        if (scripts)
            try { aussi.Add(XqSeance.Enregistrer(q => Demander(f, q, MessageBoxButton.YesNo) == MessageBoxResult.Yes, out tousLesScripts)); }
            catch (Exception x) when (x is IOException or UnauthorizedAccessException)
            {
                Demander(f, $"Les scripts ne sont pas tous enregistrés.\n{x.Message}", MessageBoxButton.OK);
                message = "Pas enregistré : " + x.Message;
                return false;
            }
        if (liste.Count == 0)
        {
            message = $"Enregistré dans {Mod.Nom} : {string.Join(", ", aussi)}";
            if (scripts) Signaler();
            return tousLesScripts;
        }
        foreach (var d in liste)
        {
            string vers = Mod.CheminPatch(d.Chemin!, d.Interieur)!, json = d.ExporterPatch(out int n, out string? attention);
            bool existe = File.Exists(vers);
            if (existe && vers != d.PatchLu && Demander(f, $"{Mod.Nom} a déjà un patch pour cette table, que l'éditeur n'a pas relu :\n{Path.GetFileName(vers)}\n\nLe remplacer ?",
                    MessageBoxButton.YesNo) != MessageBoxResult.Yes) continue;
            try
            {
                if (n > 0)
                {
                    Directory.CreateDirectory(Path.GetDirectoryName(vers)!);
                    File.WriteAllText(vers, json);
                }
                else if (existe) File.Delete(vers);
            }
            catch (Exception x) when (x is IOException or UnauthorizedAccessException)
            {
                Demander(f, $"{d.Titre} : enregistrement impossible.\n{x.Message}", MessageBoxButton.OK);
                continue;
            }
            d.PatchLu = n > 0 ? vers : null;
            d.Enregistre = true;
            total += n;
            faites++;
            if (attention != null) Demander(f, $"{d.Titre} : {attention}", MessageBoxButton.OK);
        }
        message = $"Enregistré dans {Mod.Nom} : {faites} table(s), {total} modification(s)" + string.Concat(aussi.Select(a => ", " + a));
        Signaler();
        return faites == liste.Count && tousLesScripts;
    }

    /// Avant de changer de mod, ou de fermer l'éditeur (`disque` : compter aussi les fichiers du disque). Faux : rester.
    public static bool PeutFermer(MainWindow f, bool disque)
    {
        var liste = AEnregistrer.Where(d => disque || d.Chemin != null).ToList();
        bool rienDAutre = Placements.Enregistre && XqSeance.Enregistre;
        if (liste.Count == 0 && rienDAutre) return true;
        string noms = string.Join("\n", liste.Select(d => d.Titre).Concat(XqSeance.AEnregistrer.Select(d => d.Chemin)).Take(8).Select(n => "- " + n))
            + (liste.Count + XqSeance.AEnregistrer.Count > 8 ? "\n..." : "") + (Placements.Enregistre ? "" : "\n- éléments posés sur les cartes");
        if (liste.Any(d => d.Chemin == null) // des fichiers du disque : ils ne vont pas dans un mod
            && Demander(f, $"Des fichiers du disque ont changé sans être enregistrés. Abandonner leurs changements ?\n{noms}", MessageBoxButton.YesNo) != MessageBoxResult.Yes) return false;
        if (liste.All(d => d.Chemin == null) && rienDAutre) return true;
        return Demander(f, $"Enregistrer dans {Mod.Nom ?? "un mod"} avant ?\n{noms}", MessageBoxButton.YesNoCancel) switch
        {
            MessageBoxResult.Yes => Enregistrer(f, out _),
            MessageBoxResult.No => true,
            _ => false,
        };
    }
}
