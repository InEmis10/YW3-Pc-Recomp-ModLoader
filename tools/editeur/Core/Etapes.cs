using System.Text.Json.Nodes;

namespace YokaiWatch3Editor.Core;

/// Une sortie d'étape : « Gagné », « Oui », une réponse... `Vers` : le nom de l'étape suivante, vide = fin.
public sealed class Sortie(string titre, JsonObject ou, string cle)
{
    public string Titre { get; } = titre;
    public string Vers
    {
        get => Placement.Lire(ou, cle);
        set => Placement.Ecrire(ou, cle, value, value.Length == 0);
    }
}

/// Une étape d'un enchaînement (format : common/include/placements.h).
public sealed class Etape(JsonObject json)
{
    public JsonObject Json { get; } = json;

    public sealed record Sorte(string Cle, string Nom, string Couleur, string Aide);
    public static readonly Sorte[] Sortes =
    [
        new("dialogue", "Dialogue", "#7CC4FF", "Une ou plusieurs bulles, avec un choix de réponses si tu veux"),
        new("combat", "Combat", "#FF8080", "Une suite si le joueur gagne, une autre s'il perd ou fuit"),
        new("scene", "Scène du jeu", "#C79BFF", "Joue une cinématique qui existe déjà"),
        new("si", "Condition", "#FFC857", "Deux suites : le joueur a l'objet, l'argent, le drapeau, le Yo-kai, la quête... ou non"),
        new("objet", "Objet", "#7BD88F", "En donner, ou en reprendre avec un nombre négatif"),
        new("argent", "Argent", "#7BD88F", "En donner, ou en reprendre avec un nombre négatif"),
        new("yokai", "Yo-kai", "#7BD88F", "Rejoint l'équipe, ou la boîte si elle est pleine"),
        new("teleportation", "Téléportation", "#5ED3C8", "Vers une autre carte, ou ailleurs sur la même"),
        new("message", "Petit message", "#9AA3AE", "En bas à droite de l'écran, pas dans une bulle"),
        new("drapeau", "Drapeau d'histoire", "#FFC857", "Allume ou éteint un drapeau du jeu"),
        new("proposer", "Proposer une quête", "#FFC857", "Le menu du jeu, avec Accepter et Refuser, puis l'annonce « quête acceptée »"),
        new("terminer", "Terminer une quête", "#FFC857", "L'annonce du jeu, l'expérience et la récompense"),
        new("quete", "Étape de quête", "#FFC857", "Met une quête du journal à une étape, sans rien montrer"),
        new("fin", "Terminé pour de bon", "#FFFFFF", "L'enchaînement ne se refera plus dans cette partie"),
    ];
    public static readonly (string cle, string nom)[] Tests =
        [("objet", "Le joueur a cet objet"), ("argent", "Le joueur a assez d'argent"), ("yokai", "Ce Yo-kai est dans l'équipe"), ("drapeau", "Ce drapeau est allumé"), ("quete", "Cette quête en est à cette étape, ou plus loin")];

    void Poser(string c, JsonNode? v, bool vide = false) => Placement.Ecrire(Json, c, v, vide);

    public string Nom => Placement.Lire(Json, "nom");
    public string Genre => Placement.Lire(Json, "genre");
    public Sorte Fiche => Array.Find(Sortes, s => s.Cle == Genre) ?? new(Genre, $"« {Genre} » inconnu", "#FF8080", "");
    public uint Id { get => Placement.Identifiant(Placement.Lire(Json, "id")); set => Poser("id", $"0x{value:x8}"); }
    /// L'identifiant tel qu'il est écrit : "0x...", ou "crc:mon_mod_quete" pour ce qu'un mod ajoute.
    public string IdEcrit { get => Placement.Lire(Json, "id"); set => Poser("id", value, value.Length == 0); }
    public int Nombre { get => (int)Placement.Nombre(Json, "nombre", 1); set => Poser("nombre", value); }
    public string Texte { get => Placement.Lire(Json, "texte"); set => Poser("texte", value, value.Length == 0); }
    public string Scene { get => Placement.Lire(Json, "scene"); set => Poser("scene", value); }
    public string Carte { get => Placement.Lire(Json, "carte"); set => Poser("carte", value); }
    public string Test { get => Placement.Lire(Json, "test"); set => Poser("test", value); }
    public List<string> Pages { get => Placement.Textes(Json, "pages"); set => Placement.EcrireTextes(Json, "pages", value); }
    public (double x, double y, double z)? Position
    {
        get => Json.ContainsKey("x") ? (Placement.Nombre(Json, "x"), Placement.Nombre(Json, "y"), Placement.Nombre(Json, "z")) : null;
        set
        {
            Poser("x", value?.x, value == null);
            Poser("y", value?.y, value == null);
            Poser("z", value?.z, value == null);
        }
    }

    List<JsonObject> LesChoix => Json["choix"] is JsonArray a ? a.OfType<JsonObject>().ToList() : [];
    /// Les réponses proposées ; vide : le dialogue continue tout seul. Chaque réponse garde sa suite.
    public List<string> Choix
    {
        get => LesChoix.Select(c => Placement.Lire(c, "texte")).ToList();
        set
        {
            var avant = LesChoix.Select(c => Placement.Lire(c, "suite")).ToList();
            if (avant.Count == 0) avant.Add(Placement.Lire(Json, "suite"));
            if (value.Count == 0)
            {
                Json.Remove("choix");
                Poser("suite", avant[0], avant[0].Length == 0);
                return;
            }
            Json.Remove("suite");
            Poser("choix", new JsonArray([.. value.Select((t, i) => (JsonNode)new JsonObject { ["texte"] = t, ["suite"] = i < avant.Count ? avant[i] : "" })]));
        }
    }

    public List<Sortie> Sorties =>
        Genre == "combat" ? [new("Gagné", Json, "gagne"), new("Perdu ou fuite", Json, "perdu")]
        : Genre == "proposer" ? [new("Acceptée", Json, "accepte"), new("Refusée", Json, "refuse")]
        : Genre == "si" ? [new("Oui", Json, "oui"), new("Non", Json, "non")]
        : LesChoix is { Count: > 0 } c ? c.Select(o => new Sortie(Placement.Lire(o, "texte"), o, "suite")).ToList()
        : [new("", Json, "suite")];

    public void EcrireChoix(int i, string texte) => Placement.Ecrire(LesChoix[i], "texte", texte, false);
    /// Retire une réponse et sa suite. Avec une seule restante, il n'y a plus de choix : sa suite devient celle du dialogue.
    public void RetirerChoix(int i)
    {
        (Json["choix"] as JsonArray)?.Remove(LesChoix[i]);
        if (LesChoix is { Count: 1 } l)
        {
            string suite = Placement.Lire(l[0], "suite");
            Json.Remove("choix");
            Poser("suite", suite, suite.Length == 0);
        }
        Placements.Modifier();
    }

    /// La sorte de nom que désigne `Id`.
    public string SorteId => (Genre == "si" ? Test : Genre) switch { "combat" => "combat", "yokai" => "yokai", "objet" => "item", "drapeau" => "drapeau", "quete" or "proposer" or "terminer" => "quete", _ => "" };

    /// 1 disponible, 2 acceptée, 255 finie ; entre les deux, les étapes propres à la quête.
    public static string EtapeQuete(int n) => n switch { 0 => "inconnue", 1 => "disponible", 2 => "acceptée", 255 => "finie", _ => $"étape {n}" };

    public string Resume
    {
        get
        {
            string id = SorteId.Length == 0 ? "" : Placement.Dit(Id, SorteId, "à choisir");
            return Genre switch
            {
                "dialogue" => Pages.FirstOrDefault()?.Replace('\n', ' ') ?? "à écrire",
                "scene" => Scene.Length == 0 ? "à choisir" : Noms.Trouver(CfgBin.Crc(Scene), "scene")?.Texte ?? Scene,
                "yokai" => $"{id}, niveau {Nombre}",
                "objet" => $"{(Nombre < 0 ? "reprend" : "donne")} {id} x{Math.Abs(Nombre)}",
                "argent" => $"{(Nombre < 0 ? "reprend" : "donne")} {Math.Abs(Nombre)}",
                "teleportation" => Carte.Length == 0 ? "carte à choisir" : Placement.Dit(CfgBin.Crc(Carte), "carte", Carte),
                "message" => Texte,
                "drapeau" => $"{(Nombre != 0 ? "allume" : "éteint")} {id}",
                "quete" => $"{id} : {EtapeQuete(Nombre)}",
                "proposer" or "terminer" => IdEcrit.StartsWith("crc:") ? IdEcrit[4..] : id,
                "si" => Test == "quete" ? $"{id} : {EtapeQuete(Nombre)}{(Nombre is > 0 and < 255 ? " ou plus loin" : "")}" : Test == "argent" ? $"a au moins {Nombre} d'argent" : Test == "objet" ? $"a {id} x{Nombre}" : Test == "yokai" ? $"{id} dans l'équipe" : $"{id} allumé",
                "fin" => "ne recommence plus",
                _ => id,
            };
        }
    }

    /// Ce que le lanceur refuserait dans cette étape seule. null : rien.
    public string? Probleme => Genre switch
    {
        "dialogue" when Pages.Count == 0 => "Écris ce qui est dit",
        "dialogue" when Choix is { Count: > 0 } c && (c.Count is < 2 or > 5 || c.Contains("")) => "Il faut 2 à 5 réponses",
        "scene" when Scene.Length == 0 => "Choisis la scène",
        "teleportation" when Carte.Length == 0 => "Choisis la carte d'arrivée",
        "message" when Texte.Length == 0 => "Écris le message",
        "objet" or "argent" when Nombre == 0 => "Le nombre ne peut pas être 0",
        "si" when Test is "objet" or "argent" or "quete" && Nombre < 1 => "Le nombre doit être au moins 1",
        "quete" or "si" when SorteId == "quete" && Nombre is < 0 or > 255 => "Une étape de quête va de 0 à 255",
        "yokai" when Nombre < 1 => "Le niveau doit être au moins 1",
        _ => SorteId.Length > 0 && Id == 0 ? "Fais ton choix" : Array.Exists(Sortes, s => s.Cle == Genre) ? null : "Genre inconnu",
    };
}

public sealed partial class Placement
{
    public bool Enchaine => Json["etapes"] is JsonArray;
    JsonArray LesEtapes => Json["etapes"] as JsonArray ?? [];
    /// La première est le départ.
    public List<Etape> Etapes => LesEtapes.OfType<JsonObject>().Select(o => new Etape(o)).ToList();
    public Etape? Etape(string nom) => nom.Length == 0 ? null : Etapes.Find(e => e.Nom == nom);
    /// Ce qu'il dit une fois l'enchaînement terminé.
    public List<string> Apres { get => Textes(Json, "apres"); set => EcrireTextes(Json, "apres", value); }

    /// Une étape neuve, au bout de `apres` (null : au départ) ; ce qui suivait la suit.
    public Etape Ajouter(string genre, Sortie? apres)
    {
        int n = 1;
        while (Etape($"e{n}") != null) n++; // un nom repris est sans danger : seules les réponses en dépendent
        var e = new Etape(new JsonObject { ["nom"] = $"e{n}", ["genre"] = genre });
        if (genre == "yokai") e.Json["nombre"] = 10;
        else if (genre == "argent") e.Json["nombre"] = 1000;
        else if (genre == "quete") e.Json["nombre"] = 2;
        else if (genre == "si") e.Json["test"] = "objet";
        string suite = apres != null ? apres.Vers : Etapes.FirstOrDefault()?.Nom ?? "";
        if (suite.Length > 0) e.Sorties[0].Vers = suite;
        if (apres != null) { LesEtapes.Add((JsonNode)e.Json); apres.Vers = e.Nom; }
        else LesEtapes.Insert(0, e.Json);
        Placements.Modifier();
        return e;
    }

    /// Retire une étape : ce qui y menait va à sa première suite.
    public void Retirer(Etape e)
    {
        string nom = e.Nom, suite = e.Sorties[0].Vers;
        if (suite == nom) suite = "";
        bool depart = LesEtapes.IndexOf(e.Json) == 0;
        LesEtapes.Remove(e.Json);
        foreach (var s in Etapes.SelectMany(x => x.Sorties).Where(s => s.Vers == nom)) s.Vers = suite;
        if (depart && Etape(suite) is { } d) Commencer(d);
        Placements.Modifier();
    }

    /// Cette étape devient le départ.
    public void Commencer(Etape e)
    {
        LesEtapes.Remove(e.Json);
        LesEtapes.Insert(0, e.Json);
        Placements.Modifier();
    }

    /// "dialogue", "action" et "une_fois" deviennent des étapes, comme le chargeur les comprend.
    public void Enchainer()
    {
        if (Enchaine) return;
        var l = new JsonArray();
        JsonObject Mettre(JsonObject o)
        {
            o["nom"] = $"e{l.Count + 1}";
            if (l.LastOrDefault() is JsonObject d) d[Lire(d, "genre") == "combat" ? "gagne" : "suite"] = Lire(o, "nom");
            l.Add((JsonNode)o);
            return o;
        }
        if (Type == "personnage")
        {
            var d = Dialogue is { Count: > 0 } p ? p : ["Bonjour !"];
            Mettre(new JsonObject { ["genre"] = "dialogue", ["pages"] = new JsonArray([.. d.Select(t => (JsonNode)t)]) });
        }
        if (Action != "rien")
        {
            string texte = Action == "message" ? "" : ActionTexte;
            var o = Mettre((JsonObject)A!.DeepClone());
            if (texte.Length > 0) { o.Remove("texte"); Mettre(new JsonObject { ["genre"] = "message", ["texte"] = texte }); }
            if (UneFois || Disparait) Mettre(new JsonObject { ["genre"] = "fin" });
        }
        foreach (string c in new[] { "dialogue", "action", "une_fois" }) Json.Remove(c);
        Json["etapes"] = l;
        Placements.Modifier();
    }

    /// Retour au plus simple : le premier dialogue reste, les étapes sont perdues.
    public void Simplifier()
    {
        var d = Etapes.Find(e => e.Genre == "dialogue")?.Pages ?? [];
        Json.Remove("etapes");
        Json.Remove("apres");
        if (Type == "personnage") Dialogue = d;
        Placements.Modifier();
    }

    /// Ce que le lanceur refuserait dans l'enchaînement (mêmes règles que common/src/placements.cpp), et où.
    public (string texte, Etape? ou)? ProblemeEtapes
    {
        get
        {
            var l = Etapes;
            if (l.Count == 0) return ("Ajoute une première étape", null);
            foreach (var e in l) if (e.Probleme is { } s) return ($"{e.Fiche.Nom} : {s}", e);
            bool parle = l.Exists(e => e.Genre == "dialogue");
            if (Type == "zone" && parle && Qui == 0) return ("Choisis qui parle (bloc de départ)", null);
            if (Type == "personnage" && !parle) return ("Un personnage doit avoir au moins un dialogue", null);
            var vues = new HashSet<(string, bool)>();
            var file = new Stack<(Etape e, bool ailleurs)>([(l[0], false)]);
            while (file.TryPop(out var t))
            {
                if (!vues.Add((t.e.Nom, t.ailleurs))) continue;
                if (t.e.Genre == "dialogue" && t.ailleurs) return ("Ce dialogue arrive après une téléportation : il ne marche que sur la carte du départ", t.e);
                foreach (var s in t.e.Sorties)
                    if (Etape(s.Vers) is { } n) file.Push((n, t.e.Genre == "teleportation" ? t.e.Carte != Carte : t.ailleurs));
            }
            if (Type != "personnage") return null;
            var debut = new HashSet<string>();
            var pile = new Stack<Etape>([l[0]]);
            while (pile.TryPop(out var e))
            {
                if (e.Genre == "dialogue" || !debut.Add(e.Nom)) continue;
                if (e.Genre != "si") return ("Un personnage commence par un dialogue, ou par des conditions qui y mènent", e);
                foreach (var s in e.Sorties) if (Etape(s.Vers) is { } n) pile.Push(n);
            }
            return null;
        }
    }
}
