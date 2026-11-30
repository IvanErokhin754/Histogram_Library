#ifndef HISTOGRAM_HPP
#define HISTOGRAM_HPP

#include "IDictionary.hpp"
#include <vector>   
#include <algorithm>
#include <stdexcept>
#include <cstddef>
#include "Pair.hpp"

class Histogram {
public:
    using Interval = Pair<int, int>;
    Histogram(const std::vector<Interval> &intervals_, IDictionary<Interval, size_t> &counts_) : intervals(intervals_), counts(counts_) {
        if (intervals_.size() == 0)
            throw std::invalid_argument("Constructor Histogram(): intervals are empty");

        if (counts.GetSize() != 0)
            throw std::invalid_argument("Dictionary must be empty");

        std::sort(intervals.begin(), intervals.end());
        for (size_t i = 0; i < intervals.size(); i++) {
            if (intervals[i].first < 0)
                throw std::invalid_argument("Constructor Histogram(): Negative age");

            if (intervals[i].first >= intervals[i].second)
                throw std::invalid_argument("Constructor Histogram(): Invalid interval boundaries");

            if (i > 0 && intervals[i - 1].second > intervals[i].first)
                throw std::invalid_argument("Constructor Histogram(): Overlapping intervals");
        }

        
        for (const auto &interval : intervals) {
            counts.Add(interval, 0);
        }
    }

    bool AddAge(int age) {
        const Interval *interval = FindInterval(age);
        if (interval == nullptr)
            return false;
        size_t counter_ages = counts.Get(*interval);
        counts.Set(*interval, counter_ages + 1);
        total_count++;
        return true;
    } 

    size_t GetCount(const Interval &interval) const {
        return counts.Get(interval);
    } 

    size_t GetTotalCount() const {
        return total_count;
    }

    const std::vector<Interval>& GetIntervals() const {
        return intervals;
    }

    void Reset() {
        for (size_t i = 0; i < intervals.size(); i++) {
            counts.Set(intervals[i], 0);
        }

        total_count = 0;
    }

private:
    std::vector<Interval> intervals;
    IDictionary<Interval, size_t> &counts;
    size_t total_count = 0;

    const Interval* FindInterval(int age) const {
        int l = 0;
        int r = static_cast<int>(intervals.size()) - 1;
        int mid;
        while (r >= l) {
            mid = l + (r - l) / 2;

            if (intervals[mid].first > age)
                r = mid - 1;
            else if (intervals[mid].second <= age) 
                l = mid + 1;
            else
                return &intervals[mid];
        }

        return nullptr;
    }
};  


#endif /* HISTOGRAM_HPP */
