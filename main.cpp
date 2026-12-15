#include "Maze.h"
#include "Solver.h"
#include "GraphicAllegro5.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <utility>
#include <algorithm>

namespace {
// Texte agrandi a partir de la police integree d'Allegro (pas de fichier TTF requis).
void text(GraphicAllegro5& g, const std::string& value, float x, float y,
          ALLEGRO_COLOR color, float scale=1.0f) {
    ALLEGRO_TRANSFORM old = *al_get_current_transform();
    ALLEGRO_TRANSFORM t;
    al_identity_transform(&t);
    al_scale_transform(&t, scale, scale);
    al_translate_transform(&t, x, y);
    al_use_transform(&t);
    al_draw_text(g.pFont, color, 0, 0, ALLEGRO_ALIGN_LEFT, value.c_str());
    al_use_transform(&old);
}
std::string statusFR(const std::string& s) {
    if(s=="solved") return "Solution trouvee";
    if(s=="node_limit") return "Limite de noeuds atteinte";
    if(s=="time_limit") return "Limite de temps atteinte";
    if(s=="depth_limit") return "Limite de profondeur atteinte";
    return "Aucune solution trouvee";
}
}

int main(int argc,char** argv) {
    try {
        const std::vector<std::string> levels={"Demo","Easy1","Easy2","Easy3","Easy4","Easy5","Easy6","Medium1","Medium2","Medium3","Medium4","Medium5","Hard1","Hard2","Hard3","Hard4"};
        int index=1;
        if(argc>1) for(int i=0;i<(int)levels.size();++i) if(levels[i]==argv[1]) index=i;
        auto load=[&](){return Maze("levels/"+levels[index]+".txt");};
        Maze maze=load();
        GraphicAllegro5 graphic(1200,820);graphic.show();
        al_set_window_title(graphic.pDisplay,"Sokoban | Theorie des graphes");
        ALLEGRO_EVENT_QUEUE* events=al_create_event_queue();
        if(!events) throw std::runtime_error("Impossible de creer la file d'evenements");
        al_register_event_source(events,al_get_display_event_source(graphic.pDisplay));
        al_register_event_source(events,al_get_keyboard_event_source());
        Pruning pruning=Pruning::Static;
        const char* modes[]={"Desactives","Statiques","Statiques + dynamiques"};
        const char* names[]={"Brute force","BFS","DFS","Greedy","A*"};
        const auto white=al_map_rgb(235,242,252), muted=al_map_rgb(156,174,197);
        const auto accent=al_map_rgb(74,222,184), panel=al_map_rgb(24,34,49);
        std::string status="Pret", algorithm="Manuel", details="";
        std::vector<char> playback;
        std::size_t step=0, automaticMoves=0, plannedMoves=0, totalMoves=0;
        bool running=true, autoSession=false, hasSolution=false;
        double nextMove=0;
        auto resetAuto=[&](){
            playback.clear();step=0;automaticMoves=0;plannedMoves=0;
            autoSession=false;hasSolution=false;algorithm="Manuel";details.clear();
        };
        auto render=[&](){
            graphic.clear();
            text(graphic,"SOKOBAN",24,18,white,2.4f);
            text(graphic,"THEORIE DES GRAPHES",24,45,muted,1.1f);
            text(graphic,"NIVEAU : "+levels[index]+"  ("+std::to_string(index+1)+"/"+std::to_string(levels.size())+")",760,22,white,1.6f);
            text(graphic,"Deadlocks : "+std::string(modes[static_cast<int>(pruning)]),760,43,muted,1.2f);
            maze.draw(graphic,pruning!=Pruning::None);
            // Les compteurs distinguent les mouvements du niveau et ceux de la solution courante.
            graphic.drawRect(24,618,1176,748,panel,1,false);
            text(graphic,"MODE / ALGORITHME",42,632,muted,1.2f);
            text(graphic,algorithm,42,651,white,2.0f);
            text(graphic,"MOUVEMENTS AUTO",348,632,muted,1.2f);
            std::string counter=hasSolution?std::to_string(automaticMoves)+" / "+std::to_string(plannedMoves):"-- / --";
            text(graphic,counter,348,651,accent,2.4f);
            text(graphic,"TOTAL NIVEAU",690,632,muted,1.2f);
            text(graphic,std::to_string(totalMoves),690,651,white,2.4f);
            text(graphic,"ETAT",900,632,muted,1.2f);
            text(graphic,maze.isSolution()?"RESOLU !":(autoSession?"AUTO":"MANUEL"),900,651,maze.isSolution()?accent:white,1.8f);
            graphic.drawRect(42,682,1158,689,al_map_rgb(48,64,84),1,false);
            if(hasSolution){
                double progress=plannedMoves?double(automaticMoves)/plannedMoves:1.0;
                graphic.drawRect(42,682,42+static_cast<int>(1116*std::clamp(progress,0.0,1.0)),689,accent,1,false);
            }
            text(graphic,status,42,701,white,1.4f);
            text(graphic,details,42,724,muted,1.2f);
            text(graphic,"Fleches : jouer | 1 Brute | 2 BFS | 3 DFS | 4 Greedy | 5 A* | D : deadlocks",24,765,white,1.2f);
            text(graphic,"N/B : niveau suivant/precedent | R : recommencer | Q/Echap : quitter",24,787,muted,1.2f);
            graphic.display(false);
        };
        while(running) {
            ALLEGRO_EVENT event;
            while(al_get_next_event(events,&event)) {
                if(event.type==ALLEGRO_EVENT_DISPLAY_CLOSE) {running=false;break;}
                if(event.type!=ALLEGRO_EVENT_KEY_DOWN) continue;
                int key=event.keyboard.keycode;
                if(key==ALLEGRO_KEY_ESCAPE||key==ALLEGRO_KEY_Q){running=false;break;}
                if(key==ALLEGRO_KEY_R||key==ALLEGRO_KEY_N||key==ALLEGRO_KEY_B) {
                    if(key==ALLEGRO_KEY_N) index=(index+1)%levels.size();
                    if(key==ALLEGRO_KEY_B) index=(index+levels.size()-1)%levels.size();
                    maze=load();resetAuto();totalMoves=0;status="Pret";continue;
                }
                if(key==ALLEGRO_KEY_D){pruning=static_cast<Pruning>((static_cast<int>(pruning)+1)%3);continue;}
                int dir=-1;
                if(key==ALLEGRO_KEY_UP) dir=TOP;
                if(key==ALLEGRO_KEY_DOWN) dir=BOTTOM;
                if(key==ALLEGRO_KEY_LEFT) dir=LEFT;
                if(key==ALLEGRO_KEY_RIGHT) dir=RIGHT;
                if(dir>=0){resetAuto();if(maze.updatePlayer(dir)) ++totalMoves;status="Mode manuel";continue;}
                if(key>=ALLEGRO_KEY_1&&key<=ALLEGRO_KEY_5) {
                    int a=key-ALLEGRO_KEY_1;
                    resetAuto();autoSession=true;algorithm=names[a];status="Recherche en cours...";
                    render();
                    Result r=Solver::solve(maze.board(),maze.state(),static_cast<Algorithm>(a),pruning);
                    std::ostringstream s;s<<r.explored<<" noeuds explores | "<<std::fixed<<std::setprecision(3)<<r.seconds<<" s | "<<r.pruned<<" etats filtres";
                    details=s.str();status=statusFR(r.status);
                    std::cout<<algorithm<<" : "<<status<<" | "<<details;
                    if(r.status=="solved"){
                        hasSolution=true;plannedMoves=r.moves.size();playback=std::move(r.moves);nextMove=al_get_time();
                        status=plannedMoves?"Solution trouvee - lecture automatique":"Niveau deja resolu";
                        std::cout<<" | "<<plannedMoves<<" mouvements";
                    }
                    std::cout<<std::endl;
                }
            }
            if(!running) break;
            if(step<playback.size()&&al_get_time()>=nextMove){
                if(maze.updatePlayer(playback[step])){
                    ++step;++automaticMoves;++totalMoves;
                    if(step==playback.size()) status=maze.isSolution()?"Niveau resolu - lecture terminee":"Lecture terminee sans resolution";
                } else {
                    playback.clear();status="Lecture interrompue : mouvement invalide";
                }
                nextMove=al_get_time()+0.065;
            }
            render();
        }
        al_destroy_event_queue(events);
        return 0;
    } catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
}
