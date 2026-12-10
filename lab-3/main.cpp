#include "book_set.h"
#include <iostream>
#include <stdexcept>
#include <utility>

int main() {
    BookSet a;
    a.add(Book("Solaris", 1961));
    a.add(Book("Dune", 1965));
    a.add(Book("Dune", 1999));

    BookSet b;
    b += Book("Dune", 0);
    b += Book("Foundation", 1951);

    std::cout << "A: " << a << '\n';
    std::cout << "B: " << b << '\n';
    std::cout << "A | B: " << (a | b) << '\n';
    std::cout << "A & B: " << (a & b) << '\n';
    std::cout << "A - B: " << (a - b) << '\n';

    Book target("Dune", 0);
    std::cout << "has Dune: " << a(target) << '\n';
    std::cout << "first: " << a[0] << '\n';

    BookSet c(std::move(b));
    std::cout << "C: " << c << ", B size: " << b.size() << '\n';

    try {
        std::cout << a[10] << '\n';
    } catch (const std::out_of_range& e) {
        std::cout << "error: " << e.what() << '\n';
    }

    return 0;
}

