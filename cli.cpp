#include "Solver.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#include <psapi.h>
#else
#include <sys/resource.h>
#endif
static double peakMemory() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS info{}; info.cb=sizeof(info);
    return GetProcessMemoryInfo(GetCurrentProcess(),&info,sizeof(info)) ? info.PeakWorkingSetSize/1048576.0 : -1;
#else
#ifdef __linux__
    // VmHWM mesure le pic du processus apres exec, sans celui du parent Python.
    std::ifstream proc("/proc/self/status"); std::string line;
    while(std::getline(proc,line)) if(line.compare(0,6,"VmHWM:")==0) {
        std::istringstream in(line.substr(6)); double kib=0; if(in>>kib) return kib/1024.0;
    }
#endif
    struct rusage info{};getrusage(RUSAGE_SELF,&info);
#ifdef __APPLE__
    return info.ru_maxrss/1048576.0;
#else
    return info.ru_maxrss/1024.0;
#endif
#endif
}
int main(int argc,char** argv){
    try {
        if(argc<4){std::cerr<<"Usage: sokoban_cli niveau algo mode [limite_noeuds] [secondes]\n";return 1;}
        Board b(argv[1]);auto r=Solver::solve(b,b.initial(),parseAlgorithm(argv[2]),parsePruning(argv[3]),argc>4?std::stoull(argv[4]):150000,argc>5?std::stod(argv[5]):5.0);
        State s=b.initial(),n;bool valid=true;
        for(char d:r.moves){if(!b.move(s,d,n)){valid=false;break;}s=std::move(n);}
        if(r.status=="solved"&&(!valid||!b.solved(s))) throw std::runtime_error("Solution invalide");
        std::cout<<r.status<<','<<std::fixed<<std::setprecision(6)<<r.seconds<<','<<std::setprecision(3)<<peakMemory()<<','<<r.explored<<','<<r.generated<<','<<r.pruned<<','<<r.peakFrontier<<',';
        if(r.status=="solved") std::cout<<r.moves.size();
        std::cout<<',';for(char d:r.moves) std::cout<<"HBGD"[(int)d];std::cout<<'\n';
        return 0;
    } catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 2;}
}
