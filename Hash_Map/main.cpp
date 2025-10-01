#include <iostream>
#include "Hash_map.hpp"

int main() {
    Hash_map<int, int> m;
    m.insert(1, 1);
    m.insert(2, 2);
    m.insert(3, 3);
    std::cout << m.search(1) << std::endl;
    std::cout << m.search(2) << std::endl;
    std::cout << m.search(3) << std::endl;
    std::cout << m[1] << std::endl;
    std::cout << m[2] << std::endl;
    std::cout << m[3] << std::endl;
    m.erase(1);
    m.erase(2);
    std::cout << m.search(2) << std::endl;
    std::cout << m.search(1) << std::endl;
    return 0;
}