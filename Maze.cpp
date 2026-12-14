#include "Maze.h"
#include "GraphicAllegro5.h"
#include <utility>
bool Maze::updatePlayer(int dir) {
    State next;
    if(!board_.move(state_,dir,next)) return false;
    state_=std::move(next);direction_=dir;return true;
}
void Maze::draw(GraphicAllegro5& g,bool showDeadlocks) const {
    for(int p=0;p<board_.size();++p) {
        int x=p%board_.cols(), y=p/board_.cols();
        if(board_.wall(p)) {g.drawT(g.getSprite(BITMAP_WALL),x,y);continue;}
        g.drawT(g.getSprite(BITMAP_GROUND),x,y);
        if(showDeadlocks&&board_.dead(p)) g.drawRect(x,y,x+1,y+1,al_map_rgb(230,110,110),1);
        if(board_.goal(p)) g.drawT(g.getSprite(BITMAP_GOAL),x,y);
        if(board_.hasBox(state_,p)) g.drawT(g.getSprite(board_.goal(p)?BITMAP_BOX_PLACED:BITMAP_BOX),x,y);
    }
    g.drawT(g.getSpritePlayer(direction_),state_.player%board_.cols(),state_.player/board_.cols());
}
