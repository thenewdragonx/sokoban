#include "../src/threadcompat.h"
#include "../src/editorcore.h"
#include <cassert>
int main(){Game g;g.load({"#######","#@ $. #","#######"});assert(solve(g,true,100,{},1).status==SolveResult::Limit);assert(solve(g,true,100,{},65536).status==SolveResult::Solved);assert(allBoxPhaseStatus(g)==SolveResult::Solved);soko::stop_source s;s.request_stop();assert(allBoxPhaseStatus(g,100,s.get_token())==SolveResult::Cancelled);auto l=certifiedLevel(0);g.load(l.rows);assert(allBoxPhaseStatus(g)==SolveResult::Solved);assert(singlePhaseStatus(g)==SolveResult::Impossible);}
