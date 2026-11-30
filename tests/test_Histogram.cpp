#include <gtest/gtest.h>
#include "Histogram.hpp"
#include "TreeDictionary.hpp"
#include "HashDictionary.hpp"

using Interval = Pair<int, int>;

TEST(HistogramTest, EmptyHistogram)
{
    std::vector<Interval> intervals = {
        {0, 18},
        {18, 25},
        {25, 40},
        {40, 60},
        {60, 100}
    };
    TreeDictionary<Interval, size_t> dictionary;

    Histogram histogram(intervals, dictionary);

    EXPECT_EQ(histogram.GetIntervals(), intervals);
    for (size_t i = 0; i < intervals.size(); i++) {
        EXPECT_EQ(histogram.GetCount(intervals[i]), 0u);
    }
    EXPECT_EQ(histogram.GetTotalCount(), 0u);
}

TEST(HistogramTest, EmptyIntervals) {
    std::vector<Interval> intervals = {};
    
    TreeDictionary<Interval, size_t> dictionary;

    EXPECT_THROW(Histogram histogram(intervals, dictionary), std::invalid_argument);
    EXPECT_EQ(dictionary.GetSize(), 0u);
    EXPECT_FALSE(dictionary.ContainsKey({10,0}));
}

TEST(HistogramTest, AddAge) {
    std::vector<Interval> intervals = {
        {0, 18},
        {18, 25},
        {25, 40},
        {40, 60},
        {60, 100}
    };

    TreeDictionary<Interval, size_t> dictionary;

    Histogram histogram(intervals, dictionary);

    EXPECT_EQ(histogram.GetCount(intervals[0]), 0u);
    EXPECT_EQ(histogram.GetTotalCount(), 0u);

    EXPECT_TRUE(histogram.AddAge(10));
    
    EXPECT_EQ(histogram.GetCount(intervals[0]), 1u);
    for (size_t i = 1; i < intervals.size(); i++) {
        EXPECT_EQ(histogram.GetCount(intervals[i]), 0u);
    }
    EXPECT_EQ(histogram.GetTotalCount(), 1u);
}

TEST(HistogramTest, MultipleAges) {
    std::vector<Interval> intervals = {
        {0, 18},
        {18, 25},
        {25, 40},
        {40, 60},
        {60, 100}
    };

    TreeDictionary<Interval, size_t> dictionary;

    std::vector<int> ages = {5, 10, 19, 21, 24, 30, 45, 50, 70};

    Histogram histogram(intervals, dictionary);

    for (const auto &age : ages) {
        EXPECT_TRUE(histogram.AddAge(age));
    }

    EXPECT_EQ(histogram.GetCount(intervals[0]), 2u);
    EXPECT_EQ(histogram.GetCount(intervals[1]), 3u);
    EXPECT_EQ(histogram.GetCount(intervals[2]), 1u);
    EXPECT_EQ(histogram.GetCount(intervals[3]), 2u);
    EXPECT_EQ(histogram.GetCount(intervals[4]), 1u);
    EXPECT_EQ(histogram.GetTotalCount(), 9u);
}

TEST(HistogramTest, DuplicateAges) {
    std::vector<Interval> intervals = {
        {0, 18},
        {18, 25},
        {25, 40},
        {40, 60},
        {60, 100}
    };

    TreeDictionary<Interval, size_t> dictionary;

    Histogram histogram(intervals, dictionary);
    for (size_t i = 0; i < 5; i++)
        EXPECT_TRUE(histogram.AddAge(20));
    
    EXPECT_EQ(histogram.GetCount(intervals[0]), 0u);
    EXPECT_EQ(histogram.GetCount(intervals[1]), 5u);
    EXPECT_EQ(histogram.GetCount(intervals[2]), 0u);
    EXPECT_EQ(histogram.GetCount(intervals[3]), 0u);
    EXPECT_EQ(histogram.GetCount(intervals[4]), 0u);

    EXPECT_EQ(histogram.GetTotalCount(), 5u);
}

TEST(HistogramTest, BoundaryValues) {
    std::vector<Interval> intervals = {
        {0, 18},
        {18, 25},
        {25, 40},
        {40, 60},
        {60, 100}
    };

    TreeDictionary<Interval, size_t> dictionary;

    Histogram histogram(intervals, dictionary);

    std::vector<int> ages = {0, 17, 18, 24, 25, 39, 40, 59, 60, 99};

    for (const auto &age : ages) {
        EXPECT_TRUE(histogram.AddAge(age));
    }

    for (const auto &interval : intervals) {
        EXPECT_EQ(histogram.GetCount(interval), 2u);
    }

    EXPECT_EQ(histogram.GetTotalCount(), 10u);
}

TEST(HistogramTest, OutsideIntervals) { // проверка бинпоиска
    std::vector<Interval> intervals = {
        {0, 18},
        {18, 25},
        {25, 40},
        {40, 60},
        {60, 100}
    };

    TreeDictionary<Interval, size_t> dictionary;

    Histogram histogram(intervals, dictionary);

    EXPECT_TRUE(histogram.AddAge(20));

    EXPECT_FALSE(histogram.AddAge(-1));
    EXPECT_FALSE(histogram.AddAge(100));
    EXPECT_FALSE(histogram.AddAge(150));

    EXPECT_EQ(histogram.GetCount(intervals[0]), 0u);
    EXPECT_EQ(histogram.GetCount(intervals[1]), 1u);
    for (size_t i = 2; i < intervals.size(); i++) {
        EXPECT_EQ(histogram.GetCount(intervals[i]), 0u);
    }
    EXPECT_EQ(histogram.GetTotalCount(), 1u);
}

TEST(HistogramTest, IntervalsWithGaps) {
    std::vector<Interval> intervals = {
        {0, 10},
        {20, 30},
        {50, 60}
    };

    TreeDictionary<Interval, size_t> dictionary;
    Histogram histogram(intervals, dictionary);

    std::vector<int> validAges = {5, 20, 25, 55};
    std::vector<int> invalidAges = {10, 15, 30, 45};

    for (int age : validAges) {
        EXPECT_TRUE(histogram.AddAge(age));
    }

    for (int age : invalidAges) {
        EXPECT_FALSE(histogram.AddAge(age));
    }

    EXPECT_EQ(histogram.GetCount(intervals[0]), 1u);
    EXPECT_EQ(histogram.GetCount(intervals[1]), 2u);
    EXPECT_EQ(histogram.GetCount(intervals[2]), 1u);

    EXPECT_EQ(histogram.GetTotalCount(), 4u);
}

TEST(HistogramTest, UnsortedIntervals) {
    std::vector<Interval> intervals = {
        {40, 60},
        {18, 25},
        {60, 100},
        {0, 18},
        {25, 40}
    };

    const std::vector<Interval> original = intervals;

    const std::vector<Interval> expected = {
        {0, 18},
        {18, 25},
        {25, 40},
        {40, 60},
        {60, 100}
    };

    TreeDictionary<Interval, size_t> dictionary;
    Histogram histogram(intervals, dictionary);

    ASSERT_EQ(histogram.GetIntervals(), expected);

    EXPECT_EQ(intervals, original);

    std::vector<int> ages = {5, 20, 30, 50, 80};

    for (int age : ages) {
        EXPECT_TRUE(histogram.AddAge(age));
    }

    for (const auto& interval : expected) {
        EXPECT_EQ(histogram.GetCount(interval), 1u);
    }

    EXPECT_EQ(histogram.GetTotalCount(), 5u);
}

TEST(HistogramTest, Reset) {
    std::vector<Interval> intervals = {
        {0, 18},
        {18, 25},
        {25, 40},
        {40, 60},
        {60, 100}
    };

    TreeDictionary<Interval, size_t> dictionary;
    Histogram histogram(intervals, dictionary);

    std::vector<int> ages = {5, 20, 20, 30, 50, 80};

    for (int age : ages)
        EXPECT_TRUE(histogram.AddAge(age));

    EXPECT_EQ(histogram.GetTotalCount(), 6u);

    histogram.Reset();

    for (const auto& interval : intervals)
        EXPECT_EQ(histogram.GetCount(interval), 0u);

    EXPECT_EQ(histogram.GetTotalCount(), 0u);
    EXPECT_EQ(histogram.GetIntervals(), intervals);
    EXPECT_EQ(dictionary.GetSize(), 5u);

    EXPECT_TRUE(histogram.AddAge(20));

    EXPECT_EQ(histogram.GetCount(intervals[1]), 1u);
    EXPECT_EQ(histogram.GetTotalCount(), 1u);

    for (size_t i = 0; i < intervals.size(); i++) {
        if (i != 1)
            EXPECT_EQ(histogram.GetCount(intervals[i]), 0u);
    }
}
/*
std::vector<Interval> intervals = {
        {0, 18},
        {18, 25},
        {25, 40},
        {40, 60},
        {60, 100}
    };
    TreeDictionary<Interval, size_t> dictionary;

    for (const auto &interval : intervals) {
        dictionary.Add(interval, 0);
    }

    Histogram histogram(intervals, dictionary);
*/
