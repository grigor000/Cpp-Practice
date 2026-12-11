#include <iostream>
using namespace std;

void Calculate(int& a);
int main() {
    int a = 10;
    cout << a << "\n";
    Calculate(a);
    cout << a << "\n";
}
