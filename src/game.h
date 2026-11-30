#pragma once
#include <vector>
#include <string>
#include <set>
#include <utility>
#include <stdexcept>
class Game {
public:
 using P=std::pair<int,int>;
 struct State { P player; std::set<P> boxes; int moves=0,pushes=0; };
 std::vector<std::string> map; std::set<P> goals; State state; std::vector<State> history, future;
 void load(std::vector<std::string> rows) { Game g; g.map=std::move(rows); int players=0; for(int y=0;y<int(g.map.size());++y) for(int x=0;x<int(g.map[y].size());++x){char &c=g.map[y][x]; P p{x,y}; if(c=='@'||c=='+'){g.state.player=p;++players;} if(c=='$'||c=='*')g.state.boxes.insert(p); if(c=='.'||c=='*'||c=='+')g.goals.insert(p); if(c!='#')c=' ';} if(players!=1||g.goals.empty()||g.goals.size()!=g.state.boxes.size())throw std::invalid_argument("Invalid level"); *this=std::move(g); }
 bool wall(P p) const {auto [x,y]=p;return y<0||y>=int(map.size())||x<0||x>=int(map[y].size())||map[y][x]=='#';}
 bool won() const {return !goals.empty()&&state.boxes==goals;}
 bool move(int dx,int dy,bool push=true,bool track=true){if(!((dx==0&&(dy==1||dy==-1))||(dy==0&&(dx==1||dx==-1)))||won())return false; auto [x,y]=state.player; P a{x+dx,y+dy},b{x+2*dx,y+2*dy}; if(wall(a))return false; bool box=state.boxes.contains(a); if(box&&(!push||wall(b)||state.boxes.contains(b)))return false; if(track){history.push_back(state); future.clear();} if(box){state.boxes.erase(a);state.boxes.insert(b);++state.pushes;}state.player=a;++state.moves;return true;}
 bool undo(){if(history.empty())return false;future.push_back(state);state=history.back();history.pop_back();return true;}
 bool redo(){if(future.empty())return false;history.push_back(state);state=future.back();future.pop_back();return true;}
};
#include "levels.h"
inline const auto levels=[] {std::vector<std::vector<std::string>> v;for(auto &l:generatedLevels)v.push_back(l.rows);return v;}();
