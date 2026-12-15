#!/usr/bin/env bash
# A placer a la racine du projet. A executer dans MSYS2 MINGW64.
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
if [[ "${MSYSTEM:-}" != MINGW64 ]]; then
  echo 'Ouvrir MSYS2 MINGW64 avant de lancer ce script.' >&2; exit 1
fi
for f in main.cpp Maze.cpp GraphicAllegro5.cpp Board.cpp Solver.cpp levels/Easy1.txt; do
  [[ -f "$f" ]] || { echo "Fichier manquant : $f" >&2; exit 1; }
done
[[ -d images ]] || { echo 'Dossier images manquant.' >&2; exit 1; }
if ! command -v g++ >/dev/null || ! command -v pkg-config >/dev/null; then
  echo 'Compilateur ou pkg-config manquant. Voir INSTALLATION.md, section 2.' >&2; exit 1
fi
modules=(allegro-5 allegro_image-5 allegro_font-5 allegro_primitives-5)
if ! pkg-config --exists "${modules[@]}"; then
  echo 'SDK Allegro MINGW64 absent ou non configure. Voir INSTALLATION.md, section 2.' >&2
  exit 1
fi
read -r -a flags <<< "$(pkg-config --cflags --libs "${modules[@]}")"
echo 'Compilation de Sokoban...'
g++ -std=c++17 -O2 main.cpp Maze.cpp GraphicAllegro5.cpp Board.cpp Solver.cpp -o sokoban.exe "${flags[@]}" -lpsapi
echo 'Compilation terminee. Lancement du jeu...'
./sokoban.exe
