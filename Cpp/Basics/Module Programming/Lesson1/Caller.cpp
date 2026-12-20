#include "Caller.h"
#include <vector>
#include <iostream>

void MetaData::push(int x){
    data.push_back(x);
}

void MetaData::pop(){
    data.pop_back();
}

void MetaData::ls() {
    for (const auto& i:   data) {
        std::cout << i << " ";
    }

    std::cout << "\n";
}