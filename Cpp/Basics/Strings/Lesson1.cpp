#include <iostream>
#include <string>

int main() {
    int a;
    if (!(std::cin >> a)){
        std::cout << "wrong";
    }

    std::cout << a;
}