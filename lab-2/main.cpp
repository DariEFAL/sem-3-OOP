#include "myString.h"
#include <iostream>
#include <utility>

int main() {
    String s1;
    String s2("Hello");
    String s3(s2);
    String s4(std::move(s3));

    s1 = s2;
    s1.append(", World!");
    s1.print(std::cout);
    std::cout << '\n';

    std::size_t pos = s1.find("World");
    std::cout << pos << '\n';

    String s5 = s1.remove_char('l');
    s5.print(std::cout);
    std::cout << '\n';
    return 0;
}
