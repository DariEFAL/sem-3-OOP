#include "book_set.h"
#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

TEST(BookSetTest, EmptySet) {
    BookSet s;
    EXPECT_EQ(s.size(), 0u);
    EXPECT_TRUE(s.empty());
    EXPECT_FALSE(s.contains(Book("Dune", 1965)));
}

TEST(BookSetTest, AddUniqueAndDuplicate) {
    BookSet s;
    EXPECT_TRUE(s.add(Book("Solaris", 1961)));
    EXPECT_TRUE(s.add(Book("Dune", 1965)));
    EXPECT_FALSE(s.add(Book("Dune", 1999)));
    EXPECT_EQ(s.size(), 2u);
    EXPECT_STREQ(s[0].title(), "Dune");
    EXPECT_STREQ(s[1].title(), "Solaris");
}

TEST(BookSetTest, RemoveExistingAndMissing) {
    BookSet s;
    s.add(Book("B", 2000));
    s.add(Book("A", 2001));
    s.add(Book("C", 2002));

    EXPECT_TRUE(s.remove(Book("B", 0)));
    EXPECT_FALSE(s.remove(Book("B", 0)));
    EXPECT_EQ(s.size(), 2u);
    EXPECT_STREQ(s[0].title(), "A");
    EXPECT_STREQ(s[1].title(), "C");
}

TEST(BookSetTest, ContainsAndCallOperatorMatch) {
    BookSet s;
    s += Book("Neuromancer", 1984);
    Book target("Neuromancer", 0);
    Book missing("Hyperion", 1989);

    EXPECT_EQ(s.contains(target), s(target));
    EXPECT_EQ(s.contains(missing), s(missing));
    EXPECT_TRUE(s(target));
    EXPECT_FALSE(s(missing));
}

TEST(BookSetTest, CopyIsIndependent) {
    BookSet a;
    a.add(Book("Dune", 1965));
    BookSet b(a);
    b.add(Book("Foundation", 1951));

    EXPECT_EQ(a.size(), 1u);
    EXPECT_EQ(b.size(), 2u);
    EXPECT_FALSE(a.contains(Book("Foundation", 0)));
}

TEST(BookSetTest, MoveLeavesEmptySource) {
    BookSet a;
    a.add(Book("Dune", 1965));
    BookSet b(std::move(a));

    EXPECT_EQ(b.size(), 1u);
    EXPECT_EQ(a.size(), 0u);
    EXPECT_TRUE(a.empty());
}

TEST(BookSetTest, UnionIntersectionDifference) {
    BookSet a;
    a.add(Book("A", 1));
    a.add(Book("B", 2));

    BookSet b;
    b.add(Book("B", 20));
    b.add(Book("C", 3));

    BookSet u = a | b;
    BookSet inter = a & b;
    BookSet diff = a - b;

    EXPECT_EQ(u.size(), 3u);
    EXPECT_TRUE(u.contains(Book("A", 0)));
    EXPECT_TRUE(u.contains(Book("B", 0)));
    EXPECT_TRUE(u.contains(Book("C", 0)));

    EXPECT_EQ(inter.size(), 1u);
    EXPECT_TRUE(inter.contains(Book("B", 0)));

    EXPECT_EQ(diff.size(), 1u);
    EXPECT_TRUE(diff.contains(Book("A", 0)));
}

TEST(BookSetTest, EqualityAndInequality) {
    BookSet a;
    a.add(Book("B", 2));
    a.add(Book("A", 1));

    BookSet b;
    b.add(Book("A", 10));
    b.add(Book("B", 20));

    BookSet c;
    c.add(Book("A", 1));

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a != c);
}

TEST(BookSetTest, StreamOutputAndBoundsCheck) {
    BookSet s;
    s.add(Book("B", 2));
    s.add(Book("A", 1));

    std::ostringstream out;
    out << s;
    EXPECT_EQ(out.str(), "{(A, 1), (B, 2)}");
    EXPECT_THROW(static_cast<void>(s[2]), std::out_of_range);
}

TEST(BookSetTest, StressInsertThousand) {
    BookSet s;
    for (int i = 999; i >= 0; --i) {
        std::string title = "Book_" + std::to_string(i);
        EXPECT_TRUE(s.add(Book(title.c_str(), 1900 + (i % 100))));
    }
    EXPECT_EQ(s.size(), 1000u);
    EXPECT_FALSE(s.add(Book("Book_500", 2020)));
    for (std::size_t i = 1; i < s.size(); ++i) {
        EXPECT_TRUE(s[i - 1] < s[i]);
    }
}
