#pragma once
#include <vector>
#include <string>
#include <cstdint>
#include <cstddef>

// L'ordre impose par le sujet : haut, bas, gauche, droite.
enum Direction { TOP, BOTTOM, LEFT, RIGHT, DIRECTION_MAX };
struct State {
    int player = -1;
    std::vector<int> boxes; // Triees : les caisses ne sont pas distinguees.
    bool operator==(const State& b) const { return player == b.player && boxes == b.boxes; }
};
struct StateHash { std::size_t operator()(const State& s) const; };
class Board {
    int rows_ = 0, cols_ = 0;
    std::vector<bool> walls_, goals_, dead_;
    std::vector<int> targets_;
    std::vector<std::vector<int>> distances_;
    State initial_;
    void computeDeadlocks();
public:
    explicit Board(const std::string& path);
    int rows() const { return rows_; }
    int cols() const { return cols_; }
    int size() const { return rows_ * cols_; }
    const State& initial() const { return initial_; }
    bool wall(int p) const { return p < 0 || p >= size() || walls_[p]; }
    bool goal(int p) const { return p >= 0 && p < size() && goals_[p]; }
    bool dead(int p) const { return p >= 0 && p < size() && dead_[p]; }
    int neighbor(int p, int dir) const;
    bool hasBox(const State& s, int p) const;
    bool move(const State& s, int dir, State& next) const;
    bool solved(const State& s) const;
    bool blocked(const State& s, bool dynamic) const;
    int heuristic(const State& s) const;
};
