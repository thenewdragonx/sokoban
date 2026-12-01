#pragma once
#include "threadcompat.h"

#include "game.h"
#include <queue>

#include <map>
#include <optional>
#include <cstdlib>
#include <algorithm>
#include <memory_resource>
#include <array>
#include <limits>
inline std::set<Game::P> reverseReachable(const Game& g){std::set<Game::P> reachable=g.goals;std::queue<Game::P> reverse;for(auto p:g.goals)reverse.push(p);while(!reverse.empty()){auto [x,y]=reverse.front();reverse.pop();for(auto [dx,dy]:{Game::P{1,0},{-1,0},{0,1},{0,-1}}){Game::P a{x-dx,y-dy},b{x-2*dx,y-2*dy};if(!g.wall(a)&&!g.wall(b)&&reachable.insert(a).second)reverse.push(a);}}return reachable;}
inline bool deadlock(const Game& g,const std::set<Game::P>& reachable){for(auto p:g.state.boxes)if(!reachable.contains(p))return true;for(auto [x,y]:g.state.boxes){if(g.goals.contains({x,y}))continue;if((g.wall({x-1,y})||g.wall({x+1,y}))&&(g.wall({x,y-1})||g.wall({x,y+1})))return true;for(int dx:{-1,0})for(int dy:{-1,0}){bool full=true,bad=false;for(int i=0;i<2;++i)for(int j=0;j<2;++j){Game::P p{x+dx+i,y+dy+j};bool b=g.state.boxes.contains(p);full &= b||g.wall(p);bad |= b&&!g.goals.contains(p);}if(full&&bad)return true;}}return false;}
inline bool deadlock(const Game& g){return deadlock(g,reverseReachable(g));}
struct SolveResult {enum Status{Solved,Impossible,Limit,Cancelled} status;std::string path;};
class SearchBudget : public std::pmr::memory_resource {
 size_t remaining;
 void* do_allocate(size_t n,size_t a) override {if(n>remaining)throw std::bad_alloc();auto p=std::pmr::new_delete_resource()->allocate(n,a);remaining-=n;return p;}
 void do_deallocate(void* p,size_t n,size_t a) override {std::pmr::new_delete_resource()->deallocate(p,n,a);remaining+=n;}
 bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override {return this==&other;}
public: explicit SearchBudget(size_t bytes):remaining(bytes){}
};
// Compact keys use sorted box coordinates, without copying Game history or tree nodes.
inline SolveResult solve(const Game& g,bool astar=true,size_t limit=100000,soko::stop_token stop={},size_t maxBytes=64*1024*1024){try{
 using P=Game::P;using Key=std::pair<P,std::pmr::vector<P>>;
 struct Node{const Key* key;size_t parent,depth;char move;};
 struct Entry{size_t priority,index;bool operator<(const Entry& o)const{return priority>o.priority||(priority==o.priority&&index>o.index);}};
 if(stop.stop_requested())return {SolveResult::Cancelled,{}};
 SearchBudget budget(maxBytes);
 std::pmr::map<Key,size_t> seen(&budget);std::pmr::vector<Node> nodes(&budget);
 std::priority_queue<Entry,std::pmr::vector<Entry>> q{std::less<Entry>{},std::pmr::vector<Entry>(&budget)};
 auto h=[&](const auto& boxes){size_t sum=0;if(astar)for(auto [x,y]:boxes){int best=100000;for(auto [a,b]:g.goals)best=std::min(best,std::abs(x-a)+std::abs(y-b));sum+=best;}return sum;};
 auto reachable=reverseReachable(g);
 auto initial=seen.emplace(Key{g.state.player,std::pmr::vector<P>(g.state.boxes.begin(),g.state.boxes.end(),&budget)},0).first;
 nodes.push_back({&initial->first,0,0,0});q.push({h(initial->first.second),0});
 size_t expanded=0;while(!q.empty()){
 if(stop.stop_requested())return {SolveResult::Cancelled,{}};
 auto id=q.top().index;q.pop();auto n=nodes[id];const auto& [player,boxes]=*n.key;
 if(seen.find(*n.key)->second!=id)continue;
 if(std::equal(boxes.begin(),boxes.end(),g.goals.begin(),g.goals.end())){std::string path;while(id){path+=nodes[id].move;id=nodes[id].parent;}std::reverse(path.begin(),path.end());return {SolveResult::Solved,path};}
 if(expanded++>=limit)return {SolveResult::Limit,{}};
 int i=0;for(auto [dx,dy]:{P{1,0},{-1,0},{0,1},{0,-1}}){char c="RLDU"[i++];P a{player.first+dx,player.second+dy},b{a.first+dx,a.second+dy};if(g.wall(a))continue;auto pos=std::lower_bound(boxes.begin(),boxes.end(),a);bool push=pos!=boxes.end()&&*pos==a;if(push&&(g.wall(b)||std::binary_search(boxes.begin(),boxes.end(),b)||!reachable.contains(b)))continue;
 Key k{a,std::pmr::vector<P>(boxes,&budget)};if(push){k.second[size_t(pos-boxes.begin())]=b;std::sort(k.second.begin(),k.second.end());bool bad=false;for(int x:{-1,0})for(int y:{-1,0}){bool full=true,off=false;for(int u=0;u<2;++u)for(int v=0;v<2;++v){P p{b.first+x+u,b.second+y+v};bool box=std::binary_search(k.second.begin(),k.second.end(),p);full &= box||g.wall(p);off |= box&&!g.goals.contains(p);}bad |= full&&off;}if(bad)continue;}
 auto len=n.depth+1;auto it=seen.find(k);if(it!=seen.end()&&nodes[it->second].depth<=len)continue;auto next=nodes.size();if(it==seen.end())it=seen.emplace(std::move(k),next).first;else it->second=next;nodes.push_back({&it->first,id,len,c});q.push({len+h(it->first.second),next});
 }}return {SolveResult::Impossible,{}};
 }catch(const std::bad_alloc&){return {SolveResult::Limit,{}};}
}
