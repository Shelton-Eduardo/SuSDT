#include <iostream>
#include "tm.hpp"

int main(){
    TM::Minutes<int> min{5};
    TM::Seconds<int> sec{120};
    std::cout << sec + min << std::endl;
    return 0;
}