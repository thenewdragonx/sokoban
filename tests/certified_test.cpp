#include "../src/threadcompat.h"
#include "../src/editorcore.h"
#include <cassert>
#include <iostream>
int main(){Game g;g.load({"#######","#@ $. #","#######"});assert(singlePhaseStatus(g)==SolveResult::Solved);soko::stop_source stop;stop.request_stop();assert(singlePhaseStatus(g,100,stop.get_token())==SolveResult::Cancelled);assert(singlePhaseStatus(g,0)==SolveResult::Limit);try{expertLevel(42,30,stop.get_token());assert(false);}catch(const std::runtime_error&){} for(unsigned seed=0;seed<4;++seed){auto l=certifiedLevel(seed);g.load(l.rows);assert(l.solution.size()>=30);assert(singlePhaseStatus(g)==SolveResult::Impossible);for(char c:l.solution)assert(g.move(c=='R'?1:c=='L'?-1:0,c=='D'?1:c=='U'?-1:0));assert(g.won());std::cout<<"Certified variant "<<seed<<": "<<l.solution.size()<<" moves\n";} }
