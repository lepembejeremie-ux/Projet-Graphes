#include "Board.h"
#include <algorithm>
#include <fstream>
#include <queue>
#include <stdexcept>

std::size_t StateHash::operator()(const State& s) const {
    std::size_t h = s.player;
    for (int p : s.boxes) h ^= std::hash<int>{}(p) + 0x9e3779b9 + (h<<6) + (h>>2);
    return h;
}
Board::Board(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Niveau introuvable : " + path);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in,line)) {
        if (!line.empty() && line.back()=='\r') line.pop_back();
        if (line.empty()) continue;
        cols_ = std::max(cols_, static_cast<int>(line.size()));
        lines.push_back(line);
    }
    rows_ = static_cast<int>(lines.size());
    if (!rows_ || !cols_ || rows_>100 || cols_>100) throw std::runtime_error("Dimensions invalides");
    walls_.assign(size(),true); goals_.assign(size(),false);
    for (int r=0;r<rows_;++r) for(int c=0;c<(int)lines[r].size();++c) {
        int p=r*cols_+c; char ch=lines[r][c];
        if (ch=='#'||ch=='X') continue;
        if (std::string(" .$*@+").find(ch)==std::string::npos) throw std::runtime_error("Caractere inconnu");
        walls_[p]=false;
        if(ch=='.'||ch=='*'||ch=='+') { goals_[p]=true; targets_.push_back(p); }
        if(ch=='$'||ch=='*') initial_.boxes.push_back(p);
        if(ch=='@'||ch=='+') {
            if(initial_.player!=-1) throw std::runtime_error("Plusieurs joueurs");
            initial_.player=p;
        }
    }
    if(initial_.player<0 || initial_.boxes.empty() || initial_.boxes.size()>targets_.size()) throw std::runtime_error("Niveau invalide");
    computeDeadlocks();
}
int Board::neighbor(int p,int dir) const {
    if(p<0||p>=size()||dir<0||dir>=DIRECTION_MAX) return -1;
    int r=p/cols_,c=p%cols_;
    if(dir==TOP) --r;
    if(dir==BOTTOM) ++r;
    if(dir==LEFT) --c;
    if(dir==RIGHT) ++c;
    if(r<0||r>=rows_||c<0||c>=cols_) return -1;
    return r*cols_+c;
}
bool Board::hasBox(const State& s,int p) const { return std::binary_search(s.boxes.begin(),s.boxes.end(),p); }
bool Board::move(const State& s,int dir,State& next) const {
    int p=neighbor(s.player,dir);
    if(wall(p)) return false;
    if(hasBox(s,p)) {
        int q=neighbor(p,dir);
        if(wall(q)||hasBox(s,q)) return false;
        next=s;
        *std::lower_bound(next.boxes.begin(),next.boxes.end(),p)=q;
        std::sort(next.boxes.begin(),next.boxes.end());
    } else next=s;
    next.player=p;
    return true;
}
bool Board::solved(const State& s) const {
    return std::all_of(s.boxes.begin(),s.boxes.end(),[this](int p){return goal(p);});
}
// BFS inverse depuis chaque objectif. Pour reculer une caisse, il faut
// une case libre pour la caisse ET une case d'appui pour le joueur.
void Board::computeDeadlocks() {
    dead_.assign(size(),false);
    const int opposite[]={BOTTOM,TOP,RIGHT,LEFT};
    for(int target:targets_) {
        std::vector<int> dist(size(),-1); std::queue<int> q;
        dist[target]=0; q.push(target);
        while(!q.empty()) {
            int p=q.front();q.pop();
            for(int d=0;d<DIRECTION_MAX;++d) {
                int prev=neighbor(p,opposite[d]); int support=neighbor(prev,opposite[d]);
                if(wall(prev)||wall(support)||dist[prev]>=0) continue;
                dist[prev]=dist[p]+1; q.push(prev);
            }
        }
        distances_.push_back(std::move(dist));
    }
    for(int p=0;p<size();++p) if(!wall(p)) {
        dead_[p]=std::all_of(distances_.begin(),distances_.end(),[p](const std::vector<int>& d){return d[p]<0;});
    }
}
bool Board::blocked(const State& s,bool dynamic) const {
    for(int p:s.boxes) if(dead(p)) return true;
    if(!dynamic) return false;
    // Un carre 2x2 plein de murs/caisses est fige. Une caisse hors goal
    // dans ce carre rend la configuration insoluble.
    for(int p:s.boxes) if(!goal(p)) {
        int r=p/cols_, c=p%cols_;
        for(int dr=-1;dr<=0;++dr) for(int dc=-1;dc<=0;++dc) {
            int rr=r+dr,cc=c+dc;
            if(rr<0||cc<0||rr+1>=rows_||cc+1>=cols_) continue;
            bool full=true;
            for(int i=0;i<2;++i) for(int j=0;j<2;++j) {
                int v=(rr+i)*cols_+cc+j;
                if(!wall(v)&&!hasBox(s,v)) full=false;
            }
            if(full) return true;
        }
    }
    return false;
}
int Board::heuristic(const State& s) const {
    // Somme des distances minimales de poussees, sans les autres caisses.
    // Plusieurs caisses peuvent choisir le meme goal : borne inferieure.
    int total=0;
    for(int p:s.boxes) {
        int best=1000000;
        for(const auto& dist:distances_) if(dist[p]>=0) best=std::min(best,dist[p]);
        // Sans deadlocks, conserver une estimation finie pour ces etats.
        if(best!=1000000) total+=best;
    }
    return total;
}
