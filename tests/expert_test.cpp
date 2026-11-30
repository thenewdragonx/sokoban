#include "../src/editorcore.h"
#include <cassert>
#include <iostream>
int main(){auto l=expertLevel(42);Game g;g.load(l.rows);assert(l.solution.size()>=30);for(char c:l.solution)assert(g.move(c=='R'?1:c=='L'?-1:0,c=='D'?1:c=='U'?-1:0));assert(g.won());std::cout<<"Expert shortest route: "<<l.solution.size()<<" moves\n";}
