#pragma once
#include "Board.h"
#include <string>
#include <vector>
class GraphicAllegro5;
class Maze {
    Board board_;
    State state_;
    int direction_=RIGHT;
public:
    explicit Maze(const std::string& path):board_(path),state_(board_.initial()){}
    bool updatePlayer(int dir);
    bool isSolution() const { return board_.solved(state_); }
    void draw(GraphicAllegro5& g,bool showDeadlocks=true) const;
    const Board& board() const { return board_; }
    const State& state() const { return state_; }
};
