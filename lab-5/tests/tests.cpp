#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <utility>
#include "Criterion.hpp"
#include "Patient.hpp"
#include "PatientTree.hpp"

TEST(PatientTest, InvariantsAndCounters) {
    EXPECT_EQ(Patient::alive_count(), 0U);
    {
        Patient p("Иванов", 40, 120.5);
        EXPECT_EQ(Patient::alive_count(), 1U);
        EXPECT_THROW(Patient("", 40, 120.0), std::invalid_argument);
        EXPECT_THROW(Patient("Петров", -1, 120.0), std::invalid_argument);
        EXPECT_THROW(Patient("Сидоров", 40, 0.0), std::invalid_argument);
    }
    EXPECT_EQ(Patient::alive_count(), 0U);
}

TEST(PatientTreeTest, InsertAndRejectDuplicates) {
    PatientTree tree;
    EXPECT_TRUE(tree.empty());
    EXPECT_TRUE(tree.insert(Patient("Иванов", 40, 120.0)));
    EXPECT_TRUE(tree.insert(Patient("Петров", 30, 115.0)));
    EXPECT_EQ(tree.size(), 2U);

    EXPECT_FALSE(tree.insert(Patient("Дубликат", 40, 150.0)));
    EXPECT_EQ(tree.size(), 2U);
}

TEST(PatientTreeTest, FindByKeySampleReturnsActualRecord) {
    PatientTree tree;
    tree.insert(Patient("Смирнов", 55, 145.5));

    auto found = tree.find(Patient::make_key_sample(55));
    ASSERT_FALSE(found.expired());

    auto locked = found.lock();
    ASSERT_NE(locked, nullptr);
    EXPECT_EQ(locked->surname(), "Смирнов");
    EXPECT_EQ(locked->age(), 55);
    EXPECT_DOUBLE_EQ(locked->pressure(), 145.5);
}

TEST(PatientTreeTest, FindMissingAndDeletedReturnsEmptyWeakPtr) {
    PatientTree tree;
    tree.insert(Patient("Козлов", 42, 130.0));

    EXPECT_TRUE(tree.find(Patient::make_key_sample(99)).expired());

    EXPECT_TRUE(tree.remove(Patient::make_key_sample(42)));
    EXPECT_TRUE(tree.find(Patient::make_key_sample(42)).expired());
}

TEST(PatientTreeTest, HeightCalculations) {
    PatientTree tree;
    EXPECT_EQ(tree.height(), 0U);

    tree.insert(Patient("Корень", 50, 120.0));
    EXPECT_EQ(tree.height(), 1U);

    tree.insert(Patient("Левый", 30, 120.0));
    tree.insert(Patient("ЛевыйЛевый", 20, 120.0));
    EXPECT_EQ(tree.height(), 3U);
}

TEST(PatientTreeTest, InorderAndReverseInorderTraversals) {
    PatientTree tree;
    tree.insert(Patient("B", 50, 120.0));
    tree.insert(Patient("A", 30, 120.0));
    tree.insert(Patient("C", 70, 120.0));

    std::ostringstream oss_asc;
    tree.print_inorder(oss_asc);
    EXPECT_EQ(oss_asc.str(), "A 30 120\nB 50 120\nC 70 120\n");

    std::ostringstream oss_desc;
    tree.print_reverse_inorder(oss_desc);
    EXPECT_EQ(oss_desc.str(), "C 70 120\nB 50 120\nA 30 120\n");
}

TEST(PatientTreeTest, RemoveLeafNode) {
    PatientTree tree;
    tree.insert(Patient("Root", 50, 120.0));
    tree.insert(Patient("Leaf", 30, 120.0));

    EXPECT_TRUE(tree.remove(Patient::make_key_sample(30)));
    EXPECT_EQ(tree.size(), 1U);
    EXPECT_EQ(tree.height(), 1U);
    EXPECT_TRUE(tree.find(Patient::make_key_sample(30)).expired());
}

TEST(PatientTreeTest, RemoveNodeWithOneChild) {
    PatientTree tree;
    tree.insert(Patient("Root", 50, 120.0));
    tree.insert(Patient("Middle", 30, 120.0));
    tree.insert(Patient("Child", 40, 120.0));

    EXPECT_TRUE(tree.remove(Patient::make_key_sample(30)));
    EXPECT_EQ(tree.size(), 2U);

    std::ostringstream oss;
    tree.print_inorder(oss);
    EXPECT_EQ(oss.str(), "Child 40 120\nRoot 50 120\n");
}

TEST(PatientTreeTest, RemoveNodeWithTwoChildren) {
    PatientTree tree;
    tree.insert(Patient("Root", 50, 120.0));
    tree.insert(Patient("Left", 30, 120.0));
    tree.insert(Patient("Right", 70, 120.0));
    tree.insert(Patient("Successor", 60, 135.0));
    tree.insert(Patient("SuccessorRight", 65, 125.0));

    EXPECT_TRUE(tree.remove(Patient::make_key_sample(50)));
    EXPECT_EQ(tree.size(), 4U);

    std::ostringstream oss;
    tree.print_inorder(oss);
    EXPECT_EQ(oss.str(), "Left 30 120\nSuccessor 60 135\nSuccessorRight 65 125\nRight 70 120\n");
}

TEST(PatientTreeTest, RemoveNonExistentReturnsFalse) {
    PatientTree tree;
    tree.insert(Patient("Root", 50, 120.0));

    EXPECT_FALSE(tree.remove(Patient::make_key_sample(100)));
    EXPECT_EQ(tree.size(), 1U);
}

TEST(SelectionTest, Variant18CriterionSelectsAndOrdersCorrectly) {
    PatientTree tree;
    tree.insert(Patient("П1", 60, 150.0));
    tree.insert(Patient("П2", 45, 160.0));
    tree.insert(Patient("П3", 50, 140.0));
    tree.insert(Patient("П4", 51, 140.5));
    tree.insert(Patient("П5", 70, 145.0));

    AgeAndPressureCriterion crit(50, 140.0);
    Selection sel = tree.select(crit);

    ASSERT_EQ(sel.size(), 3U);
    EXPECT_EQ(sel[0].lock()->surname(), "П4");
    EXPECT_EQ(sel[1].lock()->surname(), "П1");
    EXPECT_EQ(sel[2].lock()->surname(), "П5");
}

TEST(SelectionTest, NoMatchesReturnsEmptySelection) {
    PatientTree tree;
    tree.insert(Patient("Молодой", 25, 110.0));

    AgeAndPressureCriterion crit(60, 150.0);
    Selection sel = tree.select(crit);

    EXPECT_TRUE(sel.empty());
    EXPECT_EQ(sel.size(), 0U);
}

TEST(SelectionTest, DifferentCriteriaAndTreeConstancy) {
    PatientTree tree;
    tree.insert(Patient("А", 30, 120.0));
    tree.insert(Patient("Б", 65, 155.0));

    const std::size_t size_before = tree.size();
    const std::size_t height_before = tree.height();

    AgeAndPressureCriterion crit_var18(50, 140.0);
    AllPatientsCriterion crit_all;

    Selection s1 = tree.select(crit_var18);
    Selection s2 = tree.select(crit_all);

    EXPECT_EQ(s1.size(), 1U);
    EXPECT_EQ(s2.size(), 2U);
    EXPECT_EQ(tree.size(), size_before);
    EXPECT_EQ(tree.height(), height_before);
}

TEST(SelectionTest, RuleOfFiveCopyAndMove) {
    PatientTree tree;
    tree.insert(Patient("А", 60, 150.0));
    tree.insert(Patient("Б", 70, 160.0));

    AgeAndPressureCriterion crit(50, 140.0);
    Selection original = tree.select(crit);

    Selection copy = original;
    EXPECT_EQ(copy.size(), 2U);

    tree.remove(Patient::make_key_sample(60));
    EXPECT_TRUE(original[0].expired());
    EXPECT_TRUE(copy[0].expired());
    EXPECT_FALSE(copy[1].expired());

    Selection moved = std::move(copy);
    EXPECT_EQ(moved.size(), 2U);
    EXPECT_EQ(copy.size(), 0U);
    EXPECT_EQ(copy.capacity(), 0U);
}

TEST(SelectionTest, ExpiredLinkAfterNodeDeletion) {
    PatientTree tree;
    tree.insert(Patient("Пациент", 55, 150.0));

    AgeAndPressureCriterion crit(50, 140.0);
    Selection sel = tree.select(crit);
    ASSERT_EQ(sel.size(), 1U);
    EXPECT_NE(sel[0].lock(), nullptr);

    tree.remove(Patient::make_key_sample(55));
    EXPECT_EQ(sel.size(), 1U);
    EXPECT_TRUE(sel[0].expired());
    EXPECT_EQ(sel[0].lock(), nullptr);
    EXPECT_THROW(sel.at(1), std::out_of_range);
}

TEST(MemoryTest, AliveCountReturnsToZeroAndMoveTree) {
    EXPECT_EQ(Patient::alive_count(), 0U);
    {
        PatientTree tree1;
        tree1.insert(Patient("А", 40, 120.0));
        tree1.insert(Patient("Б", 50, 130.0));
        EXPECT_EQ(Patient::alive_count(), 2U);

        PatientTree tree2 = std::move(tree1);
        EXPECT_EQ(tree1.size(), 0U);
        EXPECT_EQ(tree2.size(), 2U);
        EXPECT_EQ(Patient::alive_count(), 2U);

        tree2.remove(Patient::make_key_sample(40));
        EXPECT_EQ(Patient::alive_count(), 1U);
    }
    EXPECT_EQ(Patient::alive_count(), 0U);
}
