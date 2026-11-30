#include <gtest/gtest.h>
#include "HashTable.hpp"
#include <string>

size_t HashInt(const int &key) {
    return static_cast<size_t>(key);
}

TEST(HashTableTest, Constructor) {
    HashTable<int, int> table(8, HashInt);

    EXPECT_EQ(table.GetSize(), 0);
    EXPECT_EQ(table.GetBucketCount(), 8);
    EXPECT_DOUBLE_EQ(table.GetLoadFactor(), 0.0);
}

TEST(HashTableTest, AddAndGet) {
    HashTable<int, std::string> table(8, HashInt);

    table.Add(10, "A");
    table.Add(15, "B");

    EXPECT_EQ(table.Get(10), "A");
    EXPECT_EQ(table.Get(15), "B");
    EXPECT_EQ(table.GetSize(), 2);

    EXPECT_TRUE(table.ContainsKey(10));
    EXPECT_FALSE(table.ContainsKey(100));
}

TEST(HashTableTest, DuplicateKey) {
    HashTable<int, int> table(8, HashInt);

    table.Add(10, 100);

    EXPECT_THROW(table.Add(10, 200), std::logic_error);
    
    EXPECT_EQ(table.GetSize(), 1);
    EXPECT_EQ(table.Get(10), 100);
}

TEST(HashTableTest, Collision) {
    HashTable<int, int> table(8, HashInt);

    table.Add(10, 100);
    table.Add(18, 200);
    table.Add(26, 300);

    EXPECT_EQ(table.Get(10), 100);
    EXPECT_EQ(table.Get(18), 200);
    EXPECT_EQ(table.Get(26), 300);

    EXPECT_EQ(table.GetSize(), 3u);
}

TEST(HashTableTest, Expand) {
    HashTable<int, int> table(4, HashInt);

    for (int i = 0; i < 4; i++) {
        table.Add(i, i * 10);
    }
    
    EXPECT_EQ(table.GetBucketCount(), 8);
    EXPECT_EQ(table.GetSize(), 4);

    for (int i = 0; i < 4; i++) {
        EXPECT_EQ(table.Get(i), i * 10);
    }
}

TEST(HashTableTest, Shrink) {
    HashTable<int, int> table(4, HashInt);

    for (int i = 0; i < 4; i++) {
        table.Add(i, i * 10);
    }

    ASSERT_EQ(table.GetBucketCount(), 8);

    table.Remove(0);
    table.Remove(1);
    table.Remove(2);

    EXPECT_EQ(table.GetBucketCount(), 4);
    EXPECT_EQ(table.GetSize(), 1);
    EXPECT_EQ(table.Get(3), 30);
}

TEST(HashTableTest, InvalidArguments) {
    using Table = HashTable<int, int>;

    EXPECT_THROW(Table(0, HashInt), std::invalid_argument);
    EXPECT_THROW(Table(8, nullptr), std::invalid_argument);
}

TEST(HashTableTest, Set) {
    HashTable<int, int> table(8, HashInt);

    table.Add(10, 100);
    table.Add(18, 200);

    table.Set(10, 500);

    EXPECT_EQ(table.Get(10), 500);
    EXPECT_EQ(table.Get(18), 200);
    EXPECT_EQ(table.GetSize(), 2u);
}

TEST(HashTableTest, Remove) {
    HashTable<int, int> table(8, HashInt);

    table.Add(10, 100);
    table.Add(18, 200);
    table.Add(26, 300);
    table.Add(34, 400);
    table.Add(42, 500);
    
    table.Remove(26);

    EXPECT_FALSE(table.ContainsKey(26));
    EXPECT_EQ(table.GetSize(), 4u);
    EXPECT_EQ(table.Get(10), 100);
    EXPECT_EQ(table.Get(18), 200);
    EXPECT_EQ(table.Get(34), 400);
    EXPECT_EQ(table.Get(42), 500);
}

TEST(HashTableTest, MissingKey) {
    HashTable<int, int> table(8, HashInt);

    EXPECT_THROW(table.Get(10), std::out_of_range);
    EXPECT_THROW(table.Set(10, 100), std::out_of_range);
    EXPECT_THROW(table.Remove(10), std::out_of_range);

    table.Add(10, 100);

    EXPECT_THROW(table.Get(18), std::out_of_range);
    EXPECT_THROW(table.Set(18, 200), std::out_of_range);
    EXPECT_THROW(table.Remove(18), std::out_of_range);

    EXPECT_FALSE(table.ContainsKey(18));
    EXPECT_EQ(table.GetSize(), 1u);
    EXPECT_EQ(table.Get(10), 100);
}

TEST(HashTableTest, Clear) {
    HashTable<int, int> table(8, HashInt);

    for (int i = 0; i < 100; i++) {
        table.Add(i, i * 10);
    }

    ASSERT_GT(table.GetBucketCount(), 8u);

    table.Clear();

    EXPECT_EQ(table.GetSize(), 0u);

    table.Add(10, 500);

    EXPECT_EQ(table.Get(10), 500);
    EXPECT_EQ(table.GetSize(), 1u);
}

TEST(HashTableTest, StressTest) {
    HashTable<int, int> table(8, HashInt);

    constexpr int N = 10000;

    for (int i = 0; i < N; i++) {
        table.Add(i, i * 10);
    }

    ASSERT_EQ(table.GetSize(), N);

    for (int i = 0; i < N; i++) {
        ASSERT_TRUE(table.ContainsKey(i));
        ASSERT_EQ(table.Get(i), i * 10);
    }

    for (int i = 0; i < N; i++) {
        table.Set(i, i * 20);
    }

    for (int i = 0; i < N; i += 2) {
        table.Remove(i);
    }

    ASSERT_EQ(table.GetSize(), N / 2);

    for (int i = 0; i < N; i++) {
        if (i % 2 == 0) {
            EXPECT_FALSE(table.ContainsKey(i));
        } else {
            ASSERT_TRUE(table.ContainsKey(i));
            EXPECT_EQ(table.Get(i), i * 20);
        }
    }

    for (int i = 1; i < N; i += 2) {
        table.Remove(i);
    }

    EXPECT_EQ(table.GetSize(), 0u);
    EXPECT_EQ(table.GetBucketCount(), 8u);
    EXPECT_DOUBLE_EQ(table.GetLoadFactor(), 0.0);

    table.Add(100, 500);

    EXPECT_EQ(table.Get(100), 500);
    EXPECT_EQ(table.GetSize(), 1u);
}