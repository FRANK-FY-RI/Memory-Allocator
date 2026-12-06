#include "pool_allocator.hpp"
#include <gtest/gtest.h>

constexpr static int poolSize = 100000;

// Test Fixture class
class allocTest : public testing::Test {
protected:
    pool_alloc<int64_t, poolSize> pool;

};

// negative sized allocation

TEST_F(allocTest, negativeAllocation) {
    EXPECT_EQ(pool.allocate(-1), nullptr);
    EXPECT_EQ(pool.allocate(-3), nullptr);
    EXPECT_EQ(pool.allocate(-100), nullptr);
}


// empty allocation

TEST_F(allocTest, zeroAllocation) {
    EXPECT_EQ(pool.allocate(0), nullptr);
}


// positive allocation test 

// single positive allocation
TEST_F(allocTest, singlePositiveAllocation) {
    // allocation should return a valid pointer
    int64_t *ptr = pool.allocate(1);
    ASSERT_NE(ptr, nullptr);

    // check writability
    int64_t check = 1e12;

    EXPECT_NO_THROW({
        ptr[0] = check;
    });

    // written value should be readable and correct
    EXPECT_EQ(ptr[0], check);

    pool.deallocate(ptr, 1);
}

// multiple positive allocation
TEST_F(allocTest, multiplePositiveAllocation) {
    constexpr int N = 100;

    // allocation should return a valid pointer
    int64_t *ptr = pool.allocate(N);
    ASSERT_NE(ptr, nullptr);

    // check writability
    EXPECT_NO_THROW({
        for(size_t i = 0; i<N; i++) {
            ptr[i] = i;
        }
    });

    // written value should be readable and correct
    EXPECT_NO_THROW({
        for(size_t i = 0; i<N; i++) {
            EXPECT_EQ(ptr[i], i);
        }
    });

    pool.deallocate(ptr, N);
}


// complete pool allocation

TEST_F(allocTest, completePoolAllocation) {
    constexpr int N = poolSize;    

    // allocation should return a valid pointer
    int64_t *ptr = pool.allocate(N);
    ASSERT_NE(ptr, nullptr);

    pool.deallocate(ptr, N);
}


// larger than pool allocation

TEST_F(allocTest, overflowAllocation) {
    constexpr int N = poolSize + 1;

    EXPECT_THROW(pool.allocate(N), std::bad_alloc);
}

