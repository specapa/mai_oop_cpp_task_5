#include <gtest/gtest.h>
#include <memory_resource>

#include "DynamicArray.hpp"

TEST(DynamicArrayTest, ConstructorInitializesCorrectly) {
    std::pmr::monotonic_buffer_resource pool;
    DynamicArray<int> arr(&pool);

    EXPECT_EQ(arr.size(), 0);
    EXPECT_EQ(arr.begin(), arr.end());
}

TEST(DynamicArrayTest, PushBackIncreasesSize) {
    std::pmr::monotonic_buffer_resource pool;
    DynamicArray<int> arr(&pool);

    arr.push_back(10);
    arr.push_back(20);

    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
}

TEST(DynamicArrayTest, PushBackTriggersReallocation) {
    std::pmr::monotonic_buffer_resource pool;
    DynamicArray<int> arr(&pool);

    // Стартовая capacity = 8
    for (int i = 0; i < 8; ++i)
        arr.push_back(i);

    EXPECT_EQ(arr.size(), 8);

    // Триггер на рост → capacity становится 16
    arr.push_back(100);

    EXPECT_EQ(arr.size(), 9);
    EXPECT_EQ(arr[8], 100);
}

TEST(DynamicArrayTest, IndexOperatorReturnsCorrectValues) {
    std::pmr::monotonic_buffer_resource pool;
    DynamicArray<int> arr(&pool);

    arr.push_back(3);
    arr.push_back(7);
    arr.push_back(11);

    EXPECT_EQ(arr[0], 3);
    EXPECT_EQ(arr[1], 7);
    EXPECT_EQ(arr[2], 11);

    arr[1] = 99;
    EXPECT_EQ(arr[1], 99);
}

TEST(DynamicArrayTest, IteratorRangeForLoopWorks) {
    std::pmr::monotonic_buffer_resource pool;
    DynamicArray<int> arr(&pool);

    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);

    int sum = 0;
    for (int v : arr)
        sum += v;

    EXPECT_EQ(sum, 6);
}

TEST(DynamicArrayTest, IteratorBehavesCorrectly) {
    std::pmr::monotonic_buffer_resource pool;
    DynamicArray<int> arr(&pool);
    arr.push_back(5);
    arr.push_back(6);

    auto it1 = arr.begin();
    auto it2 = arr.begin();

    EXPECT_EQ(*it1, 5);
    EXPECT_TRUE(it1 == it2);

    ++it2;
    EXPECT_EQ(*it2, 6);
    EXPECT_TRUE(it1 != it2);
}

