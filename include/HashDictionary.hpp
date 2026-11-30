#ifndef HASH_DICTIONARY_HPP
#define HASH_DICTIONARY_HPP

#include "IDictionary.hpp"
#include "HashTable.hpp"

template<typename Key, typename Value>
class HashDictionary : public IDictionary<Key, Value> {
private:
    HashTable<Key, Value> table;

public:
    HashDictionary(size_t bucket_count, size_t (*hash)(const Key&)) : table(bucket_count, hash) {}
    bool ContainsKey(const Key &key) const override {
        return table.ContainsKey(key);
    } 

    void Add(const Key &key, const Value &value) override {
        table.Add(key, value);
    }

    const Value& Get(const Key &key) const override {
        return table.Get(key);
    }

    void Set(const Key &key, const Value &value) override {
        table.Set(key, value);
    }

    void Remove(const Key &key) override {
        table.Remove(key);
    }

    size_t GetSize() const override {
        return table.GetSize();
    }
};

#endif /* HASH_DICTIONARY_HPP */
