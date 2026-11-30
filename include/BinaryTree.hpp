#ifndef D86E6583_51BC_40AD_9B94_AE16A5D395C5
#define D86E6583_51BC_40AD_9B94_AE16A5D395C5
#ifndef BINARY_TREE_HPP
#define BINARY_TREE_HPP

#include <iostream>
#include <stdexcept>
#include <utility>
#include <algorithm>
#include <string>
#include <type_traits>
#include <memory>
#include <cctype>
#include <vector>
#include "Stack.hpp"
#include "IEnumerable.hpp"

template<typename K, typename V = void>
struct Node {
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> right;
    std::weak_ptr<Node> parent;

    K key;
    V value;
    int height;

    Node(const K &key_, const V &value_) : left(nullptr), right(nullptr), parent(), key(key_), value(value_), height(0) {}
};

template<typename K>
struct Node<K, void> {
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> right;
    std::weak_ptr<Node> parent;
    K key;
    int height;

    Node(const K &key_) : left(nullptr), right(nullptr), parent(), key(key_), height(0) {}
};

template<typename K, typename V = void>
class BinaryTree : public IEnumerable<K> {
private:
    using NodeType = Node<K,V>;
    using NodePtr = std::shared_ptr<NodeType>;

    static void InOrder(const NodePtr& node, std::vector<NodePtr>& nodes) {
        if (!node)
            return;
        
        InOrder(node->left, nodes);
        nodes.push_back(node);
        InOrder(node->right, nodes);
    }

    NodePtr CopyNode(const NodePtr& node) const {
        if constexpr (std::is_void_v<V>) {
            return std::make_shared<NodeType>(node->key);
        }
        else {
            return std::make_shared<NodeType>(node->key, node->value);
        }
    }

    void Transplant(NodePtr old_node, NodePtr new_node) {
        auto parent = old_node->parent.lock();

        if (new_node)
            new_node->parent = parent;

        if (old_node == root)
            root = new_node;
        else if (parent && parent->left == old_node)
            parent->left = new_node;
        else if (parent && parent->right == old_node)
            parent->right = new_node;
    }

    NodePtr root;
    size_t size;

public:
    class TreeEnumerator : public IEnumerator<K> {
        private:
            std::vector<NodePtr> nodes;
            size_t index = 0;

        public:
            TreeEnumerator(std::vector<NodePtr> order) : nodes(std::move(order)) {}

            bool HasNext() const override {
                return index < nodes.size();
            }

            const K& Next() override {
                if (!HasNext())
                    throw std::out_of_range("Enumerator finished");

                return nodes[index++]->key;
            }
    };

    BinaryTree() : root(nullptr), size(0) {}
    BinaryTree(const BinaryTree& other) : root(nullptr), size(0) {
        try {
            if (other.root == nullptr)
                return;

            root = CopyNode(other.root);

            root->height = other.root->height;
            MakeTree(root, other.root);
            size = other.size;
        }
        catch(...) {
            root.reset();
            throw;
        }
    }
    BinaryTree(BinaryTree&& other) noexcept : root(std::move(other.root)), size(std::exchange(other.size, 0)) {}

    template<typename... Args>
    void Insert(const K& key, Args&&... args) {
        if (root == nullptr) {
            root = std::make_shared<NodeType>(key, std::forward<Args>(args)...);
            root->parent.reset();
            size++;
            return;
        }

        NodePtr current = root;
        while (current != nullptr) {
            if (key < current->key) {
                if (current->left == nullptr) {
                    current->left = std::make_shared<NodeType>(key, std::forward<Args>(args)...);
                    current->left->parent = current;
                    size++;
                    NodePtr tmp_current = current;
                    while (tmp_current != nullptr) {
                        NodePtr old_parent = tmp_current->parent.lock();
                        RebalanceAt(tmp_current);
                        tmp_current = old_parent;
                    }
                    return;
                }
                current = current->left;
            }

            else if (key > current->key) {
                if (current->right == nullptr) {
                    current->right = std::make_shared<NodeType>(key, std::forward<Args>(args)...);
                    current->right->parent = current;
                    size++;
                    UpdateHeight(current->right);
                    NodePtr tmp_current = current;
                    while (tmp_current != nullptr) {
                        NodePtr old_parent = tmp_current->parent.lock();
                        RebalanceAt(tmp_current);
                        tmp_current = old_parent;
                    }
                    return;
                }
                current = current->right;
            }

            else return;
        }
    }

    NodePtr Find(const K& key) const {
        NodePtr current = root;

        while (current != nullptr) {
            if (current->key > key) {
                current = current->left;
            }
            else if (current->key < key) {
                current = current->right;
            }
            else
                return current;
        }

        return nullptr;
    }

    void Remove(const K& key) {
        NodePtr current = Find(key);

        if (!current)
            throw std::out_of_range("Remove : subtree don't have node with this value");

        if (current->left && current->right) {
            NodePtr successor = Successor(current);
            current->key = successor->key;

            if constexpr (!std::is_void_v<V>)
                current->value = successor->value;

            current = successor;
        }

        NodePtr parent = current->parent.lock();
        NodePtr child = current->left ? current->left : current->right;
        Transplant(current, child);

        current->left.reset();
        current->right.reset();
        current->parent.reset();

        while (parent) {
            NodePtr old_parent = parent->parent.lock();
            RebalanceAt(parent);
            parent = old_parent;
        }

        size--;
    }

    NodePtr Successor(NodePtr root) const {
        if (root == nullptr)
            throw std::logic_error("Successor: subtree is empty");

        NodePtr current = root;
        current = current->right;

        if (current == nullptr) {
            return nullptr;
        }

        while (current->left != nullptr) {
            current = current->left;
        }

        return current;
    }

    bool Contains(const K& value) const {
        if (root == nullptr)
            return false;

        NodePtr current = root;

        while (current != nullptr) {
            if (current->key == value)
                return true;

            else if (current->key < value)
                current = current->right;

            else
                current = current->left;
        }

        return false;
    }

    bool CompareSubtrees(const NodePtr& a, const NodePtr& b) const {
        if (a == nullptr && b == nullptr)
            return true;
        else if (a == nullptr && b != nullptr)
            return false;
        else if (a != nullptr && b == nullptr)
            return false;
        else if (a->key != b->key)
            return false;
        if constexpr (!std::is_void_v<V>) {
            if (a->value != b->value)
                return false;
        }

        return (CompareSubtrees(a->left, b->left) && CompareSubtrees(a->right, b->right));

    }

    bool ContainsSubtree(const BinaryTree &other) const {
        if (other.root == nullptr)
            return true;
        NodePtr this_subtree = Find(other.root->key);
        if (this_subtree == nullptr)
            return false;

        return CompareSubtrees(this_subtree, other.root);
    }

    NodePtr GetRoot() const {
        return root;
    }

    void UpdateHeight(const NodePtr &node) {
        if (!node) 
            return;
        
        node->height = std::max(GetHeight(node->left), GetHeight(node->right)) + 1;
    }

    BinaryTree& operator=(BinaryTree other) {
        std::swap(size, other.size);
        std::swap(root, other.root);
        return *this;
    }

    int GetBalanceFactor(const NodePtr& node) const {
        if (node == nullptr)
            return 0;
        return GetHeight(node->left) - GetHeight(node->right);
    }

    NodePtr RotateRight(NodePtr node) {
        if (node == nullptr || node->left == nullptr)
            return node;

        NodePtr new_root = node->left;
        new_root->parent = node->parent;

        NodePtr temp = new_root->right;
        if (temp != nullptr)
            temp->parent = node;

        node->parent = new_root;
        node->left = temp;

        new_root->right = node;

        UpdateHeight(node);

        return new_root;
    }

    NodePtr RotateLeft(NodePtr node) {
        if (node == nullptr || node->right == nullptr)
            return node;

        NodePtr new_root = node->right;
        new_root->parent = node->parent;

        NodePtr temp = new_root->left;
        if (temp != nullptr)
            temp->parent = node;

        node->parent = new_root;
        node->right = temp;

        new_root->left = node;

        UpdateHeight(node);
        UpdateHeight(new_root);

        return new_root;
    }

    NodePtr Rebalance(NodePtr node) {
        if (GetBalanceFactor(node) > 1) {
            if (GetBalanceFactor(node->left) >= 0) {
                return RotateRight(node);
            }
            else {
                node->left = RotateLeft(node->left);
                return RotateRight(node);
            }
        }

        else if (GetBalanceFactor(node) < -1) {
            if (GetBalanceFactor(node->right) > 0) {
                node->right = RotateRight(node->right);
                return RotateLeft(node);
            }
            else {
                return RotateLeft(node);
            }
        }

        return node;
    }

    void RebalanceAt(NodePtr current) {
        NodePtr parent = current->parent.lock();

        UpdateHeight(current);

        NodePtr new_root = Rebalance(current);

        if (parent == nullptr)
            root = new_root;
        else if (parent->left == current)
            parent->left = new_root;
        else
            parent->right = new_root;

        UpdateHeight(new_root);
    }

    void MakeTree(const NodePtr& node, const NodePtr& other_tree_node) const {
        if (other_tree_node->left == nullptr && other_tree_node->right == nullptr) {
            return;
        }

        if (other_tree_node->left) {
            node->left = CopyNode(other_tree_node->left);

            node->left->parent = node;
            node->left->height = other_tree_node->left->height;
            MakeTree(node->left, other_tree_node->left);
        }

        if (other_tree_node->right) {
            node->right = CopyNode(other_tree_node->right);

            node->right->parent = node;
            node->right->height = other_tree_node->right->height;
            MakeTree(node->right, other_tree_node->right);
        }
    }

    BinaryTree ExtractSubtree(const NodePtr& node) const {
        if (node == nullptr)
            return BinaryTree();

        BinaryTree subtree;
        subtree.root = CopyNode(node);
        subtree.root->height = node->height;

        MakeTree(subtree.root, node);

        subtree.size = CountNodes(node);

        return subtree;
    }

    int CountNodes(const NodePtr& root) const {
        if (root == nullptr)
            return 0;
        return 1 + CountNodes(root->right) + CountNodes(root->left);
    }

    bool IsEmpty() const {
        if (size == 0 && root == nullptr)
            return true;
        return false;
    }

    size_t GetSize() const {
        return size;
    }

    int GetHeight(const NodePtr& node) const {
        if (node == nullptr)
            return -1;
        return node->height;
    }

    BinaryTree Where(bool (*predicate)(const K&)) const {
        if (predicate == nullptr)
            throw std::invalid_argument("Where: Function is null");
        BinaryTree result;
        Stack<NodePtr> stack;
        NodePtr current = root;

        while (current != nullptr || !stack.IsEmpty()) {
            if (current != nullptr) {
                stack.Push(current);
                current = current->left;
            }
            else {
                current = stack.Get();
                stack.Pop();

                if (predicate(current->key)) {
                    if constexpr (std::is_void_v<V>) {
                        result.Insert(current->key);
                    }
                    else {
                        result.Insert(current->key, current->value);
                    }
                }

                current = current->right;
            }
        }

        return result;
    }

    BinaryTree Map(K (*func)(const K&)) const {
        if (func == nullptr)
            throw std::invalid_argument("Map: Function is null");
        BinaryTree result;
        Stack<NodePtr> stack;
        NodePtr current = root;

        while (current != nullptr || !stack.IsEmpty()) {
            if (current != nullptr) {
                stack.Push(current);
                current = current->left;
            }
            else {
                current = stack.Get();
                stack.Pop();
                if constexpr (std::is_void_v<V>) {
                    result.Insert(func(current->key));
                }
                else {
                    result.Insert(func(current->key), current->value);
                }

                current = current->right;
            }
        }

        return result;
    }

    K Reduce(K (*func)(const K&, K), K initial) const {
        if (func == nullptr)
            throw std::invalid_argument("Reduce: Function is null");
        K result = initial;

        Stack<NodePtr> stack;
        NodePtr current = root;

        while (current != nullptr || !stack.IsEmpty()) {
            if (current != nullptr) {
                stack.Push(current);
                current = current->left;
            }
            else {
                current = stack.Get();
                stack.Pop();
                result = func(current->key, result);
                current = current->right;
            }
        }

        return result;
    }

    BinaryTree FromString(std::string &str) const {
        BinaryTree result_tree;
        size_t pos = 0;
        NodePtr new_root = Deserialize(str, pos, nullptr);

        result_tree.root = new_root;
        result_tree.size = CountNodes(new_root);

        return result_tree;
    }

    NodePtr Deserialize(const std::string& str, size_t& pos, NodePtr parent) const {
        if (pos >= str.size())
            throw std::invalid_argument("position larger than size of string");

        if (str[pos] == '#') {
            pos++;
            return nullptr;
        }

        size_t start = pos;
        if (str[pos] == '-')
            pos++;
        size_t digits = pos;

        while (pos < str.size() &&
               std::isdigit(static_cast<unsigned char>(str[pos])))
            pos++;

        if (pos == digits)
            throw std::invalid_argument("Expected integer key");

        K value = std::stoi(str.substr(start, pos - start));

        NodePtr node = std::make_shared<NodeType>(value);
        node->parent = parent;

        if (pos >= str.size() || str[pos++] != '(')
            throw std::invalid_argument("Expected '('");
        node->left = Deserialize(str, pos, node);

        if (pos >= str.size() || str[pos++] != ',')
            throw std::invalid_argument("Expected ','");
        node->right = Deserialize(str, pos, node);

        if (pos >= str.size() || str[pos++] != ')')
            throw std::invalid_argument("Expected ')'");

        node->height = 1 + std::max(GetHeight(node->left), GetHeight(node->right));
        return node;
    }

    std::string ToString() const {
        std::string result;
        Serialize(root, result);
        return result;
    }

    void Serialize(const NodePtr& node, std::string &result) const {
        if (node == nullptr) {
            result += "#";
            return;
        }

        result += std::to_string(node->key);
        result += "(";

        Serialize(node->left, result);
        result += ",";
        Serialize(node->right, result);

        result += ")";
    }

    IEnumerator<K>* GetEnumerator(void (*traversal)(const NodePtr&, std::vector<NodePtr>&))  const {
        if (!traversal)
            throw std::invalid_argument("Empty traversal");

        std::vector<NodePtr> nodes;

        nodes.reserve(size);
        
        traversal(root, nodes);

        return new TreeEnumerator(std::move(nodes));
    }

    IEnumerator<K>* GetEnumerator() const override {
        return GetEnumerator(InOrder);
    }

    void Clear() {
        root.reset();
        size = 0;
    }

    ~BinaryTree() = default;
};

#endif /* BINARY_TREE_HPP */


#endif /* D86E6583_51BC_40AD_9B94_AE16A5D395C5 */
