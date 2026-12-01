#pragma once
#include "threadcompat.h"

#include "solver.h"
#include <sstream>
#include <tuple>
#include <cstdint>
#include <memory_resource>
#include <array>
#include <deque>
inline Game parseXsb(const std::string& text){if(text.size()>65536)throw std::invalid_argument("Too large");std::istringstream in(text);std::vector<std::string> rows;std::string r;while(std::getline(in,r)){if(!r.empty()&&r.back()=='\r')r.pop_back();if(r.empty()||r.size()>40||rows.size()>=40||r.find_first_not_of("# @$.*+")!=std::string::npos)throw std::invalid_argument("Invalid row");rows.push_back(r);}if(rows.size()<3)throw std::invalid_argument("Too small");size_t w=rows.front().size();for(size_t y=0;y<rows.size();++y){auto& a=rows[y];if(a.size()!=w||a.front()!='#'||a.back()!='#'||((y==0||y+1==rows.size())&&a.find_first_not_of('#')!=std::string::npos))throw std::invalid_argument("Closed rectangular warehouse required");}Game g;g.load(rows);return g;}
inline std::string exportXsb(const Game& g){std::string out;for(int y=0;y<int(g.map.size());++y){for(int x=0;x<int(g.map[y].size());++x){Game::P p{x,y};bool goal=g.goals.contains(p);out+=g.wall(p)?'#':g.state.player==p?(goal?'+':'@'):g.state.boxes.contains(p)?(goal?'*':'$'):goal?'.':' ';}out+='\n';}return out;}
// A reverse pull is the inverse of a legal forward push. Keep the inverse route.
inline GeneratedLevel mazeLevel(unsigned seed){std::mt19937 rng(seed);Game g;g.load({"###########","#    #    #","#  *   *  #","#         #","# #  @  # #","#         #","#  *   *  #","#    #    #","###########"});// Random interior walls preserve the reverse construction guarantee.
for(int i=0;i<8;++i){int x=1+rng()%9,y=1+rng()%7;Game::P p{x,y};if(!g.wall(p)&&p!=g.state.player&&!g.goals.contains(p))g.map[y][x]='#';}std::string route;for(int i=0;i<260;++i){int d=rng()%4;int dx[]={1,-1,0,0},dy[]={0,0,1,-1};auto [x,y]=g.state.player;Game::P next{x+dx[d],y+dy[d]},behind{x-dx[d],y-dy[d]};if(g.wall(next)||g.state.boxes.contains(next))continue;if(g.state.boxes.contains(behind)&&rng()%3!=0){g.state.boxes.erase(behind);g.state.boxes.insert({x,y});}g.state.player=next;route.insert(route.begin(),"LRUD"[d]);} // walking back can encounter a box only where a reverse pull occurred
 auto text=exportXsb(g);std::istringstream in(text);GeneratedLevel l{{},route,4};std::string row;while(std::getline(in,row))l.rows.push_back(row);return l;}

// Collections: blank lines separate closed rectangular XSB boards.
inline std::vector<Game> parseXsbCollection(const std::string& text){
 if(text.size()>1048576)throw std::invalid_argument("Collection too large");
 std::vector<Game> games;std::istringstream in(text);std::string row,block;
 auto flush=[&]{if(!block.empty()){if(games.size()>=500)throw std::invalid_argument("Too many levels");games.push_back(parseXsb(block));block.clear();}};
 while(std::getline(in,row)){if(!row.empty()&&row.back()=='\r')row.pop_back();if(row.find_first_not_of(" \t")==std::string::npos)flush();else if(row.front()==';'){flush();}else block+=row+'\n';}flush();if(games.empty())throw std::invalid_argument("Empty collection");return games;
}

// Select a nontrivial reverse-generated board by displaced boxes and route length.
inline GeneratedLevel complexLevel(unsigned seed){GeneratedLevel best;int score=-1;for(unsigned i=0;i<32;++i){auto l=mazeLevel(seed+i*7919u);Game g;g.load(l.rows);int displaced=0;for(auto b:g.state.boxes)displaced+=!g.goals.contains(b);if(g.won())continue;int value=displaced*100+int(l.solution.size());if(value>score){score=value;best=std::move(l);}}if(score<0)throw std::runtime_error("Generation failed");return best;}

// Certified expert candidate: exact shortest route, not reverse-walk length.
inline GeneratedLevel expertLevel(unsigned seed, size_t minimum=30, soko::stop_token stop={}){
 for(unsigned i=0;i<64;++i){if(stop.stop_requested())throw std::runtime_error("Cancelled");auto l=complexLevel(seed+i*104729u);Game g;g.load(l.rows);auto r=solve(g,true,30000,stop);if(r.status!=SolveResult::Solved||r.path.size()<minimum)continue;
 // Require a box to be pushed in two axes and a switch back to a previously pushed box.
 std::map<Game::P,int> ids;int n=0;for(auto b:g.state.boxes)ids[b]=n++;std::vector<int> axes(n);std::set<int> finished;int last=-1;bool revisit=false;
 for(char c:r.path){int dx=c=='R'?1:c=='L'?-1:0,dy=c=='D'?1:c=='U'?-1:0;auto [x,y]=g.state.player;Game::P a{x+dx,y+dy},b{x+2*dx,y+2*dy};if(ids.contains(a)){int id=ids.at(a);ids.erase(a);ids[b]=id;axes[id]|=dx?1:2;if(id!=last){if(last>=0)finished.insert(last);revisit|=finished.contains(id);last=id;}}if(!g.move(dx,dy,true,false))throw std::logic_error("Invalid solver route");}
 if(g.won()&&revisit&&std::find(axes.begin(),axes.end(),3)!=axes.end()){l.solution=std::move(r.path);return l;}}
 throw std::runtime_error("Expert generation budget exhausted; try another seed");
}

// Exhaustive search restricted to pushing each physical box in one contiguous phase.
// Impossible proves that every solution must revisit a previously pushed box.
// Budget for persistent search allocations; temporary flood-fill storage is separate.
inline SolveResult::Status singlePhaseStatus(Game g,size_t limit=200000,soko::stop_token stop={},size_t maxStored=200000,size_t maxBytes=64*1024*1024,uint64_t restricted=~uint64_t{0}){try{
 using P=Game::P; using Key=std::tuple<P,std::pmr::vector<P>,int,uint64_t>;
 if(g.state.boxes.size()>64||maxStored==0)return SolveResult::Limit;
 const P dirs[]={{1,0},{-1,0},{0,1},{0,-1}};
 auto region=[&](P start,const std::set<P>& boxes){std::set<P> cells{start};std::queue<P> q;q.push(start);while(!q.empty()){auto p=q.front();q.pop();for(auto d:dirs){P n{p.first+d.first,p.second+d.second};if(!g.wall(n)&&!boxes.contains(n)&&cells.insert(n).second)q.push(n);}}return cells;};
 if(stop.stop_requested())return SolveResult::Cancelled;
 SearchBudget budget(maxBytes);
 std::pmr::vector<P> boxes(g.state.boxes.begin(),g.state.boxes.end(),&budget);
 std::queue<const Key*,std::pmr::deque<const Key*>> q{std::pmr::deque<const Key*>{&budget}};std::pmr::set<Key> seen{&budget};Key initial{*region(g.state.player,g.state.boxes).begin(),std::move(boxes),-1,0};q.push(&*seen.insert(std::move(initial)).first);
 auto reachable=reverseReachable(g);size_t expanded=0;
 while(!q.empty()){
 if(stop.stop_requested())return SolveResult::Cancelled;
 const auto& [player,positions,last,closed]=*q.front();q.pop();g.state.boxes={positions.begin(),positions.end()};
 if(g.won())return SolveResult::Solved;
 if(expanded++>=limit)return SolveResult::Limit;
 auto occupied=g.state.boxes;auto cells=region(player,occupied);
 for(size_t id=0;id<positions.size();++id){if(closed & (uint64_t{1}<<id))continue;auto b=positions[id];for(auto d:dirs){P stand{b.first-d.first,b.second-d.second},dest{b.first+d.first,b.second+d.second};if(!cells.contains(stand)||g.wall(dest)||occupied.contains(dest))continue;
 std::pmr::vector<P> next(positions,&budget);next[id]=dest;auto done=closed;if(last>=0&&last!=int(id))done |= (uint64_t{1}<<last)&restricted;
 g.state.boxes=occupied;g.state.boxes.erase(b);g.state.boxes.insert(dest);if(deadlock(g,reachable))continue;
 Key k{*region(b,g.state.boxes).begin(),std::move(next),(restricted & (uint64_t{1}<<id))?int(id):-1,std::move(done)};if(!seen.contains(k)){if(seen.size()>=maxStored)return SolveResult::Limit; q.push(&*seen.insert(std::move(k)).first);}
 }} }return SolveResult::Impossible;
 }catch(const std::bad_alloc&){return SolveResult::Limit;}
}
// A verified seed template, diversified by reflections. Recheck every result.
inline GeneratedLevel certifiedLevel(unsigned seed,soko::stop_token stop={}){
 if(stop.stop_requested())throw std::runtime_error("Cancelled");
 GeneratedLevel l{{"########","#  #   #","#    # #","# $  @ #","# ## #$#","# .   .#","########"},"",2};
 if(seed&1)for(auto& row:l.rows)std::reverse(row.begin(),row.end());
 if(seed&2)std::reverse(l.rows.begin(),l.rows.end());
 Game g;g.load(l.rows);auto r=solve(g,true,150000,stop);
 if(r.status!=SolveResult::Solved||r.path.size()<30||singlePhaseStatus(g,100000,stop)!=SolveResult::Impossible)throw std::runtime_error("Certification failed or cancelled");
 l.solution=std::move(r.path);return l;
}

// Vary geometry; extra boxes start off goals in accessible lanes.
// Certification proves at least one repeated box phase, not dependence of every box.
inline GeneratedLevel certifiedVariant(unsigned seed,int count,soko::stop_token stop={}){
 if(count<2||count>6)throw std::invalid_argument("Box count must be 2..6");
 auto base=certifiedLevel(0,stop);std::mt19937 rng(seed);
 for(int attempt=0;attempt<32;++attempt){
  if(stop.stop_requested())throw std::runtime_error("Cancelled");
  auto l=base; l.category=count; Game g;g.load(l.rows);
  // Preserve the certified core while varying interior geometry.
  // No claim of all-box dependence.
  if(count>2){
   // Extend the warehouse with accessible lanes, not sealed solved cells.
   for(size_t y=0;y<l.rows.size();++y){auto& row=l.rows[y];if(y==0||y+1==l.rows.size())row+=std::string(count,'#');else {if(y==3)row.back()=' ';row+=std::string(count-1,' ');row+='#';}}
   for(int i=0;i<count-2;++i){l.rows[4][8+i]='$';l.rows[5][8+i]='.';}
  }
  // Change a non-occupied floor into a wall, or a wall into floor, then re-certify.
  int y=1+rng()%5,x=1+rng()%6;char& c=l.rows[y][x];if(c==' '||c=='#')c=c==' '?'#':' ';else continue;
  g.load(l.rows);if(std::any_of(g.state.boxes.begin(),g.state.boxes.end(),[&](auto b){return g.goals.contains(b);}))continue;auto r=solve(g,true,150000,stop);
  if(r.status==SolveResult::Solved&&r.path.size()>=30&&singlePhaseStatus(g,100000,stop,100000)==SolveResult::Impossible){l.solution=std::move(r.path);return l;}
 }
 throw std::runtime_error("No certified variant within budget");
}

// Every box must be revisited individually: restricting just that box must exhaust search.
inline SolveResult::Status allBoxPhaseStatus(const Game& g,size_t limit=200000,soko::stop_token stop={},size_t bytes=64*1024*1024){
 if(g.state.boxes.size()>64)return SolveResult::Limit;
 for(size_t i=0;i<g.state.boxes.size();++i){auto r=singlePhaseStatus(g,limit,stop,limit,bytes,uint64_t{1}<<i);if(r!=SolveResult::Impossible)return r;}return SolveResult::Impossible;
}
