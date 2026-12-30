using System.Windows;

namespace YokaiWatch3Editor.Outils;

/// Un outil de l'éditeur. `Page` est créée au premier affichage, puis gardée.
public sealed record Outil(string Cle, string Icone, string Nom, string Resume, Func<FrameworkElement> Page)
{
    public string Infobulle => $"{Nom}\n{Resume}"; // le nom aussi : il est caché quand le menu est replié
}

public static class Registre
{
    /// Pour ajouter un outil : une page (UserControl) dans Outils/, et une ligne ici.
    public static readonly Outil[] Outils =
    [
        new("cfgbin", "\uE8A5", "Tables (cfg.bin)", "Voir et modifier les tables du jeu", () => new CfgBinPage()),
        new("yokai", "\uE77B", "Fiche Yo-kai", "Stats, attaques, butin et textes d'un Yo-kai sur une page ; créer un nouveau Yo-kai", () => new YokaiPage()),
        new("cartes", "\uE707", "Cartes", "Poser des Yo-kai, des combats, des coffres et des zones sur les cartes du jeu", () => new CartePage()),
        new("enchainements", "\uE8D4", "Enchaînements", "Ce qui se passe après un dialogue ou dans une zone, étape par étape : réponses, combat, scène, cadeau...", () => new EnchainementPage()),
        new("cexpr", "\uE8EF", "CExpression", "Écrire et lire les conditions du jeu", () => new ExprPage()),
        new("xq", "\uE943", "Scripts du jeu (.xq)", "Lire et modifier les scripts du jeu : événements, mises en scène, menus", () => new XqPage()),
        new("scripts", "\uE756", "Scripts du SDK", "Lancer les scripts Python du projet", () => new ScriptsPage()),
    ];
}
