#include <iostream>

int main() {
    std::string str = "Hello, World!";
    auto myStrLen = [](const std::string& str) {
        return str.length();
    };
    int len = myStrLen(str);
    std::cout << "Length of string: " << len << std::endl;
    return 0;
}