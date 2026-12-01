// Copyright 2026 Maksim

#include "gtest/gtest.h"
#include "../Dsu_lib/Dsu.h"

TEST(TestDsu, TestConstructor) {
    DSU dsu(9);
    EXPECT_EQ(dsu.size(), 9);
}

TEST(TestDsu, TestFind) {
    DSU dsu(10);
    for (size_t i = 1; i <= dsu.size(); ++i) {
        EXPECT_EQ(dsu.find(i), i);
    }
}

TEST(TestDsu, TestJoin) {
    DSU dsu(9);
    dsu.join(1, 5);
    dsu.join(3, 6);
    EXPECT_EQ(dsu.find(5), 1);
    EXPECT_EQ(dsu.find(6), 3);

    dsu.join(2, 6);
    EXPECT_EQ(dsu.find(5), 1);
    EXPECT_EQ(dsu.find(2), 3);
    EXPECT_EQ(dsu.find(6), 3);

    dsu.join(2, 5);
    EXPECT_EQ(dsu.find(5), 3);
    EXPECT_EQ(dsu.find(1), 3);
    EXPECT_EQ(dsu.find(2), 3);
    EXPECT_EQ(dsu.find(6), 3);
}
