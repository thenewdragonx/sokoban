#include "../src/editorcore.h"
#include <cassert>
#include <iostream>
int main(){auto g=parseXsb("#####\n#@$.#\n#####\n");assert(exportXsb(g)=="#####\n#@$.#\n#####\n");assert(solve(g).status==SolveResult::Solved);try{parseXsb("#@x#\n");assert(false);}catch(const std::invalid_argument&){}for(unsigned i=0;i<100;++i){auto l=mazeLevel(i);Game a;a.load(l.rows);for(char c:l.solution){if(a.won())break;assert(a.move(c=='R'?1:c=='L'?-1:0,c=='D'?1:c=='U'?-1:0));}assert(a.won());}std::cout<<"100 reverse-generated solutions verified\n";}
