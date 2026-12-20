#include <iostream>
using std::cout;

int main() {
    int a = 10;
    int *p = &a;
    *p = 20;
    a = a + *p;

    cout << a << " " << *p;
    return 0;
}