#include "../src/editorcore.h"
#include <cassert>
#include <iostream>
int main(){for(int n=2;n<=4;++n){auto l=certifiedVariant(0,n);Game g;g.load(l.rows);assert(g.state.boxes.size()==size_t(n));for(auto b:g.state.boxes)assert(!g.goals.contains(b));assert(singlePhaseStatus(g,100000,{},1)==SolveResult::Limit);assert(singlePhaseStatus(g,100000,{},100000,1)==SolveResult::Limit);assert(singlePhaseStatus(g)==SolveResult::Impossible);for(char c:l.solution)assert(g.move(c=='R'?1:c=='L'?-1:0,c=='D'?1:c=='U'?-1:0));assert(g.won());std::cout<<n<<" active boxes: "<<l.solution.size()<<" moves\n";} }
