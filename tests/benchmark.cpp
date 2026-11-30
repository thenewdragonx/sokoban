#include "../src/solver.h"
#include <chrono>
#include <iostream>
int main(){for(bool a:{false,true}){auto t=std::chrono::steady_clock::now();size_t moves=0;for(int i=0;i<20;++i){Game g;g.load(levels[i]);auto r=solve(g,a);if(r.status!=SolveResult::Solved)return 1;moves+=r.path.size();}std::cout<<(a?"A*":"BFS")<<": 20 levels, "<<moves<<" moves, "<<std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count()<<" ms\n";}}
