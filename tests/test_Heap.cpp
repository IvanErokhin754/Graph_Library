#include <gtest/gtest.h>
#include "MinHeap.hpp"

TEST(MinHeapTest, TestHeapEmpty) {
    MinHeap<int> heap;

    EXPECT_TRUE(heap.IsEmpty());
    EXPECT_EQ(heap.GetSize(), 0u);
}

TEST(MinHeapTest, TestHeapPush) {
    MinHeap<int> heap;

    heap.Push(5);
    heap.Push(3);
    heap.Push(7);
    heap.Push(1);

    EXPECT_FALSE(heap.IsEmpty());
    EXPECT_EQ(heap.GetSize(), 4u);
    EXPECT_EQ(heap.Top(), 1);
}

TEST(MinHeapTest, TestHeapPop) {
    MinHeap<int> heap;

    heap.Push(5);
    heap.Push(3);
    heap.Push(7);
    heap.Push(1);

    heap.Pop();

    ASSERT_EQ(heap.GetSize(), 3u);
    EXPECT_EQ(heap.Top(), 3);
}

TEST(MinHeapTest, TestHeapOrder) {
    MinHeap<int> heap;

    int values[] = {5, 3, 7, 1, 4, 2};
    int expected[] = {1, 2, 3, 4, 5, 7};

    for (int value : values)
        heap.Push(value);

    ASSERT_EQ(heap.GetSize(), 6u);

    for (int value : expected) {
        ASSERT_FALSE(heap.IsEmpty());
        EXPECT_EQ(heap.Top(), value);
        heap.Pop();
    }

    EXPECT_TRUE(heap.IsEmpty());
    EXPECT_EQ(heap.GetSize(), 0u);
}

TEST(MinHeapTest, TestHeapDuplicates) {
    MinHeap<int> heap;

    int values[] = {3, 1, 1, 3};
    int expected[] = {1, 1, 3, 3};

    for (int value : values)
        heap.Push(value);

    ASSERT_EQ(heap.GetSize(), 4u);

    for (int value : expected) {
        ASSERT_FALSE(heap.IsEmpty());
        EXPECT_EQ(heap.Top(), value);
        heap.Pop();
    }

    EXPECT_TRUE(heap.IsEmpty());
}

TEST(MinHeapTest, TestHeapSingle) {
    MinHeap<int> heap;

    heap.Push(10);

    ASSERT_EQ(heap.GetSize(), 1u);
    EXPECT_EQ(heap.Top(), 10);

    heap.Pop();

    EXPECT_TRUE(heap.IsEmpty());
    EXPECT_EQ(heap.GetSize(), 0u);
}

TEST(MinHeapTest, TestHeapEmptyPop) {
    MinHeap<int> heap;

    EXPECT_THROW(heap.Pop(), std::out_of_range);
}

TEST(MinHeapTest, TestHeapEmptyTop) {
    MinHeap<int> heap;

    EXPECT_THROW(heap.Top(), std::out_of_range);
}

TEST(MinHeapTest, TestHeapNegativeValues) {
    MinHeap<int> heap;

    int values[] = {5, -3, 0, -7, 2};
    int expected[] = {-7, -3, 0, 2, 5};

    for (int value : values)
        heap.Push(value);

    ASSERT_EQ(heap.GetSize(), 5u);

    for (int value : expected) {
        ASSERT_FALSE(heap.IsEmpty());
        EXPECT_EQ(heap.Top(), value);
        heap.Pop();
    }

    EXPECT_TRUE(heap.IsEmpty());
}

TEST(MinHeapTest, TestHeapMixedOperations) {
    MinHeap<int> heap;

    heap.Push(5);
    heap.Push(3);
    heap.Push(7);

    ASSERT_EQ(heap.Top(), 3);
    heap.Pop();

    heap.Push(1);
    heap.Push(2);

    ASSERT_EQ(heap.Top(), 1);
    heap.Pop();

    ASSERT_EQ(heap.Top(), 2);
    heap.Pop();

    ASSERT_EQ(heap.Top(), 5);
    heap.Pop();

    ASSERT_EQ(heap.Top(), 7);
    heap.Pop();

    EXPECT_TRUE(heap.IsEmpty());
    EXPECT_EQ(heap.GetSize(), 0u);
}