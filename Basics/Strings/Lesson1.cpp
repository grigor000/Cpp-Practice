#include <iostream>
#include <string>

int main() {
    std::string a = "Who Chatlax";
    a.replace(0, 3, "Misha");
    std::cout << a;
}