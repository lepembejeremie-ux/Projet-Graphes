#include "Solver.h"
#include <algorithm>
#include <chrono>
#include <deque>
#include <functional>
#include <queue>
#include <stdexcept>
#include <unordered_map>
#include <limits>

Algorithm parseAlgorithm(const std::string& n) {
    if(n=="brute") return Algorithm::Brute;
    if(n=="bfs") return Algorithm::BFS;
    if(n=="dfs") return Algorithm::DFS;
    if(n=="greedy") return Algorithm::Greedy;
    if(n=="astar") return Algorithm::AStar;
    throw std::runtime_error("Algorithme inconnu");
}
Pruning parsePruning(const std::string& n) {
    if(n=="none") return Pruning::None;
    if(n=="static") return Pruning::Static;
    if(n=="dynamic") return Pruning::Dynamic;
    throw std::runtime_error("Mode deadlock inconnu");
}
namespace {
using Clock=std::chrono::steady_clock;
struct Node { State state; std::size_t parent; char dir; int depth; };
struct Entry { int priority; std::size_t id; };
struct Compare { bool operator()(const Entry& a,const Entry& b) const {
    return a.priority!=b.priority ? a.priority>b.priority : a.id>b.id;
}};
}
Result Solver::solve(const Board& b,const State& start,Algorithm algo,Pruning pruning,std::size_t limit,double timeLimit) {
    Result r; auto begin=Clock::now();
    auto elapsed=[&](){return std::chrono::duration<double>(Clock::now()-begin).count();};
    auto stop=[&](){if(r.explored>=limit){r.status="node_limit";return true;} if(elapsed()>=timeLimit){r.status="time_limit";return true;}return false;};
    auto dead=[&](const State& s){if(pruning!=Pruning::None&&b.blocked(s,pruning==Pruning::Dynamic)){++r.pruned;return true;}return false;};
    if(b.solved(start)){r.status="solved";r.explored=1;return r;}
    if(dead(start)){r.seconds=elapsed();return r;}
    if(algo==Algorithm::Brute) {
        // Enumeration des sequences par longueur croissante, sans table
        // d'etats visites. Une limite evite de bloquer la demonstration.
        std::vector<char> path;
        std::function<bool(const State&,int)> visit=[&](const State& s,int remaining){
            if(stop()) return false;
            ++r.explored; r.peakFrontier=std::max(r.peakFrontier,path.size()+1);
            if(b.solved(s)){r.moves=path;r.status="solved";return true;}
            if(!remaining) return false;
            for(int d=0;d<DIRECTION_MAX;++d){
                State next; if(!b.move(s,d,next)) continue; ++r.generated;
                if(dead(next)) continue;
                path.push_back(static_cast<char>(d));
                bool found=visit(next,remaining-1);path.pop_back();
                if(found) return true;
                if(r.status!="exhausted") return false;
            }
            return false;
        };
        for(int depth=0;depth<=128;++depth){if(visit(start,depth)||r.status!="exhausted") break; if(depth==128) r.status="depth_limit";}
        r.seconds=elapsed();return r;
    }
    const std::size_t root=std::numeric_limits<std::size_t>::max();
    std::vector<Node> nodes{{start,root,-1,0}};
    std::unordered_map<State,int,StateHash> best{{start,0}};
    std::deque<std::size_t> frontier{0};
    std::priority_queue<Entry,std::vector<Entry>,Compare> pq;
    bool prioritized=algo==Algorithm::Greedy||algo==Algorithm::AStar;
    if(prioritized){frontier.clear();pq.push({b.heuristic(start),0});}
    r.peakFrontier=1;
    while(prioritized?!pq.empty():!frontier.empty()) {
        if(stop()) break;
        std::size_t id;
        if(prioritized){id=pq.top().id;pq.pop();}
        else if(algo==Algorithm::DFS){id=frontier.back();frontier.pop_back();}
        else{id=frontier.front();frontier.pop_front();}
        Node current=nodes[id]; // copie : le vector peut se reallouer
        if(algo==Algorithm::AStar&&best.at(current.state)!=current.depth) continue;
        ++r.explored;
        if(b.solved(current.state)){
            r.status="solved";
            for(auto k=id;nodes[k].parent!=root;k=nodes[k].parent) r.moves.push_back(nodes[k].dir);
            std::reverse(r.moves.begin(),r.moves.end());break;
        }
        std::vector<std::size_t> children;
        for(int d=0;d<DIRECTION_MAX;++d) {
            State next;if(!b.move(current.state,d,next)) continue;++r.generated;
            if(dead(next)) continue;
            int g=current.depth+1;auto old=best.find(next);
            if(old!=best.end()&&(algo!=Algorithm::AStar||old->second<=g)) continue;
            best[next]=g;
            auto k=nodes.size();nodes.push_back({std::move(next),id,static_cast<char>(d),g});
            if(prioritized){int h=b.heuristic(nodes.back().state);pq.push({h+(algo==Algorithm::AStar?g:0),k});}
            else children.push_back(k);
        }
        // Pile LIFO : insertion inverse pour visiter haut/bas/gauche/droite.
        if(algo==Algorithm::DFS) for(auto it=children.rbegin();it!=children.rend();++it) frontier.push_back(*it);
        else for(auto k:children) frontier.push_back(k);
        r.peakFrontier=std::max(r.peakFrontier,prioritized?pq.size():frontier.size());
    }
    r.seconds=elapsed();return r;
}
