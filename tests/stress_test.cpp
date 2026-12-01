#include "../src/threadcompat.h"
#include "../src/editorcore.h"
#include "../src/synth.h"
#include <thread>
#include <iostream>
#include <atomic>
int main(){std::atomic<bool> ok=true;std::vector<soko::jthread> workers;for(int t=0;t<4;++t)workers.emplace_back([&,t]{for(int i=t;i<100;i+=4){Game g;g.load(levels[i]);for(char c:generatedLevels[i].solution){if(g.won())break;if(!g.move(c=='R'?1:c=='L'?-1:0,c=='D'?1:c=='U'?-1:0))ok=false;}if(!g.won())ok=false;g.load(levels[i%20]);auto a=solve(g,true),b=solve(g,false);if(a.status!=SolveResult::Solved||b.status!=SolveResult::Solved||a.path.size()!=b.path.size())ok=false;}});audio::Synth synth;soko::jthread control([&]{for(int i=0;i<2000;++i){synth.select(i%8);synth.play(audio::Effect(i%8));synth.musicVolume=i%101;}});soko::jthread render([&]{std::array<int16_t,256> samples;for(int i=0;i<2000;++i)synth.render(samples.data(),samples.size());});workers.clear();control.join();render.join();std::cout<<"Concurrent solver and audio stress: "<<(ok?"PASS":"FAIL")<<'\n';return ok?0:1;}
