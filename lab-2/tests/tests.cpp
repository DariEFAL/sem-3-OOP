#include "myString.h"
#include <gtest/gtest.h>
#include <sstream>
#include <utility>

TEST(StringTest, DefaultConstructor) {
    String s;
    EXPECT_EQ(s.size(), 0u);
    EXPECT_GE(s.capacity(), 1u);
    EXPECT_TRUE(s.empty());
    EXPECT_STREQ(s.c_str(), "");
}

TEST(StringTest, CStringAndNullptr) {
    String a("Hello");
    EXPECT_EQ(a.size(), 5u);
    EXPECT_STREQ(a.c_str(), "Hello");

    String b(nullptr);
    EXPECT_EQ(b.size(), 0u);
    EXPECT_GE(b.capacity(), 1u);
    EXPECT_STREQ(b.c_str(), "");
}

TEST(StringTest, DeepCopyIndependence) {
    String a("cat");
    String b(a);
    b.push_back('s');
    EXPECT_STREQ(a.c_str(), "cat");
    EXPECT_STREQ(b.c_str(), "cats");
}

TEST(StringTest, MoveConstructorLeavesEmptySource) {
    String a("hello");
    String b(std::move(a));
    EXPECT_STREQ(b.c_str(), "hello");
    EXPECT_EQ(a.size(), 0u);
    EXPECT_STREQ(a.c_str(), "");
}

TEST(StringTest, CopyAssignmentAndSelfAssignment) {
    String a("one");
    String b("two");
    a = b;
    EXPECT_STREQ(a.c_str(), "two");

    String& ref = a;
    a = ref;
    EXPECT_STREQ(a.c_str(), "two");
}

TEST(StringTest, MoveAssignmentAndSelfMove) {
    String a("first");
    String b("second");
    a = std::move(b);
    EXPECT_STREQ(a.c_str(), "second");
    EXPECT_EQ(b.size(), 0u);

    String&& rref = std::move(a);
    a = std::move(rref);
    EXPECT_STREQ(a.c_str(), "second");
}

TEST(StringTest, PushBackDoublesCapacity) {
    String s;
    EXPECT_EQ(s.capacity(), 1u);
    s.push_back('a');
    EXPECT_EQ(s.capacity(), 1u);
    s.push_back('b');
    EXPECT_EQ(s.capacity(), 2u);
    s.push_back('c');
    EXPECT_EQ(s.capacity(), 4u);
    EXPECT_STREQ(s.c_str(), "abc");
}

TEST(StringTest, AppendNormalEmptyAndSelf) {
    String s("Hi");
    s.append("");
    EXPECT_STREQ(s.c_str(), "Hi");

    s.append("!");
    EXPECT_STREQ(s.c_str(), "Hi!");

    s.append(s);
    EXPECT_STREQ(s.c_str(), "Hi!Hi!");
}

TEST(StringTest, FindSubstring) {
    String s("Hello, World!");
    EXPECT_EQ(s.find("World"), 7u);
    EXPECT_EQ(s.find(""), 0u);
    EXPECT_EQ(s.find("xyz"), String::npos);
    EXPECT_EQ(s.find("Hello, World! extra"), String::npos);
}

TEST(StringTest, PrintOutputsContent) {
    String s("abc");
    std::ostringstream out;
    s.print(out);
    EXPECT_EQ(out.str(), "abc");
}

TEST(StringTest, RemoveCharMatchesVariant) {
    String a("banana");
    String b = a.remove_char('a');
    EXPECT_STREQ(b.c_str(), "bnn");
    EXPECT_STREQ(a.c_str(), "banana");

    String c("abc");
    EXPECT_STREQ(c.remove_char('x').c_str(), "abc");
}

TEST(StringTest, RemoveCharEdgeCases) {
    String empty;
    EXPECT_STREQ(empty.remove_char('a').c_str(), "");

    String same("aaa");
    String cleared = same.remove_char('a');
    EXPECT_EQ(cleared.size(), 0u);
    EXPECT_STREQ(cleared.c_str(), "");
}
