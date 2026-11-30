#pragma once
#include <algorithm>
#include <cmath>
#include <utility>
inline std::pair<int,int> touchDirection(double x,double y,double threshold){if(std::max(std::abs(x),std::abs(y))<threshold)return {0,0};return std::abs(x)>std::abs(y)?std::pair{x>0?1:-1,0}:std::pair{0,y>0?1:-1};}
