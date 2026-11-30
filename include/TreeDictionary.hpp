#ifndef TREE_DICTIONARY_HPP
#define TREE_DICTIONARY_HPP

#include "IDictionary.hpp"
#include "BinaryTree.hpp"

template<typename Key, typename Value>
class TreeDictionary : public IDictionary<Key, Value> {
private:
    BinaryTree<Key, Value> tree;
public:
    TreeDictionary() : tree() {}

    bool ContainsKey(const Key &key) const override {
        return tree.Find(key) != nullptr;
    }
    
    void Add(const Key &key, const Value &value) override {
        if (ContainsKey(key)) {
            throw std::logic_error("Ключ уже существует");
        }

        tree.Insert(key, value);
    }

    const Value& Get(const Key &key) const override {
        auto node = tree.Find(key);

        if (node == nullptr) {
            throw std::logic_error("Ключ не найден");
        }

        return node->value;
    }

    void Set(const Key &key, const Value &value) override {
        auto node = tree.Find(key);

        if (node == nullptr) {
            throw std::out_of_range("Key not found");
        }

        node->value = value;
    }

    void Remove(const Key &key) override {
        tree.Remove(key);
    }

    size_t GetSize() const override {
        return tree.GetSize();
    }
};

#endif /* TREE_DICTIONARY_HPP */
