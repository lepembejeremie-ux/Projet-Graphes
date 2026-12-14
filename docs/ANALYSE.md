# Analyse des performances

**Steeven LEPEMBE · Maëlys FIATY · Clementine AMBANI**

## Protocole

144 exécutions séquentielles, une par combinaison niveau/algorithme/mode. Même machine Linux x86-64 (Intel Xeon Platinum 8573C, g++ 14.2, `-O2`). Plafonds : 150 000 nœuds explorés et 5 s par essai ; brute force limitée aussi à 128 mouvements. Temps de la recherche seule, hors lecture du terrain, calcul des cases mortes et animation ; pic RSS du processus (MiB), incluant le moteur et ses structures, mesuré par VmHWM. Chaque solution retournée est rejouée et validée par la CLI. Les temps très courts sont indicatifs ; répéter les tests pour une médiane plus robuste. Un échec sur limite ne prouve pas l’insolubilité.

Les tableaux de la page 8 du sujet comparent brute force, BFS et DFS avec et sans cases mortes ; Easy1 est le seul niveau résolu par les trois méthodes dans les limites retenues. Easy2 est aussi présenté, ainsi que Medium2, niveau Medium résolu par Greedy.

## Easy1

| Algorithme | Deadlocks | Statut | Temps (s) | RAM (MiB) | Nœuds | Mouvements |
|---|---|---|---:|---:|---:|---:|
| brute | none | solved | 0.003353 | 1.812 | 64155 | 10 |
| brute | static | solved | 0.002966 | 1.816 | 55567 | 10 |
| bfs | none | solved | 0.000142 | 1.895 | 378 | 10 |
| bfs | static | solved | 0.000110 | 1.875 | 242 | 10 |
| dfs | none | solved | 0.000132 | 1.883 | 392 | 16 |
| dfs | static | solved | 0.000070 | 1.844 | 162 | 16 |
| greedy | static | solved | 0.000017 | 1.824 | 14 | 10 |
| astar | static | solved | 0.000047 | 1.840 | 77 | 10 |
| greedy | dynamic | solved | 0.000020 | 1.824 | 14 | 10 |

## Easy2

| Algorithme | Deadlocks | Statut | Temps (s) | RAM (MiB) | Nœuds | Mouvements |
|---|---|---|---:|---:|---:|---:|
| brute | none | node_limit | 0.008394 | 1.816 | 150000 | — |
| brute | static | node_limit | 0.009560 | 1.812 | 150000 | — |
| bfs | none | solved | 0.006096 | 4.426 | 14344 | 22 |
| bfs | static | solved | 0.005383 | 3.668 | 10609 | 22 |
| dfs | none | solved | 0.001610 | 2.625 | 4753 | 115 |
| dfs | static | solved | 0.001180 | 2.223 | 2889 | 115 |
| greedy | static | solved | 0.000145 | 1.852 | 182 | 27 |
| astar | static | solved | 0.001936 | 2.625 | 3632 | 22 |
| greedy | dynamic | solved | 0.000111 | 1.844 | 140 | 27 |

## Medium2

| Algorithme | Deadlocks | Statut | Temps (s) | RAM (MiB) | Nœuds | Mouvements |
|---|---|---|---:|---:|---:|---:|
| brute | none | node_limit | 0.008826 | 1.820 | 150000 | — |
| brute | static | node_limit | 0.009815 | 1.816 | 150000 | — |
| bfs | none | node_limit | 0.108853 | 38.684 | 150000 | — |
| bfs | static | node_limit | 0.140502 | 35.219 | 150000 | — |
| dfs | none | node_limit | 0.101065 | 30.992 | 150000 | — |
| dfs | static | node_limit | 0.085534 | 31.008 | 150000 | — |
| greedy | static | solved | 0.000397 | 2.000 | 712 | 185 |
| astar | static | node_limit | 0.131175 | 36.152 | 150000 | — |
| greedy | dynamic | solved | 0.000805 | 1.992 | 706 | 185 |

## Bilan sur les 16 niveaux

| Méthode | Deadlocks | Niveaux résolus |
|---|---|---:|
| brute | none | 1/16 |
| brute | static | 1/16 |
| bfs | none | 2/16 |
| bfs | static | 2/16 |
| dfs | none | 2/16 |
| dfs | static | 3/16 |
| greedy | static | 5/16 |
| astar | static | 2/16 |
| greedy | dynamic | 5/16 |

## Conclusions

- Brute force : énumération des suites de mouvements par profondeur croissante sans mémoriser les états. Revisite de nombreux états. Première solution optimale, si trouvée avant la limite.
- BFS : file FIFO, états visités, solution optimale en nombre de déplacements car chaque arc coûte 1.
- DFS : pile LIFO, états visités, première solution non nécessairement optimale. Ici Easy2 : 115 contre 22 en BFS.
- Greedy : priorité h(n), efficace sur plusieurs niveaux mais ne garantit pas la distance minimale.
- A* : priorité g(n)+h(n), g est le nombre de déplacements, h la somme des distances minimales en poussées vers un objectif dans le terrain vide de caisses. Cette borne ne surestime pas les déplacements nécessaires : chaque poussée est un déplacement, les interactions sont ignorées et plusieurs caisses peuvent choisir le même goal. A* conserve le meilleur g et réouvre les états si nécessaire ; une solution extraite de la file est optimale.
- Deadlocks statiques : BFS inverse depuis les objectifs avec la case d’appui du joueur. Les cases inaccessibles à une caisse depuis tous les objectifs sont mortes. Le filtrage sûr ne supprime aucune solution et conserve l’optimalité.
- Deadlocks dynamiques : carré 2 × 2 plein de murs ou caisses, avec au moins une caisse hors objectif. Ces caisses ne peuvent pas sortir du carré. Filtrage pendant la recherche ; le coût de vérification peut compenser le gain en nœuds.
- Le CSV contient aussi les nœuds générés, les candidats rejetés par les deadlocks et la taille maximale de la frontière. Les chemins H/B/G/D sont calculés par le moteur, jamais intégrés aux solutions du jeu.

## Limites

Aucun niveau Hard n’a été résolu sous ces limites. Les optimisations par macro-mouvements et zones d’objectifs ne sont pas réalisées. L’interface Allegro n’a pas été testée dans cet environnement. Faire une démonstration réelle sur le poste du groupe, prendre des captures et reproduire les mesures si nécessaire.
