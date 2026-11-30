#pragma once
#include <vector>
#include <string>
#include <random>
#include <set>
struct GeneratedLevel { std::vector<std::string> rows; std::string solution; int category; };
inline GeneratedLevel generateLevel(int category, unsigned seed) {
 std::mt19937 rng(seed); int n=category+1,w=10+category,h=2*n+3;
 GeneratedLevel l{std::vector<std::string>(h,std::string(w,' ')),{},category};
 auto &a=l.rows; for(int y=0;y<h;++y)for(int x=0;x<w;++x)if(!x||!y||x==w-1||y==h-1)a[y][x]='#';
 // Independent horizontal pushing lanes connected by a central walking corridor.
 a[1][1]='@'; int py=1,px=1;
 for(int i=0;i<n;++i){int y=2*i+2,b=2+int(rng()%2),goal=b+2+int(rng()%(w-b-3));a[y][b]='$';a[y][goal]='.';
 while(py<y){l.solution+='D';++py;}while(px<b-1){l.solution+='R';++px;}while(px<goal-1){l.solution+='R';++px;}while(px>1){l.solution+='L';--px;}
 // Decorations outside the guaranteed walking and pushing path.
 for(int x=2;x<w-1;++x)if(rng()%4==0)a[y+1][x]='#';
 }
 return l;
}
inline const auto generatedLevels=[] {std::vector<GeneratedLevel> out;std::set<std::vector<std::string>> seen;for(int c=0;c<5;++c)for(unsigned s=1;out.size()<size_t((c+1)*20);++s){auto l=generateLevel(c,12345+c*10000+s);if(seen.insert(l.rows).second)out.push_back(std::move(l));}return out;}();
