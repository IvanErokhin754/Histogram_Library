#include <fstream>
#include <iomanip>
#include <chrono>
#include <algorithm>
#include <cstddef>
#include <random>
#include <stdexcept>
#include "TreeDictionary.hpp"
#include "HashDictionary.hpp"


using Interval = Pair<int, int>;
using Count = size_t;

size_t HashInterval(const Interval &interval) {
    return static_cast<size_t>(interval.first) + static_cast<size_t>(interval.second);
}

std::vector<Interval> GenerateKeys(int count) {
    std::vector<Interval> keys;
    keys.reserve(count);

    for (int i = 0; i < count; i++) {
        keys.push_back({i, i + 1});
    }

    return keys;
}

double MeasureBuild(IDictionary<Interval, Count> &dictionary, const std::vector<Interval> &keys) {
    auto start = std::chrono::steady_clock::now();

    for (const auto &key : keys) {
        dictionary.Add(key, 0);
    }

    auto end = std::chrono::steady_clock::now();

    return std::chrono::duration<double, std::milli>(end - start).count();
}

void CheckDictionary(const IDictionary<Interval, Count> &dictionary, const std::vector<Interval> &keys) {
    if (dictionary.GetSize() != keys.size())
        throw std::logic_error("Invalid dictionary size");

    for (const auto &key : keys) {
        if (!dictionary.ContainsKey(key) || dictionary.Get(key) != 0)
            throw std::logic_error("Invalid dictionary key");
    }
}

double Median(std::vector<double> times) {
    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
}

void RunBenchmark(const std::vector<Interval> &keys, const std::string &order, std::ofstream &file) {
    std::vector<double> tree_times;
    std::vector<double> hash_times;

    const int repeats = 5;

    for (int i = 0; i < repeats; i++) {
        TreeDictionary<Interval, Count> tree;
        HashDictionary<Interval, Count> hash(4, HashInterval);

        tree_times.push_back(MeasureBuild(tree, keys));
        hash_times.push_back(MeasureBuild(hash, keys));

        CheckDictionary(tree, keys);
        CheckDictionary(hash, keys);
    }

    double tree_time = Median(tree_times);
    double hash_time = Median(hash_times);

    std::cout << keys.size() << "\t";
    std::cout << order << "\t";
    std::cout << tree_time << "\t";
    std::cout << hash_time << "\t";

    file << keys.size() << "," << order << "," << tree_time  << "," << hash_time << "\n";
}

int main()
{
    std::ofstream file("result.csv");

    if (!file.is_open()) {
        std::cerr << "Cannot open results.csv\n";
        return 1;
    }

    file << "Count,Order,AVL_ms,HashTable_ms\n";
    std::cout << std::fixed << std::setprecision(6);
    file << std::fixed << std::setprecision(6);

    std::cout << "Count\tOrder\tAVL (ms)\t HashTable (ms)\n";

    std::mt19937 generator(52);

    for (int count : {100, 1000, 10'000, 100'000}) {
        auto keys = GenerateKeys(count);
        
        RunBenchmark(keys, "Ascending", file);

        std::reverse(keys.begin(), keys.end());

        RunBenchmark(keys, "Descending", file);

        std::shuffle(keys.begin(), keys.end(), generator);

        RunBenchmark(keys, "Random", file);
    }

    std::cout << "\nResults saved to result.csv\n";

    return 0;
}





