#include "Maze.h"
#include "Solver.h"
#include "GraphicAllegro5.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>
int main(int argc,char** argv) {
    try {
        const std::vector<std::string> levels={"Demo","Easy1","Easy2","Easy3","Easy4","Easy5","Easy6","Medium1","Medium2","Medium3","Medium4","Medium5","Hard1","Hard2","Hard3","Hard4"};
        int index=1;
        if(argc>1) for(int i=0;i<(int)levels.size();++i) if(levels[i]==argv[1]) index=i;
        auto load=[&](){return Maze("levels/"+levels[index]+".txt");};
        Maze maze=load();
        GraphicAllegro5 graphic(1200,820);graphic.show();
        ALLEGRO_EVENT_QUEUE* events=al_create_event_queue();
        if(!events) throw std::runtime_error("Impossible de creer la file d'evenements");
        al_register_event_source(events,al_get_display_event_source(graphic.pDisplay));
        al_register_event_source(events,al_get_keyboard_event_source());
        Pruning pruning=Pruning::Static;
        const char* modes[]={"sans deadlocks","statiques","statiques + dynamiques"};
        const char* names[]={"Brute force","BFS","DFS","Greedy","A*"};
        std::string status="Pret";std::vector<char> playback;std::size_t step=0;
        bool running=true;int moves=0;double nextMove=0;
        while(running) {
            ALLEGRO_EVENT event;
            while(al_get_next_event(events,&event)) {
                if(event.type==ALLEGRO_EVENT_DISPLAY_CLOSE) running=false;
                if(event.type!=ALLEGRO_EVENT_KEY_DOWN) continue;
                int key=event.keyboard.keycode;
                if(key==ALLEGRO_KEY_ESCAPE||key==ALLEGRO_KEY_Q){running=false;break;}
                if(key==ALLEGRO_KEY_R||key==ALLEGRO_KEY_N||key==ALLEGRO_KEY_B) {
                    if(key==ALLEGRO_KEY_N) index=(index+1)%levels.size();
                    if(key==ALLEGRO_KEY_B) index=(index+levels.size()-1)%levels.size();
                    maze=load();playback.clear();step=0;moves=0;status="Pret";continue;
                }
                if(key==ALLEGRO_KEY_D){pruning=static_cast<Pruning>((static_cast<int>(pruning)+1)%3);continue;}
                int dir=-1;
                if(key==ALLEGRO_KEY_UP) dir=TOP;
                if(key==ALLEGRO_KEY_DOWN) dir=BOTTOM;
                if(key==ALLEGRO_KEY_LEFT) dir=LEFT;
                if(key==ALLEGRO_KEY_RIGHT) dir=RIGHT;
                if(dir>=0){playback.clear();step=0;if(maze.updatePlayer(dir)) ++moves;status="Manuel";continue;}
                if(key>=ALLEGRO_KEY_1&&key<=ALLEGRO_KEY_5) {
                    int a=key-ALLEGRO_KEY_1;
                    playback.clear();step=0;
                    graphic.clear();maze.draw(graphic,pruning!=Pruning::None);
                    graphic.drawText("Recherche en cours...",10,785,COLOR_BLACK,false);graphic.display(false);
                    Result r=Solver::solve(maze.board(),maze.state(),static_cast<Algorithm>(a),pruning);
                    std::ostringstream s;s<<names[a]<<" : "<<r.status<<" | "<<r.explored<<" noeuds | "<<std::fixed<<std::setprecision(3)<<r.seconds<<" s | "<<r.moves.size()<<" mouvements";
                    status=s.str();std::cout<<status<<std::endl;
                    if(r.status=="solved"){playback=std::move(r.moves);nextMove=al_get_time();}
                }
            }
            if(!running) break;
            if(step<playback.size()&&al_get_time()>=nextMove){if(maze.updatePlayer(playback[step++])) ++moves;nextMove=al_get_time()+0.065;}
            graphic.clear();maze.draw(graphic,pruning!=Pruning::None);
            graphic.drawText(levels[index]+" | Deplacements : "+std::to_string(moves)+" | "+modes[static_cast<int>(pruning)]+(maze.isSolution()?" | NIVEAU RESOLU !":""),10,730,COLOR_BLACK,false);
            graphic.drawText("Fleches : jouer | 1 Brute | 2 BFS | 3 DFS | 4 Greedy | 5 A* | D : deadlocks",10,750,COLOR_BLACK,false);
            graphic.drawText("N/B : niveau suivant/precedent | R : reset | Q/Echap : quitter",10,768,COLOR_BLACK,false);
            graphic.drawText(status,10,788,COLOR_BLACK,false);graphic.display(false);
        }
        al_destroy_event_queue(events);
        return 0;
    } catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
}
