#ifndef CALLER
#define CALLER

#include <vector>

class MetaData{
private:
    std::vector<int> data = {};
public:
    void push(int x);
    void pop();
    void ls();
};

#endif