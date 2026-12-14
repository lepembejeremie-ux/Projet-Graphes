#include "Board.h"
#include "Solver.h"
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <iostream>
int main(){
    Board b("levels/Easy1.txt"); State s=b.initial(),n;
    assert(!b.move(s,TOP,n)); assert(!b.move(s,LEFT,n));
    assert(!b.move(s,DIRECTION_MAX,n));
    assert(b.move(s,BOTTOM,n)); s=n;
    assert(b.move(s,RIGHT,n)); assert(b.hasBox(n,2*b.cols()+3));
    assert(b.dead(b.cols()+1));
    for(auto a:{Algorithm::Brute,Algorithm::BFS,Algorithm::DFS,Algorithm::Greedy,Algorithm::AStar}){
        for(auto p:{Pruning::None,Pruning::Static,Pruning::Dynamic}){
            auto r=Solver::solve(b,b.initial(),a,p);
            assert(r.status=="solved");
            if(a==Algorithm::BFS||a==Algorithm::AStar||a==Algorithm::Brute) assert(r.moves.size()==10);
            s=b.initial();for(char d:r.moves){assert(b.move(s,d,n));s=n;}assert(b.solved(s));
        }
    }
    Board two("levels/Easy2.txt");
    assert(two.goal(two.initial().player));
    auto bfs=Solver::solve(two,two.initial(),Algorithm::BFS,Pruning::Static);
    auto astar=Solver::solve(two,two.initial(),Algorithm::AStar,Pruning::Static);
    assert(bfs.status=="solved"&&astar.status=="solved"&&bfs.moves.size()==22&&astar.moves.size()==22);
    std::cout<<"Tests OK : murs, directions, poussees, goal sous joueur, deadlocks, relecture et optimalite Easy1/Easy2\n";
}
