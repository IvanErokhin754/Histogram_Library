#ifndef PAIR_HPP
#define PAIR_HPP

template<typename T, typename Y>
class Pair {
public:
    T first;
    Y second;
    Pair() : first(), second() {}
    Pair(const T& x1_, const Y& x2_) : first(x1_), second(x2_) {}

    bool operator<(const Pair &other) const {
        if (first < other.first) {
            return true;
        }

        else if (first > other.first) {
            return false;
        }

        return second < other.second;
    }

    bool operator>(const Pair &other) const {
        return other < *this;
    }

    bool operator<(const Y &value) const {
        return value >= second;
    }

    bool operator>(const T &value) const {
        return value < first;
    }

    bool operator==(const Pair &other) const {
        return first == other.first && second == other.second;
    }
};

template<typename T, typename Y>
std::ostream& operator<<(std::ostream &os, Pair<T,Y> pair) {
    os << "[" << pair.first << ',' << pair.second << "]";

    return os;
}

#endif /* PAIR_HPP */
