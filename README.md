# Sokoban — Projet de théorie des graphes

**Steeven LEPEMBE · Maëlys FIATY · Clementine AMBANI**  
Bachelor BIC3 — ESILV

## Lancer le jeu (Windows / Code::Blocks)

1. Décompresser le ZIP dans un dossier local. Ouvrir `Sokoban.cbp`.
2. Il faut un compilateur MinGW-w64 64 bits compatible C++17 et les **en-têtes de développement Allegro 5.2** (`allegro5/allegro5.h`, etc.). Les quatre DLL 64 bits fournies ne contiennent pas ces en-têtes. Utiliser idéalement l'installation Allegro du cours. Dans Project > Build options > Search directories > Compiler, ajouter le dossier `include` d'Allegro. Si le linker ne sait pas utiliser les DLL directement, remplacer les entrées DLL par les bibliothèques d'importation compatibles `.dll.a` du SDK.
3. Choisir Release et Build (Ctrl+F9). Puis lancer `lancer_windows.bat`, qui ajoute le dossier `dll` au PATH et garde le répertoire du projet comme dossier de travail. Si Windows signale une autre DLL manquante, installer/copier les dépendances correspondantes du SDK et du compilateur (même architecture).
4. Ne pas déplacer l'exécutable seul : les dossiers `images` et `levels` doivent rester accessibles depuis la racine du projet.

La fenêtre Allegro n'a pas été compilée ni exécutée dans l'environnement de test Linux, où le SDK est absent. Vérifier ce lancement avant le dépôt. Le moteur et les algorithmes ont, eux, été compilés et testés.

## Commandes

| Touche | Fonction |
|---|---|
| Flèches | Jouer manuellement |
| 1 / 2 / 3 | Brute force / BFS / DFS |
| 4 / 5 | Greedy / A* |
| D | Alterner sans deadlocks, statiques, statiques + dynamiques |
| N / B | Niveau suivant / précédent |
| R | Recommencer le niveau |
| Q / Échap | Quitter |

Les algorithmes partent de l'état courant. Une solution trouvée est rejouée automatiquement. Les cases mortes statiques sont rouges lorsque le filtrage est actif. Les limites par défaut sont de 150 000 nœuds explorés et 5 secondes. Un arrêt sur limite ne veut pas dire que le niveau est insoluble.

## Commande Allegro installateur 
Il faut se cd au bon fichier avant tout, ensuite :
$ g++ -std=c++17 -O2 main.cpp Maze.cpp GraphicAllegro5.cpp Board.cpp Solver.cpp -o sokoban.exe -lallegro_image -lallegro_font -lallegro_primitives -lallegro -lpsapi

## Tester sans Allegro (C++17)

Depuis la racine du projet :

```sh
cmake -S . -B build -DBUILD_GUI=OFF
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Ou sous Linux avec g++ :

```sh
g++ -std=c++17 -O2 Board.cpp Solver.cpp cli.cpp -o sokoban_cli
./sokoban_cli levels/Easy2.txt astar static
python3 benchmark.py --exe ./sokoban_cli
```

Sous Windows avec CMake multi-configuration, utiliser le chemin réel vers `sokoban_cli.exe` (souvent `build/Release/sokoban_cli.exe`). La commande CLI accepte les algorithmes `brute`, `bfs`, `dfs`, `greedy`, `astar`, les modes `none`, `static`, `dynamic`, puis une limite de nœuds et de secondes facultatives. Exemple : `sokoban_cli levels/Medium2.txt greedy dynamic 150000 5`.

Pour compiler la GUI avec CMake sous Linux, installer les paquets de développement Allegro 5 et pkg-config, puis `cmake -S . -B build -DBUILD_GUI=ON` et `cmake --build build`. Lancer depuis la racine `./build/sokoban`.

## Structure

- `Board` et `State` : terrain fixe, objectifs, caisses triées, déplacements légaux, heuristique et cases mortes.
- `Solver` : cinq parcours, reconstruction du chemin, limites, statistiques.
- `Maze` et `GraphicAllegro5` : adaptation du moteur à l'affichage Allegro du sujet.
- `main.cpp` : interface et commandes ; `cli.cpp` : essais indépendants de l'affichage ; `tests.cpp` : tests de régression.
- `docs/benchmark.csv` : 144 essais réels (16 niveaux × 9 configurations) ; `docs/ANALYSE.md` : tableaux et explications ; `docs/SOUTENANCE.md` : aide à l'oral.

Les huit sprites fournis ont été convertis de WebP en PNG ; un fond neutre a été ajouté car `ground_06.png` n'était pas fourni. Les solutions ne sont pas codées en dur.

## Périmètre du rendu

Niveaux 1 et 2 : algorithmes et comparatifs implémentés. Niveau 3 : détection dynamique des carrés bloqués et comparaison Greedy (questions 1 et 2). Les tunnels, zones d'objectifs à entrée unique et poussées forcées vers un goal (questions 3 à 5) ne sont pas implémentés. Le versionnement Git doit être réellement effectué pendant votre travail : aucun historique artificiel n'a été créé. Vérifier avec l'équipe les contributions réelles et ajouter vos propres captures de la GUI avant la remise.
