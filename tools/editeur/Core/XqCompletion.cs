using System.Text.RegularExpressions;

namespace YokaiWatch3Editor.Core;

/// Une ligne de la complétion. Insere remplace le mot commencé ; Recul : de combien reculer ensuite, pour écrire entre les parenthèses.
public sealed record XqProposition(string Nom, string Detail, string Insere, int Recul = 0);

/// Ce que l'éditeur de scripts propose pendant la frappe, et l'aide d'une fonction. Le texte peut être faux ou inachevé.
public static partial class XqCompletion
{
    const int Maximum = 80;

    [GeneratedRegex("""^(?:([A-Za-z_][A-Za-z0-9_]*)|"(?:[^"\\\n]|\\.)*")\(([^)\n]*)\)""", RegexOptions.Multiline)] private static partial Regex Entete();
    [GeneratedRegex("""^[ \t]*("(?:[^"\\\n]|\\.)*")[ \t]*:""", RegexOptions.Multiline)] private static partial Regex Etiquette();
    [GeneratedRegex(@"\$[a-z]+[0-9]+")] private static partial Regex Variable();
    [GeneratedRegex(@"\bgoto\s*$")] private static partial Regex Goto();
    [GeneratedRegex(@"(?:^|[^=!<>+\-*/%&|^])=\s*$")] private static partial Regex Egal();

    static bool Lettre(char c) => char.IsAsciiLetterOrDigit(c) || c == '_';
    static int DebutLigne(string t, int p) => p == 0 ? 0 : t.LastIndexOf('\n', p - 1) + 1;

    /// Les fonctions écrites dans ce texte : nom -> nombre de paramètres.
    static Dictionary<string, int> Miennes(string t)
    {
        var f = new Dictionary<string, int>();
        foreach (Match m in Entete().Matches(t))
            if (m.Groups[1].Success) f.TryAdd(m.Groups[1].Value, m.Groups[2].Value.Count(c => c == '$'));
        return f;
    }

    /// Où est la fonction dans le texte, ou -1.
    public static int Place(string t, string nom) => Entete().Matches(t).FirstOrDefault(m => m.Groups[1].Value == nom)?.Index ?? -1;

    /// Le mot (nom ou variable) sous le curseur.
    public static string Mot(string t, int p)
    {
        int a = p, b = p;
        while (a > 0 && Lettre(t[a - 1])) a--;
        while (b < t.Length && Lettre(t[b])) b++;
        return t[a..b];
    }

    /// Le début du texte ouvert par un guillemet avant `p` ; -1 : hors d'un texte ; -2 : dans un commentaire.
    static int Guillemet(string t, int ligne, int p)
    {
        int g = -1;
        for (int i = ligne; i < p; i++)
            if (g >= 0 && t[i] == '\\') i++;
            else if (t[i] == '"') g = g < 0 ? i : -1;
            else if (g < 0 && t[i] == '/' && i + 1 < p && t[i + 1] == '/') return -2;
        return g;
    }

    /// Les propositions remplacent le texte de `debut` à `fin`. `force` : demandées par Ctrl+Espace, même sans lettre.
    public static (int debut, int fin, List<XqProposition> liste) Proposer(string t, int p, XqJeu jeu, bool force)
    {
        var rien = (p, p, new List<XqProposition>());
        int ligne = DebutLigne(t, p), g = Guillemet(t, ligne, p);
        if (g == -2) return rien;

        // la fonction où l'on écrit : ses étiquettes et ses variables
        int de = -1, a = t.Length;
        foreach (Match m in Entete().Matches(t))
            if (m.Index < p) de = m.Index;
            else { a = m.Index; break; }
        if (de < 0 || t.IndexOf('{', de, p - de) < 0 || t.IndexOf("\n}", de, p - de, StringComparison.Ordinal) >= 0) return rien; // entre deux fonctions
        string corps = t[de..a];

        List<XqProposition> Etiquettes(string mot) => Trier(Etiquette().Matches(corps).Select(m => m.Groups[1].Value).Distinct()
            .Select(e => (e.Trim('"'), new XqProposition(e.Trim('"'), "étiquette", e), 0)), mot);

        if (g >= 0)
            return Goto().IsMatch(t[ligne..g]) ? (g, p < t.Length && t[p] == '"' ? p + 1 : p, Etiquettes(t[(g + 1)..p])) : rien;

        int debut = p, fin = p;
        while (debut > ligne && Lettre(t[debut - 1])) debut--;
        while (fin < t.Length && Lettre(t[fin])) fin++;
        string mot = t[debut..p];
        char avant = debut > ligne ? t[debut - 1] : '\0';
        if (avant == '$')
        {
            debut--;
            var vues = Variable().Matches(corps).Where(m => de + m.Index != debut).CountBy(m => m.Value);
            return (debut, fin, Trier(vues.Where(v => v.Key != "$" + mot).Select(v => (v.Key, new XqProposition(v.Key, v.Value > 1 ? $"{v.Value} fois dans cette fonction" : "1 fois dans cette fonction", v.Key), v.Value)), "$" + mot));
        }
        if (avant is '.' or '#' || mot.Length > 0 && char.IsAsciiDigit(mot[0]) || mot.Length < 2 && !force) return rien;

        string gauche = t[ligne..debut];
        if (Goto().IsMatch(gauche)) return (debut, fin, Etiquettes(mot));
        bool seul = gauche.Trim().Length == 0, valeur = Egal().IsMatch(gauche);
        (string nom, string aide, string insere)[] cles = seul
            ? [("if", "si la valeur est vraie, aller à une étiquette", "if "), ("goto", "aller à une étiquette", "goto "), ("return", "finir la fonction et rendre une valeur", "return "), ("yield", "rendre la main au jeu jusqu'à l'image suivante", "yield;")]
            : valeur ? [("not", "l'inverse : vrai devient faux", "not "), ("new", "un tableau, comme new[10]", "new[")]
            : [("goto", "aller à une étiquette", "goto "), ("not", "si la valeur est fausse", "not "), ("and", "les deux sont vrais", "and "), ("or", "l'un des deux est vrai", "or ")];
        var tout = cles.Select(c => (c.nom, new XqProposition(c.nom, c.aide, c.insere), int.MaxValue));
        bool parentheses = fin < t.Length && t[fin] == '(';
        int suite = fin;
        while (suite < t.Length && t[suite] is ' ' or '\t' or '\r') suite++;
        bool bout = suite == t.Length || t[suite] == '\n'; // rien après sur la ligne : le « ; » aussi
        if (seul || valeur) tout = tout.Concat(Appelables(t, mot, jeu).Select(f =>
        {
            // le jeu range presque toujours le résultat dans $local1, même s'il ne sert pas
            string s = (seul ? "$local1 = " : "") + f.nom + (parentheses ? "" : "()") + (bout ? ";" : "");
            return (f.nom, new XqProposition(f.nom, f.detail, s, parentheses || f.args == 0 ? 0 : bout ? 2 : 1), f.poids);
        }));
        return (debut, fin, Trier(tout, mot));
    }

    /// Le début du nom d'abord, puis ce qui le contient ; dans chaque groupe, le plus utilisé en premier.
    static List<XqProposition> Trier(IEnumerable<(string nom, XqProposition p, int poids)> liste, string mot) =>
        liste.Where(x => x.nom.Contains(mot, StringComparison.OrdinalIgnoreCase))
            .OrderByDescending(x => x.nom.StartsWith(mot, StringComparison.OrdinalIgnoreCase)).ThenByDescending(x => x.poids)
            .ThenBy(x => x.nom, StringComparer.Ordinal).Select(x => x.p).Take(Maximum).ToList();

    /// Les fonctions et les commandes dont le nom contient `mot`. args : combien au moins.
    static IEnumerable<(string nom, string detail, int args, int poids)> Appelables(string t, string mot, XqJeu jeu)
    {
        bool Va(string n) => n.Contains(mot, StringComparison.OrdinalIgnoreCase);
        var miennes = Miennes(t);
        foreach (var (nom, n) in miennes)
            if (Va(nom)) yield return (nom, Detail(nom, miennes, jeu)!, n, int.MaxValue - 1);
        foreach (string nom in XqTexte.NumeroCommande.Keys.Concat(jeu.SansNom.Select(n => $"unk{n}")))
            if (Va(nom))
            {
                var vus = jeu.Commandes.GetValueOrDefault(Numero(nom));
                yield return (nom, Detail(nom, miennes, jeu)!, vus?.Keys.First() ?? 1, vus?.Values.Sum() ?? 0);
            }
        foreach (var (crc, nom) in jeu.Noms)
            if (Va(nom) && !miennes.ContainsKey(nom) && !XqTexte.NumeroCommande.ContainsKey(nom))
                yield return (nom, Detail(nom, miennes, jeu)!, jeu.Fonctions[crc].Params.Min, jeu.Appels.GetValueOrDefault(crc));
    }

    /// Le numéro d'une commande, connue ou non (unk13014) ; 0 si ce n'en est pas une.
    static ushort Numero(string nom) => XqTexte.NumeroInconnu(nom) is >= 0 and <= 0xFFFF and var n ? (ushort)n : XqTexte.NumeroCommande.GetValueOrDefault(nom);

    static string Arguments(IEnumerable<int> n) => string.Join(" ou ", n) is var s && s is "0" ? "aucun argument" : s is "1" ? "1 argument" : $"{s} arguments";

    /// null : ni une fonction, ni une commande connue. Même ordre que le compilateur : les commandes d'abord.
    static string? Detail(string nom, Dictionary<string, int> miennes, XqJeu jeu)
    {
        if (Numero(nom) is > 0 and var n)
        {
            if (!jeu.CommandeExiste(n)) return null;
            var vus = jeu.Commandes.GetValueOrDefault(n);
            return $"commande {n}, " + (vus == null ? "jamais utilisée par le jeu" : (vus.Count >= 5 ? $"{vus.Keys.First()} arguments ou plus" : Arguments(vus.Keys)) + $", {vus.Values.Sum()} appels");
        }
        if (miennes.TryGetValue(nom, out int p)) return $"dans ce script, {Arguments([p])}";
        if (!jeu.Fonctions.TryGetValue(CfgBin.Crc(nom), out XqConnue? c)) return null;
        string ou = c.Scripts.Min!;
        return $"{Arguments(c.Params)}, dans {ou[(ou.LastIndexOf('/') + 1)..^3]}" + (c.Scripts.Count > 1 ? $" et {c.Scripts.Count - 1} autre(s)" : "");
    }

    /// L'aide de l'appel où est le curseur, ou de la fonction dont il touche le nom. "" : rien à dire.
    public static string Aide(string t, int p, XqJeu jeu)
    {
        int ligne = DebutLigne(t, p), virgules = 0;
        if (Guillemet(t, ligne, p) == -2) return "";
        var ouvertes = new Stack<(int place, int virgules)>();
        for (int i = ligne, g = -1; i < p; i++)
            if (g >= 0 && t[i] == '\\') i++;
            else if (t[i] == '"') g = g < 0 ? i : -1;
            else if (g >= 0) continue;
            else if (t[i] == '(') { ouvertes.Push((i, virgules)); virgules = 0; }
            else if (t[i] == ')' && ouvertes.TryPop(out var o)) virgules = o.virgules;
            else if (t[i] == ',') virgules++;
        string nom = ouvertes.TryPeek(out var ici) ? Mot(t, ici.place) : Mot(t, p);
        if (nom.Length == 0 || Detail(nom, Miennes(t), jeu) is not { } detail) return "";
        return $"{nom} : {detail}" + (ouvertes.Count > 0 ? $" ; ici, l'argument {virgules + 1}" : "");
    }

    // --- essais, lancés par XqRom.Verifier ---------------------------------------------------------------
    /// « ¦ » : le curseur. (avant, proposition choisie, après) ; après vide : rien ne doit être proposé.
    static readonly (string avant, string choix, string apres)[] essais =
    [
        ("\t$local1 = WaitFr¦", "WaitFrame", "\t$local1 = WaitFrame(¦);"),
        ("\tWaitFr¦", "WaitFrame", "\t$local1 = WaitFrame(¦);"),
        ("\t$local1 = WaitFr¦(3);", "WaitFrame", "\t$local1 = WaitFrame¦(3);"),
        ("\t$local1 = Aut¦", "Autre", "\t$local1 = Autre();¦"),
        ("\t$local1 = unk1301¦", "unk13014", ""),
        ("\tgoto \"f¦\";", "fin", "\tgoto \"fin\"¦;"),
        ("\tgoto f¦", "fin", "\tgoto \"fin\"¦"),
        ("\tif $par¦ goto \"fin\";", "$param0", "\tif $param0¦ goto \"fin\";"),
        ("\t// WaitFr¦", "", ""),
        ("\t$local1 = log(\"WaitFr¦\");", "", ""),
    ];

    /// Les essais ratés.
    public static List<string> Essayer(XqJeu jeu)
    {
        var rates = new List<string>();
        for (int k = 0; k < essais.Length; k++)
        {
            var (avant, choix, apres) = essais[k];
            string Entourer(string s) => $"A($param0)\n{{\n{s}\n\"fin\":\n\tyield;\n}}\n\nAutre()\n{{\n}}\n";
            string t = Entourer(avant);
            int p = t.IndexOf('¦');
            t = t.Remove(p, 1);
            var (debut, fin, liste) = Proposer(t, p, jeu, false);
            XqProposition? x = liste.Find(l => l.Nom == choix);
            string obtenu = x == null ? "" : t[..debut] + x.Insere[..^x.Recul] + "¦" + x.Insere[^x.Recul..] + t[fin..];
            bool bon = apres.Length > 0 ? obtenu == Entourer(apres) : choix.Length > 0 ? x != null : liste.Count == 0;
            if (!bon) rates.Add($"complétion, essai {k + 1} raté : {liste.Count} proposition(s), {(x == null ? "sans " + choix : "« " + x.Insere + " »")}");
        }
        const string appel = "A()\n{\n\t$local1 = WaitFrame(3, ";
        if (Aide(appel, appel.Length, jeu) is var aide && !(aide.StartsWith("WaitFrame : 1 argument") && aide.EndsWith("l'argument 2"))) rates.Add($"aide de WaitFrame : « {aide} »");
        return rates;
    }

    public static int NombreEssais => essais.Length + 1;
}
