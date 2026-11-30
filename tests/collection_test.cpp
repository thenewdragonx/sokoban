#include "../src/editorcore.h"
#include <stdexcept>
int main(){auto a=parseXsbCollection("; first\r\n#####\r\n#@$.#\r\n#####\r\n\r\n#####\n#.$@#\n#####\n");if(a.size()!=2)return 1;for(auto g:a)if(solve(g).status!=SolveResult::Solved)return 2;try{parseXsbCollection("#####\n#@$.#\n#####\n\ninvalid\n");return 3;}catch(const std::invalid_argument&){} }
