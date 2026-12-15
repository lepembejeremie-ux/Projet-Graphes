#include "Maze.h"
#include "GraphicAllegro5.h"
#include <utility>
#include <algorithm>
bool Maze::updatePlayer(int dir) {
    State next;
    if(!board_.move(state_,dir,next)) return false;
    state_=std::move(next);direction_=dir;return true;
}
void Maze::draw(GraphicAllegro5& g,bool showDeadlocks) const {
    // Adapter les cases a la zone de jeu, sans chevaucher le tableau de bord.
    const int tile=std::min({64, 1128/board_.cols(), 528/board_.rows()});
    const int ox=(g.resX-tile*board_.cols())/2;
    const int oy=74+(528-tile*board_.rows())/2;
    auto sprite=[&](pSurface image,int x,int y){
        if(image) al_draw_scaled_bitmap(image,0,0,al_get_bitmap_width(image),al_get_bitmap_height(image),x,y,tile,tile,0);
    };
    g.drawRect(ox-4,oy-4,ox+tile*board_.cols()+4,oy+tile*board_.rows()+4,al_map_rgb(49,65,84),1,false);
    for(int p=0;p<board_.size();++p) {
        int col=p%board_.cols(), row=p/board_.cols();
        int x=ox+col*tile,y=oy+row*tile;
        if(board_.wall(p)) {
            g.drawRect(x,y,x+tile,y+tile,al_map_rgb(53,68,88),1,false);
            g.drawRect(x+1,y+1,x+tile-1,y+tile-1,al_map_rgb(78,95,118),0,false);
            continue;
        }
        auto floor=(col+row)%2?al_map_rgb(29,40,56):al_map_rgb(34,46,63);
        g.drawRect(x,y,x+tile,y+tile,floor,1,false);
        if(showDeadlocks&&board_.dead(p)) {
            g.drawRect(x+1,y+1,x+tile-1,y+tile-1,al_map_rgb(102,35,47),1,false);
            g.drawRect(x+2,y+2,x+tile-2,y+tile-2,al_map_rgb(220,78,91),0,false);
        }
        if(board_.goal(p)) {
            al_draw_filled_circle(x+tile/2.0f,y+tile/2.0f,tile*0.25f,al_map_rgb(32,85,79));
            al_draw_circle(x+tile/2.0f,y+tile/2.0f,tile*0.25f,al_map_rgb(74,222,184),2.0f);
            sprite(g.getSprite(BITMAP_GOAL),x,y);
        }
        if(board_.hasBox(state_,p)) {
            sprite(g.getSprite(board_.goal(p)?BITMAP_BOX_PLACED:BITMAP_BOX),x,y);
            if(board_.goal(p)) g.drawRect(x+2,y+2,x+tile-2,y+tile-2,al_map_rgb(74,222,184),2,false);
        }
    }
    sprite(g.getSpritePlayer(direction_),ox+state_.player%board_.cols()*tile,oy+state_.player/board_.cols()*tile);
}
