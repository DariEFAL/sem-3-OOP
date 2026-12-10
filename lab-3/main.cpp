#include "book_set.h"
#include <iostream>
#include <stdexcept>
#include <utility>

int main() {
    BookSet empty_set;
    std::cout << "empty: " << empty_set << ", size=" << empty_set.size()
              << ", empty=" << empty_set.empty() << '\n';
    std::cout << "remove from empty: " << empty_set.remove(Book("Dune", 1965)) << '\n';
    std::cout << "contains in empty: " << empty_set.contains(Book("Dune", 1965)) << '\n';

    BookSet a;
    std::cout << "add Solaris: " << a.add(Book("Solaris", 1961)) << '\n';
    std::cout << "add Dune 1965: " << a.add(Book("Dune", 1965)) << '\n';
    std::cout << "add Dune 1999: " << a.add(Book("Dune", 1999)) << '\n';
    std::cout << "add nullptr: " << a.add(Book(nullptr, -5)) << '\n';
    std::cout << "add empty title: " << a.add(Book("", 2020)) << '\n';

    BookSet b;
    (b += Book("Dune", 0)) += Book("Foundation", 1951);
    b -= Book("NoSuchBook", 1234);

    std::cout << "A: " << a << '\n';
    std::cout << "B: " << b << '\n';
    std::cout << "A | B: " << (a | b) << '\n';
    std::cout << "A & B: " << (a & b) << '\n';
    std::cout << "A - B: " << (a - b) << '\n';
    std::cout << "A - A: " << (a - a) << '\n';
    std::cout << "A | empty: " << (a | empty_set) << '\n';
    std::cout << "A & empty: " << (a & empty_set) << '\n';

    BookSet copy_a(a);
    copy_a = copy_a;
    copy_a.remove(Book("Solaris", 0));
    std::cout << "copy_a == a: " << (copy_a == a) << ", !=: " << (copy_a != a) << '\n';

    Book target("Dune", 0);
    std::cout << "has Dune: " << a(target) << ", contains: " << a.contains(target) << '\n';
    std::cout << "first: " << a[0] << '\n';

    BookSet moved_empty(std::move(empty_set));
    std::cout << "moved_empty size: " << moved_empty.size() << '\n';

    BookSet c(std::move(b));
    std::cout << "C: " << c << ", B size: " << b.size() << ", B: " << b << '\n';
    std::cout << "add into moved-from B: " << b.add(Book("Hyperion", 1989)) << ", B: " << b << '\n';

    BookSet& self_ref = c;
    c = std::move(self_ref);
    std::cout << "C after self-move: " << c << '\n';

    try {
        std::cout << a[a.size()] << '\n';
    } catch (const std::out_of_range& e) {
        std::cout << "error at size(): " << e.what() << '\n';
    }

    try {
        std::cout << a[static_cast<std::size_t>(-1)] << '\n';
    } catch (const std::out_of_range& e) {
        std::cout << "error at -1: " << e.what() << '\n';
    }

    return 0;
}
