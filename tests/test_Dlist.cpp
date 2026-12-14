// Copyright 2026 Maksim

#include <vector>
#include <utility>
#include "../Dlist_lib/DListNode.h"

#include "gtest/gtest.h"

TEST(ListDNodeTest, TestDefaultConstructor) {
    ListDNode<int> list;
    EXPECT_EQ(list.get_head(), nullptr);
    EXPECT_EQ(list.get_tail(), nullptr);
    EXPECT_EQ(list.size(), 0);
}

TEST(ListDNodeTest, TestDNodeConstructor) {
    DNode<int> n1(nullptr, nullptr, 5);

    EXPECT_EQ(n1.get_data(), 5);
    EXPECT_EQ(n1.get_next(), nullptr);
}
TEST(ListDNodeTest, TestCopyConstructor) {
  ListDNode<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);
  ListDNode<int> list_copy(list);
  list.pop_front();
  EXPECT_EQ(list_copy.size(), 3);
  EXPECT_FALSE(list_copy.size() == list.size());
  EXPECT_EQ(list_copy.pop_front(), 1);
  EXPECT_EQ(list_copy.pop_front(), 2);
  EXPECT_EQ(list_copy.pop_front(), 3);
}
TEST(ListDNodeTest, TestIsEmpty) {
    ListDNode<int> list;
    EXPECT_TRUE(list.isEmpty());
    list.push_back(5);
    EXPECT_FALSE(list.isEmpty());
}

TEST(ListDNodeTest, TestPushFront) {
    ListDNode<int> list;
    list.push_front(5);
    EXPECT_EQ(list.get_head()->get_data(), 5);
    EXPECT_EQ(list.get_tail()->get_data(), 5);
    EXPECT_EQ(list.size(), 1);

    list.push_front(6);
    EXPECT_EQ(list.get_head()->get_data(), 6);
    EXPECT_EQ(list.get_tail()->get_data(), 5);
    EXPECT_EQ(list.size(), 2);

    list.push_front(56);

    EXPECT_EQ(list.get_head()->get_data(), 56);
    EXPECT_EQ(list.get_tail()->get_data(), 5);
    EXPECT_EQ(list.size(), 3);
}

TEST(ListDNodeTest, TestPushBack) {
    ListDNode<int> list;
    list.push_back(5);
    EXPECT_EQ(list.get_head()->get_data(), 5);
    EXPECT_EQ(list.get_tail()->get_data(), 5);
    EXPECT_EQ(list.size(), 1);

    list.push_back(11);
    EXPECT_EQ(list.get_head()->get_data(), 5);
    EXPECT_EQ(list.get_tail()->get_data(), 11);
    EXPECT_EQ(list.size(), 2);

    list.push_back(9999);

    EXPECT_EQ(list.get_head()->get_data(), 5);
    EXPECT_EQ(list.get_tail()->get_data(), 9999);
    EXPECT_EQ(list.size(), 3);
}

TEST(ListDNodeTest, TestPopFront) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);
    EXPECT_EQ(list.pop_front(), 10);
    EXPECT_EQ(list.size(), 1);

    EXPECT_EQ(list.pop_front(), 20);
    EXPECT_TRUE(list.isEmpty());
    EXPECT_EQ(list.size(), 0);
}

TEST(ListDNodeTest, TestPopBack) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);

    EXPECT_EQ(list.pop_back(), 20);
    EXPECT_EQ(list.size(), 1);

    EXPECT_EQ(list.pop_back(), 10);
    EXPECT_TRUE(list.isEmpty());
}

TEST(ListDNodeTest, TestInsertOnIndex) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(30);
    list.insert_ind(20, 1);

    EXPECT_EQ(list.size(), 3);

    EXPECT_EQ(list.get_head()->get_data(), 10);
    list.pop_front();

    EXPECT_EQ(list.get_head()->get_data(), 20);
    list.pop_front();

    EXPECT_EQ(list.get_head()->get_data(), 30);
    list.pop_front();
    EXPECT_TRUE(list.isEmpty());
}

TEST(ListDNodeTest, TestInsertOnPtr) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(30);

    DNode<int>* nd = list.get_head();

    list.insert(nd, 20);
    EXPECT_EQ(list.size(), 3);

    EXPECT_EQ(list.get_head()->get_data(), 10);
    list.pop_front();
    EXPECT_EQ(list.get_head()->get_data(), 20);
    list.pop_front();
    EXPECT_EQ(list.get_head()->get_data(), 30);
}

TEST(ListDNodeTest, TestErase) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_back(40);
    list.push_back(50);

    EXPECT_EQ(list.erase(2), 30);
    EXPECT_EQ(list.erase(2), 40);
    EXPECT_EQ(list.erase(2), 50);
    EXPECT_EQ(list.size(), 2);

    EXPECT_EQ(list.get_head()->get_data(), 10);
    EXPECT_EQ(list.get_tail()->get_data(), 20);
}

TEST(ListDNodeTest, TestFind) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    EXPECT_EQ(list.find(10)->get_data(), 10);
    EXPECT_EQ(list.find(20)->get_data(), 20);
    EXPECT_EQ(list.find(30)->get_data(), 30);
    EXPECT_EQ(list.find(50), nullptr);
}
TEST(ListDNodeTest, TestMove) {
  ListDNode<int> list;
  list.push_back(10);
  list.push_back(20);
  list.push_back(30);
  ListDNode<int> new_list(std::move(list));
  EXPECT_EQ(new_list.pop_back(), 30);
}
TEST(ListDNodeTest, TestOperatorAssignment) {
  ListDNode<int> list;
  ListDNode<int> list2;
  list.push_back(10);
  list2.push_back(20);
  list2 = list;
  EXPECT_EQ(list2.pop_back(), 10);
}
TEST(ListDNodeTest, TestMoveAssignment) {
  ListDNode<int> list;
  ListDNode<int> list2;
  list.push_back(10);
  list2.push_back(20);
  list2 = std::move(list);
  EXPECT_EQ(list2.pop_back(), 10);
}

TEST(ListDNodeDIteratorTest, TestIteratorIncrement) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    auto it = list.begin();
    EXPECT_EQ(*it, 10);
    auto& prefix_ref = ++it;
    EXPECT_EQ(*it, 20);
    EXPECT_EQ(&prefix_ref, &it);
    auto old_it = it++;
    EXPECT_EQ(*old_it, 20);
    EXPECT_EQ(*it, 30);
    ++it;
    EXPECT_EQ(it, list.end());
}

TEST(ListDNodeDIteratorTest, TestIteratorEquality) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);

    auto it1 = list.begin();
    auto it2 = list.begin();
    EXPECT_TRUE(it1 == it2);
    EXPECT_FALSE(it1 != it2);
    ++it2;
    EXPECT_FALSE(it1 == it2);
    EXPECT_TRUE(it1 != it2);
}

TEST(ListDNodeDIteratorTest, TestIteratorModifValue) {
    ListDNode<int> list;
    list.push_back(10);

    auto it = list.begin();
    *it = 99;
    EXPECT_EQ(list.get_head()->get_data(), 99);
}

TEST(ListDNodeDIteratorTest, TestIteratorForLoop) {
    ListDNode<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    std::vector<int> result;
    for (int value : list) {
        result.push_back(value);
    }

    EXPECT_EQ(result.size(), 3);
    EXPECT_EQ(result[0], 1);
    EXPECT_EQ(result[1], 2);
    EXPECT_EQ(result[2], 3);
}

TEST(ListDNodeDIteratorTest, TestSumWithValue) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_back(57);
    auto it = list.begin();
    EXPECT_EQ(*it, 10);
    auto ref = it + 3;
    EXPECT_EQ(*it, 10);
    EXPECT_EQ(*ref, 57);
}

TEST(DIteratorTest, ConstMemberFunctions) {
    ListDNode<int> list;
    list.push_back(1);
    list.push_back(2);

    const ListDNode<int>& cref = list;

    int sum = 0;
    for (auto it = cref.begin(); it != cref.end(); ++it) {
        sum += *it;
    }
    EXPECT_EQ(sum, 3);
}
TEST(DIteratorTest, TestConstSum) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_back(57);
    auto it = list.cbegin();
    EXPECT_EQ(*it, 10);
    it += 3;
    EXPECT_EQ(*it, 57);
}


TEST(ListDNodeDIteratorTest, TestIteratorDecrement) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    auto it = list.end();
    --it;
    EXPECT_EQ(*it, 30);
    --it;
    EXPECT_EQ(*it, 20);
    --it;
    EXPECT_EQ(it, list.begin());
}

TEST(ListDNodeDIteratorTest, TestSubWithValue) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_back(57);
    auto it = list.end() - 1;
    auto ref = it - 3;
    EXPECT_EQ(*it, 57);
    EXPECT_EQ(*ref, 10);
}

TEST(DIteratorTest, TestConstSub) {
    ListDNode<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_back(57);
    auto it = list.cend() - 1;
    EXPECT_EQ(*it, 57);
    it -= 3;
    EXPECT_EQ(*it, 10);
}
