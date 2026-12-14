#pragma once
#include "Board.h"
#include <cstddef>
#include <string>
#include <vector>
enum class Algorithm { Brute, BFS, DFS, Greedy, AStar };
enum class Pruning { None, Static, Dynamic };
struct Result {
    std::string status="exhausted";
    std::vector<char> moves;
    std::size_t explored=0, generated=0, pruned=0, peakFrontier=0;
    double seconds=0;
};
class Solver {
public:
    static Result solve(const Board& board,const State& start,Algorithm algo,Pruning pruning,
                        std::size_t limit=150000,double timeLimit=5.0);
};
Algorithm parseAlgorithm(const std::string& name);
Pruning parsePruning(const std::string& name);
