#include "../src/threadcompat.h"
#include "../src/session.h"
#include "../src/solver.h"
#include <iostream>
#define CHECK(x) if(!(x)){std::cerr<<__LINE__<<'\n';return 1;}
int main(){Game g;g.load({"#######","#     #","# @$ .#","#     #","#######"});CHECK(g.move(1,0));CHECK(g.undo());auto s=saveSession(g);Game b=g;CHECK(restoreSession(b,s));CHECK(b.redo());CHECK(b.state.pushes==1);CHECK(b.undo());CHECK(b.move(0,-1));CHECK(!b.redo());CHECK(!restoreSession(b,"bad"));soko::stop_source stop;stop.request_stop();CHECK(solve(g,true,1000,stop.get_token()).status==SolveResult::Cancelled);std::cout<<"session tests passed\n";}
