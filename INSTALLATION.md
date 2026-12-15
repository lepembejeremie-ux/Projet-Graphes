# Installation et lancement — Projet Sokoban

**ESILV — Bachelor BIC3 | Théorie des graphes**  
Steeven LEPEMBE, Maëlys FIATY, Clementine AMBANI  
Windows 64 bits · VS Code · MSYS2 MINGW64 · C++17 · Allegro 5

## 1. Récupérer le projet

Installer Git, VS Code et MSYS2 si nécessaire :
- https://git-scm.com/download/win
- https://code.visualstudio.com/download
- https://www.msys2.org/

Accepter l'invitation GitHub si le dépôt est privé. Dans PowerShell, se placer dans le dossier parent où l'on souhaite récupérer le projet :

```powershell
git clone https://github.com/lepembejeremie-ux/Projet-Graphes.git
cd Projet-Graphes
```

Ne pas refaire `git clone` si le projet est déjà présent. Ouvrir le dossier existant avec VS Code. Choisir uniquement sa propre branche :

| Membre | Commande |
|---|---|
| Steeven | `git switch SL-Workspace` |
| Maëlys | `git switch MF-Workspace` |
| Clementine | `git switch CA-Workspace` |
| Version stable | `git switch main` |

```powershell
code .
```

Les branches doivent déjà exister sur GitHub. Si nécessaire, `git fetch origin` puis `git switch --track origin/MF-Workspace` (adapter le nom à sa branche).

## 2. Vérifier l'environnement MINGW64

Ouvrir **MSYS2 MINGW64** depuis le menu Démarrer. Les commandes Bash de cette section ne sont pas des commandes PowerShell.

```bash
echo "$MSYSTEM"
g++ --version
pkg-config --modversion allegro-5 allegro_image-5 allegro_font-5 allegro_primitives-5
```

La première commande doit afficher `MINGW64`. Si le compilateur et les quatre modules Allegro sont déjà disponibles, passer directement à la section 3. Ne pas réinstaller ou mettre à jour un environnement de cours qui fonctionne inutilement.

Pour installer le compilateur s'il manque, mettre à jour MSYS2 selon ses instructions (rouvrir le terminal et répéter `pacman -Syu` si demandé), puis :

```bash
pacman -Syu
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-pkgconf
```

Si Allegro manque, vérifier sa disponibilité :

```bash
pacman -Ss mingw-w64-x86_64-allegro
```

Seulement si le paquet exact est disponible :

```bash
pacman -S --needed mingw-w64-x86_64-allegro
```

**Important (15 décembre 2026) :** le catalogue actuel du paquet de base Allegro de MSYS2 ne liste plus MINGW64 parmi ses variantes. L'ancienne page du paquet MINGW64 existe encore, mais ne garantit pas sa disponibilité dans le dépôt. Si `target not found` apparaît, conserver MINGW64 et utiliser le SDK Allegro 5.2 compatible MinGW-w64 64 bits fourni par le cours, ou la même installation fonctionnelle qu'un membre de l'équipe. Ne pas mélanger les bibliothèques UCRT64 et MINGW64 et ne pas installer des paquets anciens au hasard.

Le dossier `dll/` du projet contient des DLL, mais ne remplace pas les en-têtes de développement ni les bibliothèques d'importation du SDK. Toutes les dépendances doivent être compatibles avec le compilateur.

Sources : https://packages.msys2.org/base/mingw-w64-allegro et https://packages.msys2.org/packages/mingw-w64-x86_64-allegro

## 3. Compiler et lancer depuis VS Code (PowerShell)

Ouvrir le terminal intégré à la racine du projet, là où se trouvent `main.cpp`, `Board.cpp`, `Solver.cpp`, `Maze.cpp` et `GraphicAllegro5.cpp`. Adapter le chemin MSYS2 s'il a été installé ailleurs.

```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
g++ --version
```

Avec les bibliothèques Allegro installées dans MINGW64 :

```powershell
g++ -std=c++17 -O2 main.cpp Maze.cpp GraphicAllegro5.cpp Board.cpp Solver.cpp -o sokoban.exe -lallegro_image -lallegro_font -lallegro_primitives -lallegro -lpsapi
if ($LASTEXITCODE -eq 0) { .\sokoban.exe }
```

Avec un SDK de cours externe, adapter les chemins `-I` (include), `-L` (lib), les noms des bibliothèques et le PATH des DLL au SDK exact. Les commandes ci-dessus supposent que le SDK est installé dans MINGW64. Ne pas ajouter les anciennes DLL du projet au PATH lorsque l'installation MINGW64 fournit déjà les siennes.

Pour relancer sans recompiler :

```powershell
.\sokoban.exe
```

Pour le terminal Bash MINGW64, se placer à la racine du projet (exemple pour Steeven) :

```bash
cd "/c/Users/jslep/OneDrive/Desktop/Projet Graphes"
g++ -std=c++17 -O2 main.cpp Maze.cpp GraphicAllegro5.cpp Board.cpp Solver.cpp -o sokoban.exe $(pkg-config --cflags --libs allegro-5 allegro_image-5 allegro_font-5 allegro_primitives-5) -lpsapi && ./sokoban.exe
```

Le dossier courant doit toujours contenir `levels/` et `images/`. Ne pas compiler `cli.cpp` ou `tests.cpp` avec `main.cpp` : chacun possède son propre point d'entrée.

## 4. Utiliser le jeu

| Touche | Fonction |
|---|---|
| Flèches | Déplacement manuel |
| 1 | Brute Force |
| 2 | BFS |
| 3 | DFS |
| 4 | Greedy / Best First Search |
| 5 | A* |
| D | Alterner les modes de détection des deadlocks |
| N / B | Niveau suivant / précédent |
| R | Réinitialiser le niveau et les compteurs |
| Q / Échap | Quitter |

Le tableau de bord sombre affiche le nombre de mouvements automatiques effectués / prévus, le total des déplacements valides, le temps de recherche, les nœuds explorés et les états filtrés.

Appuyer sur R avant de comparer deux algorithmes. Une recherche `solved` à 0 mouvement peut indiquer que le niveau est déjà résolu. `node_limit` indique que le budget de recherche est atteint, pas que le niveau est insoluble.

## 5. Tester sans interface graphique

Dans PowerShell avec MINGW64 dans le PATH :

```powershell
g++ -std=c++17 -O2 Board.cpp Solver.cpp cli.cpp -lpsapi -o sokoban_cli.exe
if ($LASTEXITCODE -eq 0) { .\sokoban_cli.exe levels/Easy1.txt astar static }
```

Le résultat attendu sur Easy1 est une solution de 10 mouvements. Le temps et le nombre de nœuds dépendent de la configuration. Les colonnes de sortie sont : statut, secondes, pic de RAM (Mo), nœuds explorés, générés, filtrés, taille maximale de la frontière, longueur de solution, séquence de directions.

Tests de régression :

```powershell
g++ -std=c++17 -O2 Board.cpp Solver.cpp tests.cpp -o sokoban_tests.exe
if ($LASTEXITCODE -eq 0) { .\sokoban_tests.exe }
```

Pour changer l'algorithme ou le filtrage : `brute`, `bfs`, `dfs`, `greedy`, `astar` et `none`, `static`, `dynamic`. Exemple :

```powershell
.\sokoban_cli.exe levels/Medium2.txt greedy dynamic 150000 5
```

## 6. Dépannage

| Erreur | Action |
|---|---|
| `g++` introuvable | Vérifier le compilateur et le PATH de MINGW64. |
| `allegro5/allegro5.h` introuvable | Installer/configurer les en-têtes du SDK compatible. |
| `cannot find -lallegro...` | Vérifier les bibliothèques d'importation et le dossier lib. |
| DLL manquante au démarrage | Vérifier le PATH et les dépendances du SDK compatible. |
| `target not found` | Voir section 2 ; utiliser le SDK du cours si le paquet n'est plus disponible. |
| `unable to lock database` | Vérifier qu'aucun pacman n'est actif dans aucune fenêtre. En cas de verrou résiduel seulement, supprimer `/var/lib/pacman/db.lck` depuis MSYS2. |
| `sokoban.exe` introuvable | La compilation n'a pas abouti ou le terminal n'est pas à la racine. |
| Niveau ou image introuvable | Vérifier le dossier courant, `levels/` et `images/`. |

## 7. Enregistrer ses modifications

Depuis sa branche personnelle, vérifier les fichiers modifiés avant le commit :

```powershell
git branch --show-current
git status
git add INSTALLATION.md
git commit -m "Ajout du guide d'installation"
git push
```

Pour les changements de code, ajouter les fichiers concernés de la même façon. Ne pas versionner les exécutables générés. Intégrer ensuite les modifications à `main` via une Pull Request GitHub.

## Validation

Ce guide correspond à la structure de l'archive du projet avec thème sombre. Les commandes d'installation et de compilation Windows n'ont pas été exécutées dans l'environnement de création de ce guide. Chaque membre doit vérifier son propre SDK et tester le lancement avant le dépôt.
