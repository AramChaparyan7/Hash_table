#include <iostream>
#include "Hash_Set.hpp"

int main() {
    Hash_set<int> s;
    s.insert(1);
    s.insert(2);
    s.insert(3);
    std::cout << s.search(1) << std::endl;
    std::cout << s.search(2) << std::endl;
    std::cout << s.search(3) << std::endl;
    s.erase(1);
    s.erase(2);
    std::cout << s.search(2) << std::endl;
    std::cout << s.search(1) << std::endl;
    return 0;
}