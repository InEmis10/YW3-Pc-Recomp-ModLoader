using System.Globalization;
using System.IO;
using System.Text.Encodings.Web;
using System.Text.Json;
using System.Text.Json.Nodes;

namespace YokaiWatch3Editor.Core;

/// Une chose posée sur une carte. Écrite telle quelle dans placements.json (format : common/include/placements.h).
public sealed partial class Placement(JsonObject json)
{
    public JsonObject Json { get; } = json;

    internal static string Lire(JsonObject o, string c) => o[c] is JsonValue v && v.TryGetValue(out string? s) ? s : "";
    internal static double Nombre(JsonObject o, string c, double defaut = 0) => o[c] is JsonValue v && v.TryGetValue(out double d) ? d : defaut;
    static bool Oui(JsonObject o, string c) => o[c] is JsonValue v && v.TryGetValue(out bool b) && b;
    internal static void Ecrire(JsonObject o, string c, JsonNode? v, bool vide)
    {
        if (vide) o.Remove(c); else o[c] = v;
        Placements.Modifier();
    }
    internal static uint Identifiant(string s) => s.StartsWith("crc:") ? CfgBin.Crc(s[4..]) : s.StartsWith("0x") && uint.TryParse(s.AsSpan(2), NumberStyles.HexNumber, null, out uint v) ? v : 0;

    public string Type => Lire(Json, "type");
    public string Id => Lire(Json, "id");
    public string Carte => Lire(Json, "carte");
    public double X { get => Nombre(Json, "x"); set => Ecrire(Json, "x", Math.Round(value, 2), false); }
    public double Y { get => Nombre(Json, "y"); set => Ecrire(Json, "y", Math.Round(value, 2), false); }
    public double Z { get => Nombre(Json, "z"); set => Ecrire(Json, "z", Math.Round(value, 2), false); }
    public double? Angle { get => Json.ContainsKey("angle") ? Nombre(Json, "angle") : null; set => Ecrire(Json, "angle", value is { } v ? Math.Round(v, 1) : null, value == null); }

    public uint Qui { get => Identifiant(Lire(Json, "qui")); set => Ecrire(Json, "qui", $"0x{value:x8}", false); }
    public string Nom { get => Lire(Json, "nom"); set => Ecrire(Json, "nom", value, value.Length == 0); }
    public double Rayon { get => Nombre(Json, "rayon", 30); set => Ecrire(Json, "rayon", Math.Round(value, 1), false); }
    public bool Touche { get => Oui(Json, "touche"); set => Ecrire(Json, "touche", value, !value); }
    public bool UneFois { get => Oui(Json, "une_fois"); set => Ecrire(Json, "une_fois", value, !value); }
    public bool Disparait { get => Oui(Json, "disparait"); set => Ecrire(Json, "disparait", value, !value); }
    public uint Objet { get => Identifiant(Lire(Json, "objet")); set => Ecrire(Json, "objet", $"0x{value:x8}", false); }
    public int Nombre_ { get => (int)Nombre(Json, "nombre", 1); set => Ecrire(Json, "nombre", value, false); }
    public string Cible => Lire(Json, "cible");

    /// Une page par bulle.
    public List<string> Dialogue
    {
        get => Textes(Json, "dialogue");
        set => EcrireTextes(Json, "dialogue", value);
    }
    internal static List<string> Textes(JsonObject o, string c) =>
        o[c] is JsonArray a ? a.Select(p => p is JsonValue v && v.TryGetValue(out string? s) ? s : "").ToList() : [];
    internal static void EcrireTextes(JsonObject o, string c, List<string> l) =>
        Ecrire(o, c, new JsonArray([.. l.Select(p => (JsonNode)JsonValue.Create(p)!)]), l.Count == 0);

    /// Une bulle trop grande pour l'écran. null : tout va bien.
    public static string? DefautBulle(string bulle)
    {
        var lignes = bulle.Split('\n');
        return lignes.Length > 3 ? "Plus de 3 lignes : mets la suite dans une autre bulle."
            : lignes.Any(x => x.Length > 46) ? "Une ligne dépasse 46 caractères : va à la ligne avant, sinon elle peut sortir de la bulle." : null;
    }

    // --- action ----------------------------------------------------------------------------------------------
    public static readonly (string cle, string nom)[] Actions =
    [
        ("rien", "Rien"), ("combat", "Lancer un combat"), ("yokai", "Donner un Yo-kai"), ("objet", "Donner un objet"), ("argent", "Donner de l'argent"),
        ("teleportation", "Téléporter"), ("message", "Afficher un message"),
    ];
    JsonObject? A => Json["action"] as JsonObject;
    public string Action
    {
        get => A is { } a ? Lire(a, "genre") : "rien";
        set => Ecrire(Json, "action", new JsonObject { ["genre"] = value }, value == "rien");
    }
    void Poser(string c, JsonNode? v, bool vide = false) { if (A is { } a) Ecrire(a, c, v, vide); }
    public uint ActionId { get => A is { } a ? Identifiant(Lire(a, "id")) : 0; set => Poser("id", $"0x{value:x8}"); }
    public int ActionNombre { get => A is { } a ? (int)Nombre(a, "nombre", 1) : 1; set => Poser("nombre", value); }
    public string ActionTexte { get => A is { } a ? Lire(a, "texte") : ""; set => Poser("texte", value, value.Length == 0); }
    public string ActionCarte { get => A is { } a ? Lire(a, "carte") : ""; set => Poser("carte", value); }
    public (double x, double y, double z)? ActionPosition
    {
        get => A is { } a && a.ContainsKey("x") ? (Nombre(a, "x"), Nombre(a, "y"), Nombre(a, "z")) : null;
        set
        {
            Poser("x", value?.x, value == null);
            Poser("y", value?.y, value == null);
            Poser("z", value?.z, value == null);
        }
    }

    // --- à l'écran ---------------------------------------------------------------------------------------------
    internal static string Dit(uint id, string sorte, string rien) => id == 0 ? rien : Noms.Trouver(id, sorte)?.Texte ?? $"0x{id:x8}";
    public string Titre => Type switch
    {
        "personnage" => Nom.Length > 0 ? Nom : Dit(Qui, "base", "Personnage"),
        "zone" => "Zone : " + Resume,
        "coffre" => "Coffre : " + Dit(Objet, "item", "vide") + (Nombre_ > 1 ? $" x{Nombre_}" : ""),
        "deplace" => "Déplacé : " + Cible,
        _ => Type,
    };
    public string Resume => Enchaine ? $"enchaînement, {LesEtapes.Count} étape(s)" : Action switch
    {
        "combat" => "combat, " + Dit(ActionId, "combat", "à choisir"),
        "yokai" => $"donne {Dit(ActionId, "yokai", "un Yo-kai à choisir")} niv. {ActionNombre}",
        "objet" => $"donne {Dit(ActionId, "item", "un objet à choisir")}" + (ActionNombre > 1 ? $" x{ActionNombre}" : ""),
        "argent" => $"donne {ActionNombre} d'argent",
        "teleportation" => "téléporte vers " + (ActionCarte.Length > 0 ? Dit(CfgBin.Crc(ActionCarte), "carte", "?") : "une carte à choisir"),
        "message" => "message",
        _ => "sans action",
    };
    public string Detail => Probleme ?? (Type == "personnage" && (Enchaine || Action != "rien") ? Resume : Noms.Trouver(CfgBin.Crc(Carte), "carte")?.Texte ?? Carte);

    /// Ce que le lanceur refuserait. null : rien.
    public string? Probleme =>
        Type == "personnage" && Qui == 0 ? "Choisis qui apparaît"
        : Enchaine ? ProblemeEtapes?.texte
        : Type == "personnage" && Action != "rien" && Dialogue.Count == 0 ? "Écris un dialogue : l'action se fait à sa fin"
        : Type == "zone" && Action == "rien" ? "Choisis ce que fait la zone"
        : Type == "coffre" && Objet == 0 ? "Choisis l'objet du coffre"
        : Action is "combat" or "yokai" or "objet" && ActionId == 0 ? "L'action est incomplète"
        : Action == "teleportation" && ActionCarte.Length == 0 ? "Choisis la carte d'arrivée"
        : Action == "message" && ActionTexte.Length == 0 ? "Écris le message" : null;
}

/// Le placements.json du mod en cours. Lu à la demande, enregistré avec les tables (Seance).
public static class Placements
{
    static readonly JsonSerializerOptions options = new() { WriteIndented = true, Encoder = JavaScriptEncoder.UnsafeRelaxedJsonEscaping };
    static string? lu;            // dossier du mod dont viennent les placements
    static JsonObject racine = [];
    static List<Placement> liste = [];

    public static bool Enregistre { get; private set; } = true;
    public static string? Erreur { get; private set; } // fichier illisible : on n'y touche pas

    /// Un placement a changé, ou la liste a été relue.
    public static event Action? Change;
    public static void Modifier() { Enregistre = false; Change?.Invoke(); }

    static string Fichier(string dossier) => Path.Combine(dossier, "placements.json");

    public static IReadOnlyList<Placement> Liste
    {
        get
        {
            if (lu != Mod.Dossier && Enregistre) Relire();
            return liste;
        }
    }

    static void Relire()
    {
        (lu, racine, liste, Erreur) = (Mod.Dossier, [], [], null);
        if (lu == null || !File.Exists(Fichier(lu))) return;
        try
        {
            racine = JsonNode.Parse(File.ReadAllText(Fichier(lu)), null, new JsonDocumentOptions { CommentHandling = JsonCommentHandling.Skip, AllowTrailingCommas = true }) as JsonObject ?? [];
            if (racine["placements"] is JsonArray a) liste = a.OfType<JsonObject>().Select(o => new Placement(o)).ToList();
        }
        catch (Exception x) when (x is JsonException or IOException or UnauthorizedAccessException) { Erreur = $"placements.json de {Mod.Nom} est illisible : {x.Message}"; }
    }

    /// Un autre mod est choisi, ou les changements sont abandonnés.
    public static void Oublier()
    {
        (Enregistre, lu) = (true, "");
        Change?.Invoke();
    }

    public static Placement Ajouter(string type, string carte, double x, double y, double z)
    {
        _ = Liste;
        // un identifiant jamais réutilisé : le chargeur s'en sert pour retenir ce qui est « une seule fois »
        string id;
        do id = $"{type}_{Random.Shared.Next(0x10000):x4}"; while (liste.Exists(p => p.Id == id));
        var n = new Placement(new JsonObject { ["type"] = type, ["id"] = id, ["carte"] = carte }) { X = x, Y = y, Z = z };
        liste.Add(n);
        Modifier();
        return n;
    }

    public static Placement Deplacer(ElementJeu e, string carte)
    {
        if (Deplacement(e, carte) is { } deja) return deja;
        var n = Ajouter("deplace", carte, e.X, e.Y, e.Z);
        n.Json["cible"] = e.Cible;
        if (e.Angle is { } a) n.Angle = a;
        Modifier();
        return n;
    }
    public static Placement? Deplacement(ElementJeu e, string carte) =>
        e.Cible == null ? null : Liste.FirstOrDefault(p => p.Type == "deplace" && p.Carte == carte && p.Cible == e.Cible);

    public static Placement Copier(Placement p, double x, double z)
    {
        var n = Ajouter(p.Type, p.Carte, x, p.Y, z);
        foreach (var (c, v) in p.Json) if (c is not ("type" or "id" or "carte" or "x" or "y" or "z")) n.Json[c] = v?.DeepClone();
        Modifier();
        return n;
    }

    public static void Retirer(Placement p)
    {
        liste.Remove(p);
        Modifier();
    }

    /// Le lanceur installé connaît-il les enchaînements ? Il l'écrit dans son programme (PLACEMENTS_FORMAT, common/include/placements.h).
    public static bool LanceurAJour(string lanceur)
    {
        if (!Liste.Any(p => p.Enchaine)) return true;
        var cle = "placements : format "u8;
        ReadOnlySpan<byte> exe = File.ReadAllBytes(lanceur);
        int i = exe.IndexOf(cle);
        byte demande = Liste.Any(p => p.Etapes.Exists(e => e.Genre is "proposer" or "terminer")) ? (byte)'4' : Liste.Any(p => p.Etapes.Exists(e => e.Genre == "quete" || e.Genre == "si" && e.Test == "quete")) ? (byte)'3' : (byte)'2';
        return i >= 0 && i + cle.Length < exe.Length && exe[i + cle.Length] >= demande && exe[i + cle.Length] <= (byte)'9';
    }

    /// Écrit le fichier (ou le retire s'il n'y a plus rien). Renvoie le nombre de placements.
    public static int Enregistrer()
    {
        if (Erreur != null) throw new IOException(Erreur);
        string f = Fichier(Mod.Dossier!);
        if (liste.Count == 0 && racine.All(c => c.Key is "placements" or "outil")) File.Delete(f);
        else
        {
            racine["outil"] = "atelier"; // la même marque que Document.Marque
            racine["placements"] = new JsonArray([.. liste.Select(p => p.Json.DeepClone())]);
            File.WriteAllText(f, racine.ToJsonString(options));
        }
        Enregistre = true;
        lu = Mod.Dossier;
        return liste.Count;
    }
}
