# Préparation de la soutenance — 10 à 15 minutes

Steeven LEPEMBE · Maëlys FIATY · Clementine AMBANI

## Déroulement proposé (à répartir entre vous selon vos contributions réelles)

1. **2 min : jeu et modélisation.** Une position = position du joueur et ensemble des positions des caisses ; murs et goals fixes. Transition = un déplacement légal, coût 1. Les caisses sont triées pour identifier un état sans distinguer deux caisses identiques.
2. **3 min : niveau 1.** Expliquer l'énumération brute, la file FIFO du BFS, la pile LIFO du DFS, et l'ensemble des états déjà visités. Montrer Easy1 avec et sans deadlocks (R puis D). Ordre des successeurs : haut, bas, gauche, droite ; insertion inverse sur la pile DFS.
3. **3 min : niveau 2.** Présenter h(n), Greedy et A*, expliquer admissibilité et différence entre poussées et déplacements. Démontrer Easy2 avec BFS et A* (22 mouvements) et Greedy (27 mouvements dans les tests). R avant chaque recherche.
4. **3 min : démo et bonus.** Medium2 avec Greedy : 185 mouvements, animation un peu longue ; afficher les statistiques en console. Comparer les modes statiques et dynamiques sur les mesures. Expliquer le carré 2x2 bloqué, et pourquoi un carré entièrement sur des objectifs n'est pas forcément un problème.
5. **1–2 min : bilan.** Limites de mémoire, explosion combinatoire, répartition réelle des tâches, pistes d'amélioration (appariement distinct des objectifs, macro-mouvements). Ne pas prétendre avoir testé l'interface tant que ce n'est pas fait.

## Questions possibles

**Pourquoi ne pas stocker toute la grille dans chaque nœud ?** Les murs et goals sont invariants, donc seul l'état mobile est copié. Cela réduit la mémoire.

**Pourquoi BFS est optimal mais pas DFS ?** BFS explore par profondeur croissante, alors que DFS suit une branche jusqu'à son terme. Une solution trouvée par DFS peut être longue.

**Comment retrouver la solution ?** Chaque nœud mémorise l'indice de son parent et le déplacement qui y a mené. On remonte les parents et on inverse la liste.

**Pourquoi trier les caisses ?** Deux configurations qui échangent deux caisses identiques doivent avoir la même clé dans la table de hachage.

**Pourquoi l'heuristique est-elle admissible ?** Elle calcule des distances de poussées sans les obstacles mobiles ni le déplacement du joueur jusqu'à la caisse. Chaque poussée nécessite au moins un mouvement. Les objectifs peuvent être comptés plusieurs fois, ce qui ne peut que rendre cette borne plus optimiste.

**Comment détecter une case morte ?** Depuis un objectif, simuler les positions précédentes possibles d'une caisse en vérifiant la case du joueur nécessaire à chaque poussée. Une case absente de toutes ces recherches est morte.

**Pourquoi un carré bloqué est-il dynamique ?** Il dépend de l'arrangement des caisses au cours de la résolution, et pas uniquement des murs.

**Quelle différence entre BFS et Best First Search ?** BFS utilise une file FIFO ; Best First Search choisit le nœud au plus faible h(n). A* considère aussi les déplacements déjà effectués g(n).

**Pourquoi les Hard échouent-ils ?** Le nombre d'états explose. Les limites de sécurité arrêtent la recherche sans prouver que le niveau est impossible.

**Que représente le compteur de nœuds ?** Les états effectivement extraits et traités ; brute force peut compter plusieurs fois le même état, tandis que les autres méthodes éliminent les doublons (A* peut rouvrir un état avec un meilleur coût).

**Qui a fait quoi ?** Compléter en groupe avec les contributions réelles avant l'oral ; ne pas inventer une répartition ni un historique Git.
