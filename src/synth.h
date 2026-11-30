#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>
#include <atomic>
#include <mutex>
#include <vector>
namespace audio {
enum class Effect { Step, Push, Block, Goal, Win, Click, Undo, Restart };
class Synth {
 struct Voice {Effect effect; int age=0;};
 std::mutex lock; std::vector<Voice> voices;
 int theme=0, target=0; double fade=1; uint64_t frame=0;
 static constexpr int tunes[8][16]={{60,64,67,72,67,64,62,67,59,62,67,71,69,67,64,62},{62,65,69,74,72,69,65,67,60,64,67,72,69,67,65,64},{72,76,79,83,81,79,76,74,71,74,78,81,79,76,74,71},{57,60,64,69,72,69,64,60,55,59,62,67,71,67,62,59},{65,69,72,77,74,72,69,67,63,67,70,75,72,70,67,65},{55,62,67,70,69,67,62,58,53,60,65,69,67,65,60,57},{60,63,67,70,74,70,67,63,58,62,65,69,72,69,65,62},{64,71,76,80,78,76,71,69,62,69,74,78,76,74,69,66}};
 static double tone(double hz,double t){return std::sin(2*std::numbers::pi*hz*t);}
 static double hz(int n){return 440*std::exp2((n-69)/12.0);}
 static double env(double t,double d){return std::max(0.0,std::min({t/.012,(d-t)/.06,1.0}));}
 double music(int k,uint64_t f) const {double beat=rate*(.28+.035*k);auto n=uint64_t(f/beat);double t=(f-n*beat)/rate,d=beat/rate;int note=tunes[k][n%16];double a=hz(note);return env(t,d)*(.17*tone(a,t)+.045*tone(a*2,t)+.025*tone(a*3,t))+.09*env(t,d)*tone(hz(tunes[k][(n%16)/4*4]-12),t);}
 static double duration(Effect e){return e==Effect::Win?1.0:e==Effect::Goal?.35:e==Effect::Push?.20:.13;}
 double effect(Voice &v) const {double t=double(v.age++)/rate,d=duration(v.effect);int k=int(v.effect);double f[]={150,85,55,660,523,900,380,220};double a=f[k];if(v.effect==Effect::Win)a*=std::exp2((int(t*4)*4)/12.0);uint32_t z=uint32_t(v.age)*747796405u+2891336453u;z=(z^(z>>16))*2246822519u;double noise=double(z)/2147483648.0-1;return .35*env(t,d)*(tone(a*(1-.25*t/d),t)*.7+noise*(k<3?.3:.04));}
public:
 const int rate; std::atomic<int> musicVolume{55},effectsVolume{75};
 explicit Synth(int r=44100):rate(std::max(8000,r)){voices.reserve(32); }
 void select(int k){std::scoped_lock g(lock);target=std::clamp(k,0,7);}
 void play(Effect e){std::scoped_lock g(lock);if(voices.size()>=32)voices.erase(voices.begin());voices.push_back({e});}
 void render(int16_t* out,int count){std::scoped_lock g(lock);const double mv=std::clamp(musicVolume.load(),0,100)/100.,ev=std::clamp(effectsVolume.load(),0,100)/100.;for(int i=0;i<count;++i){if(theme!=target){fade=std::max(0.0,fade-1.0/(rate*.25));if(fade==0){theme=target;frame=0;}}else fade=std::min(1.0,fade+1.0/(rate*.25));double s=music(theme,frame++)*fade*mv;double fx=0;for(auto &v:voices)fx+=effect(v);std::erase_if(voices,[&](auto &v){return v.age>=duration(v.effect)*rate;});s+=fx*ev;out[i]=int16_t(std::clamp(s,-1.,1.)*32767);}}
};
}
