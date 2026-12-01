
#include "gtest/gtest.h"
#include "../Dsu_lib/Dsu.h"

TEST(TestDsu, TestConstructor) {
   DSU dsu(9);
   EXPECT_EQ(dsu.size(), 9);
}
TEST(TestDsu, TestJoin) {
    DSU dsu(9);
    dsu.join(1, 2);
    EXPECT_EQ(dsu.find(0), 0);
    EXPECT_EQ(dsu.find(1), 0);
    dsu.join(2, 3);
    EXPECT_EQ(dsu.find(1),0);
    EXPECT_EQ(dsu.find(2), 0);

}
TEST(TestDsu, TestFind) {

}