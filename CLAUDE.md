# Yo-kai Watch 3 : chargeur de mods (Yw3ModLoader)

Réponds en français, y compris les titres et les tableaux. Seuls les noms venant du code restent en anglais.

## Compilation et tests : c'est l'utilisateur qui s'en occupe

- **Ne compile pas et ne teste pas.** Pas de `cmake`, pas de `g++`, pas de programme de test, pas de lancement du jeu.
- L'utilisateur compile et teste lui-même dans CLion (cibles `deploy` et `play`), puis te renvoie les erreurs ou le journal.
- Quand tu as fini une modification, dis ce qu'il faut vérifier, par exemple les lignes à chercher dans le journal.

## Autres règles

- Aucune image ni aucun fichier extrait de la ROM ne doit aller dans le projet ou dans un mod : on lit la ROM pendant le jeu.
- Le dossier du jeu (`%USERPROFILE%\Desktop\YKW3-PC-Builder`) est en lecture seule. Seul le `deploy`, lancé par l'utilisateur, y copie des fichiers.
