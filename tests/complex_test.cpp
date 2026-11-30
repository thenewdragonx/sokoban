#include "../src/editorcore.h"
#include <cassert>
#include <iostream>
int main(){for(unsigned i=0;i<100;++i){auto l=complexLevel(i);Game g;g.load(l.rows);assert(!g.won());for(char c:l.solution){if(g.won())break;assert(g.move(c=='R'?1:c=='L'?-1:0,c=='D'?1:c=='U'?-1:0));}assert(g.won());}std::cout<<"100 selected reverse levels verified\n";}
