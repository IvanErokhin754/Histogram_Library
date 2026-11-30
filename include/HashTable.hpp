#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include "DynamicArray.hpp"
#include "LinkedList.hpp"
#include "Pair.hpp"
#include <utility> // std::move

template<typename Key, typename Value>
class HashTable {
private:
    using Entry = Pair<Key, Value>;
    using Bucket = LinkedList<Entry>;
    using HashFunction = size_t (*)(const Key&);

    DynamicArray<Bucket> buckets;
    size_t size;
    size_t bucket_count;
    size_t min_bucket_count;

    static constexpr double MAX_LOAD = 0.75;
    static constexpr double MIN_LOAD = 0.25;

    HashFunction hash;

    void Expand() {
        Rehash(bucket_count * 2);
    }

    void Shrink() {
        if (bucket_count <= min_bucket_count)
            return;

        if (bucket_count / 2 >= min_bucket_count)
            Rehash(bucket_count / 2);
        else
            Rehash(min_bucket_count);
    }

    

public:
    HashTable(size_t bucket_count_, HashFunction hash_) : size(0), bucket_count(bucket_count_), min_bucket_count(bucket_count_), hash(hash_) {
        if (bucket_count == 0 || hash_ == nullptr)
            throw std::invalid_argument("Invalid arguments");
        
        buckets.Resize(bucket_count);
    }

    void Add(const Key &key, const Value &value) {
        if (ContainsKey(key)) {
            throw std::logic_error("Add() : Duplicate key");
        }
        
        size_t index = hash(key) % bucket_count;

        buckets[index].Append(Entry(key, value));
        size++;

        if (GetLoadFactor() > MAX_LOAD) {
            Expand();
        }
    }

    const Value& Get(const Key &key) const {
        if (buckets.GetSize() == 0) {
            throw std::logic_error("Get() : Table is empty");
        }

        size_t index = hash(key) % bucket_count;

        for (const auto &entry : buckets[index]) {
            if (entry.first == key)
                return entry.second;
        }

        throw std::out_of_range("Get() : Key not found");
    }

    void Set(const Key &key, const Value &value) {
        size_t index = hash(key) % bucket_count;

        for (auto &entry : buckets[index]) {
            if (entry.first == key) {
                entry.second = value;
                return;
            }
        }

        throw std::out_of_range("Set() : key not found");
    }

    size_t GetSize() const {
        return size;
    }

    size_t GetBucketCount() const {
        return bucket_count;
    }

    void Clear() {
        DynamicArray<Bucket> new_buckets(min_bucket_count);

        buckets = std::move(new_buckets);

        size = 0;
        bucket_count = min_bucket_count;
    }

    bool ContainsKey(const Key &key) const {
        size_t index = hash(key) % bucket_count;

        for (const auto &entry : buckets[index]) {
            if (entry.first == key)
                return true;
        }

        return false;
    }

    void Remove(const Key &key) {    
        size_t index = hash(key) % bucket_count;
        size_t i = 0;

        for (auto &entry : buckets[index]) {
            if (entry.first == key) {
                buckets[index].RemoveAt(i);
                size--;

                if (GetLoadFactor() < MIN_LOAD) {
                    Shrink();
                }

                return;
            }

            i++;
        }

        throw std::out_of_range("Remove() : key not found");
    }

    double GetLoadFactor() const {
        return static_cast<double>(size) / bucket_count;
    }

    void Rehash(size_t new_bucket_count) {
        if (new_bucket_count == 0)
            throw std::invalid_argument("Rehash() : new bucket size is zero");
        DynamicArray<Bucket> new_buckets;
        new_buckets.Resize(new_bucket_count);

        size_t index;
        for (size_t i = 0; i < bucket_count; i++) {
            for (const auto &entry : buckets[i]) {
                index = hash(entry.first) % new_bucket_count;
                new_buckets[index].Append(entry);
            }
        }

        buckets = std::move(new_buckets);
        bucket_count = new_bucket_count;
    }

};

#endif /* HASH_TABLE_HPP */
