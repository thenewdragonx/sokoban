#include "../src/touchcore.h"
#include <cassert>
int main(){assert((touchDirection(1,2,18)==std::pair{0,0}));assert((touchDirection(40,2,18)==std::pair{1,0}));assert((touchDirection(-40,2,18)==std::pair{-1,0}));assert((touchDirection(2,-40,18)==std::pair{0,-1}));assert((touchDirection(2,40,18)==std::pair{0,1}));}
