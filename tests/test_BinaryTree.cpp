#include <gtest/gtest.h>
#include "BinaryTree.hpp"
#include <vector>
#include <utility>

bool IsEven(const int &x) {
    return x % 2 == 0;
}

bool IsNone(const int &x) {
    return false;
}

bool IsAll(const int &x) {
    return true;
}

int Square(const int &x) {
    return x * x;
}

int Identity(const int &x) {
    return x;
}

int Constant(const int &x) {
    return 42;
}

int Negate(const int &x) {
    return -x;
}

int Sum(const int& x, int accumulator) {
    return accumulator + x;
}

int Mult(const int& x, int accumulator) {
    return accumulator * x;
}

void ExpectNineNodeTree(const BinaryTree<int>& tree) {
    EXPECT_FALSE(tree.IsEmpty());
    EXPECT_EQ(tree.GetSize(), 9u);

    std::vector<int> values = {10, 5, 20, 3, 7, 6, 8, 15, 25};

    for (int value : values) {
        EXPECT_TRUE(tree.Contains(value));
    }
}


TEST(BinaryTreeTest, EmptyTree) {
    BinaryTree<int> tree;

    EXPECT_EQ(tree.GetSize(), 0u);
    EXPECT_TRUE(tree.IsEmpty());

    EXPECT_FALSE(tree.Find(20));
}

TEST(BinaryTreeTest, Insert) {
    BinaryTree<int> tree;

    tree.Insert(10);
    tree.Insert(20);
    tree.Insert(5);
    tree.Insert(3);

    EXPECT_EQ(tree.GetSize(), 4u);

    EXPECT_NE(tree.Find(10), nullptr);
    EXPECT_NE(tree.Find(20), nullptr);
    EXPECT_NE(tree.Find(5), nullptr);
    EXPECT_NE(tree.Find(3), nullptr);

    auto root = tree.GetRoot();
    
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->left->left, nullptr);
    ASSERT_NE(root->right, nullptr);


    EXPECT_EQ(root->key, 10);
    EXPECT_EQ(root->left->key, 5);
    EXPECT_EQ(root->left->left->key, 3);
    EXPECT_EQ(root->right->key, 20);

    EXPECT_TRUE(root->parent.expired());
    EXPECT_EQ(root->left->parent.lock(), root);
    EXPECT_EQ(root->right->parent.lock(), root);
}

TEST(BinaryTreeTest, DuplicateInsert) {
    BinaryTree<int> tree;

    tree.Insert(10);
    tree.Insert(5);
    
    EXPECT_EQ(tree.GetSize(), 2u);

    auto before = tree.Find(5);
    tree.Insert(5);

    EXPECT_EQ(tree.Find(5), before);
    EXPECT_EQ(tree.GetSize(), 2u);

    auto root = tree.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);

    EXPECT_EQ(root->left->left, nullptr);
    EXPECT_EQ(root->right, nullptr); 
}

TEST(BinaryTreeTest, CopyEmptyTree) {
    BinaryTree<int> tree;
    BinaryTree<int> tree2(tree);

    EXPECT_TRUE(tree2.IsEmpty());
    EXPECT_EQ(tree2.GetSize(), 0u);
    EXPECT_EQ(tree2.GetRoot(), nullptr);
}

TEST(BinaryTreeTest, CopyAssignmentEmptyTree) {
    BinaryTree<int> tree;
    BinaryTree<int> tree2;
    tree2.Insert(10);
    tree2.Insert(20);
    tree2.Insert(123);
    tree2.Insert(101);

    tree2 = tree; 

    EXPECT_EQ(tree2.GetSize(), 0u);
    EXPECT_EQ(tree2.GetRoot(), nullptr);
    EXPECT_TRUE(tree2.IsEmpty());
}

TEST(BinaryTreeTest, MoveEmptyTree) {
    BinaryTree<int> tree;
    BinaryTree<int> tree2(std::move(tree));

    EXPECT_TRUE(tree2.IsEmpty());
    EXPECT_EQ(tree2.GetSize(), 0u);
    EXPECT_EQ(tree2.GetRoot(), nullptr);

    EXPECT_TRUE(tree.IsEmpty());
    EXPECT_EQ(tree.GetSize(), 0u);
    EXPECT_EQ(tree.GetRoot(), nullptr);
}

TEST(BinaryTreeTest, CopyConstructor) {
    BinaryTree<int> tree;
    std::vector nodes = {10, 5, 20, 3, 7, 6, 8, 15, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> tree2(tree);

    EXPECT_NE(tree.GetRoot(), tree2.GetRoot());
    EXPECT_NE(tree.Find(5), tree2.Find(5));
    EXPECT_NE(tree.Find(6), tree2.Find(6));

    EXPECT_EQ(tree.GetSize(), tree2.GetSize());
    ExpectNineNodeTree(tree2);
}

TEST(BinaryTreeTest, MoveConstructor) {
    BinaryTree<int> tree;

    std::vector nodes = {10, 5, 20, 3, 7, 6, 8, 15, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    auto old_root = tree.GetRoot();

    BinaryTree<int> tree2(std::move(tree));

    EXPECT_TRUE(tree.IsEmpty());
    EXPECT_EQ(tree.GetRoot(), nullptr);
    EXPECT_EQ(tree.GetSize(), 0u);

    auto root = tree2.GetRoot();
    EXPECT_EQ(old_root, root);
    ExpectNineNodeTree(tree2);
}

TEST(BinaryTreeTest, CopyAssignment) {
    BinaryTree<int> tree;
    std::vector nodes = {10, 5, 20, 3, 7, 6, 8, 15, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> tree2;
    tree2.Insert(100);
    tree2.Insert(200);
    tree2.Insert(300);

    tree2 = tree;
    
    EXPECT_EQ(tree2.Find(100), nullptr);
    EXPECT_EQ(tree2.Find(200), nullptr);
    EXPECT_EQ(tree2.Find(300), nullptr);

    EXPECT_FALSE(tree.IsEmpty());
    EXPECT_NE(tree.GetRoot(), nullptr);
    EXPECT_EQ(tree.GetSize(), 9u);
    EXPECT_NE(tree.GetRoot(), tree2.GetRoot());

    ExpectNineNodeTree(tree2);
}

TEST(BinaryTreeTest, MoveAssignment) {
    BinaryTree<int> tree;
    std::vector nodes = {10, 5, 20, 3, 7, 6, 8, 15, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }
    auto old_root = tree.GetRoot();

    BinaryTree<int> tree2;

    tree2.Insert(100);
    tree2.Insert(200);
    tree2.Insert(300);

    tree2 = std::move(tree);

    EXPECT_EQ(tree2.Find(100), nullptr);
    EXPECT_EQ(tree2.Find(200), nullptr);
    EXPECT_EQ(tree2.Find(300), nullptr);

    EXPECT_EQ(tree.GetRoot(), nullptr);
    EXPECT_EQ(tree.GetSize(), 0u);
    EXPECT_TRUE(tree.IsEmpty());

    EXPECT_EQ(old_root, tree2.GetRoot());
    
    ExpectNineNodeTree(tree2);
}

TEST(BinaryTreeTest, SelfAssignment) {
    BinaryTree<int> tree;
    std::vector nodes = {10, 5, 20, 3, 7, 6, 8, 15, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }
    tree = tree;

    ExpectNineNodeTree(tree);
}

TEST(BinaryTreeTest, SelfMoveAssignment) {
    BinaryTree<int> tree;
    std::vector nodes = {10, 5, 20, 3, 7, 6, 8, 15, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }
    tree = std::move(tree);

    ExpectNineNodeTree(tree);
}

TEST(BinaryTreeTest, FindAndContains) {
    BinaryTree<int> tree;
    std::vector nodes = {10, 5, 20, 3, 7, 6, 8, 15, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    for (auto node : nodes) {
        auto found = tree.Find(node);

        ASSERT_NE(found, nullptr);
        EXPECT_EQ(found->key, node);
        EXPECT_TRUE(tree.Contains(node));
    }

    EXPECT_EQ(tree.GetSize(), 9u);

    EXPECT_EQ(tree.Find(100), nullptr);
    EXPECT_FALSE(tree.Contains(-100));
}

TEST(BinaryTreeTest, RemoveLeaf) {
    BinaryTree<int> tree;
    std::vector nodes = {10, 5, 20, 3, 7, 6};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    tree.Remove(6);

    EXPECT_EQ(tree.GetSize(), 5u);

    auto root = tree.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);
    ASSERT_NE(root->left->left, nullptr);
    ASSERT_NE(root->right->right, nullptr);

    EXPECT_EQ(root->key, 7);
    EXPECT_EQ(root->left->key, 5);
    EXPECT_EQ(root->right->key, 10);
    EXPECT_EQ(root->left->left->key, 3);
    EXPECT_EQ(root->right->right->key, 20);
}

TEST(BinaryTreeTest, RemoveOneLeftChild) {
    BinaryTree<int> tree;
    std::vector nodes = {10, 5, 20, 3};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    tree.Remove(5);

    EXPECT_EQ(tree.GetSize(), 3u);
    EXPECT_EQ(tree.Find(5), nullptr);

    auto root = tree.GetRoot();
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_EQ(root->key, 10);
    EXPECT_EQ(root->right->key, 20);
    EXPECT_EQ(root->left->key, 3);
    EXPECT_EQ(root->left->parent.lock(), root);
    EXPECT_EQ(root->right->parent.lock(), root);
    EXPECT_EQ(root->left->left, nullptr);
}

TEST(BinaryTreeTest, RemoveOneRightChild) {
    BinaryTree<int> tree;
    std::vector<int> nodes = {10, 5, 20, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    tree.Remove(20);

    EXPECT_EQ(tree.GetSize(), 3u);
    EXPECT_EQ(tree.Find(20), nullptr);

    auto root = tree.GetRoot();
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_EQ(root->key, 10);
    EXPECT_EQ(root->left->key, 5);
    EXPECT_EQ(root->right->key, 25);
    EXPECT_EQ(root->right->right, nullptr);
    
    EXPECT_EQ(root->right->parent.lock(), root);
}

TEST(BinaryTreeTest, RemoveTwoChildren) {
    BinaryTree<int> tree;
    std::vector<int> nodes = {10, 5, 20, 3, 7, 15, 25};

    for (auto node : nodes) {
        tree.Insert(node);
    }

    tree.Remove(10);

    EXPECT_EQ(tree.GetSize(), 6u);
    EXPECT_EQ(tree.Find(10), nullptr);

    auto root = tree.GetRoot();
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);
    ASSERT_NE(root->left->left, nullptr);
    ASSERT_NE(root->left->right, nullptr);
    ASSERT_NE(root->right->right, nullptr);

    EXPECT_EQ(root->key, 15);
    EXPECT_EQ(root->left->key, 5);
    EXPECT_EQ(root->left->left->key, 3);
    EXPECT_EQ(root->left->right->key, 7);
    EXPECT_EQ(root->right->key, 20);
    EXPECT_EQ(root->right->right->key, 25);

    EXPECT_EQ(root->right->left, nullptr);

    EXPECT_TRUE(root->parent.expired());
    EXPECT_EQ(root->left->parent.lock(), root);
    EXPECT_EQ(root->right->parent.lock(), root);
    EXPECT_EQ(root->right->right->parent.lock(), root->right);
}

TEST(BinaryTreeTest, RemoveRootWithChild) {
    BinaryTree<int> tree;

    tree.Insert(10);
    tree.Insert(5);

    tree.Remove(10);

    ASSERT_NE(tree.GetRoot(), nullptr);
    EXPECT_EQ(tree.GetRoot()->key, 5);
    EXPECT_TRUE(tree.GetRoot()->parent.expired());
    EXPECT_EQ(tree.GetSize(), 1u);
}

TEST(BinaryTreeTest, RemoveRootWithoutChild) {
    BinaryTree<int> tree;
    tree.Insert(10);

    tree.Remove(10);

    EXPECT_EQ(tree.GetSize(), 0u);
    EXPECT_EQ(tree.Find(10), nullptr);
    EXPECT_EQ(tree.GetRoot(), nullptr);
    EXPECT_TRUE(tree.IsEmpty());
}

TEST(BinaryTreeTest, RemoveNonExistent) {
    BinaryTree<int> tree;
    std::vector<int> nodes = {10, 5, 20, 3};

    for (auto node : nodes) {
        tree.Insert(node);
    }
    EXPECT_THROW(tree.Remove(6), std::logic_error);
    EXPECT_EQ(tree.GetSize(), 4u);
    EXPECT_TRUE(tree.Contains(10));
    EXPECT_TRUE(tree.Contains(5));
    EXPECT_TRUE(tree.Contains(20));
    EXPECT_TRUE(tree.Contains(3));
}

TEST(BinaryTreeTest, RemoveNonExistentEmptyTree) {
    BinaryTree<int> tree;

    EXPECT_THROW(tree.Remove(123), std::logic_error);
    EXPECT_EQ(tree.GetSize(), 0u);
}

TEST(BinaryTreeTest, CopyIndependence) {
    BinaryTree<int> tree;
    BinaryTree<int> tree2;
    std::vector nodes = {10, 5, 20, 3, 7, 6, 8, 15, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    tree2 = tree;
 
    tree.Remove(7);

    EXPECT_NE(tree.GetRoot(), tree2.GetRoot());
    EXPECT_EQ(tree.GetSize(), 8u);
    EXPECT_EQ(tree2.GetSize(), 9u);

    EXPECT_FALSE(tree.Contains(7));
    EXPECT_TRUE(tree2.Contains(7));
}

TEST(BinaryTreeTest, ClearTree) {
    BinaryTree<int> tree;
    std::vector<int> nodes = {50, 30, 80, 60, 90, 70, 65, 75, 68};

    for (auto node : nodes) {
        tree.Insert(node);
    }
    tree.Clear();

    EXPECT_EQ(tree.GetSize(), 0u);
    EXPECT_EQ(tree.GetRoot(), nullptr);
    EXPECT_TRUE(tree.IsEmpty());
    EXPECT_EQ(tree.Find(50), nullptr);

    tree.Clear();

    tree.Insert(10);

    ASSERT_NE(tree.GetRoot(), nullptr);
    EXPECT_EQ(tree.GetRoot()->key, 10);
    EXPECT_NE(tree.Find(10), nullptr);
    EXPECT_EQ(tree.GetSize(), 1u);
}

TEST(BinaryTreeTest, WhereEven) {
    BinaryTree<int> tree;
    std::vector<int> nodes = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> temp = tree.Where(IsEven);

    EXPECT_EQ(temp.GetSize(), 5u);
    
    auto root = temp.GetRoot();

    EXPECT_EQ(root->key, 4);
    EXPECT_EQ(root->left->key, 2);
    EXPECT_EQ(root->right->key, 8);
    EXPECT_EQ(root->right->left->key, 6);
    EXPECT_EQ(root->right->right->key, 10);
}


TEST(BinaryTreeTest, WhereNone) {
    BinaryTree<int> tree;
    std::vector<int> nodes = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> temp = tree.Where(IsNone);

    EXPECT_EQ(temp.GetSize(), 0u);
    EXPECT_EQ(temp.GetRoot(), nullptr);
}

TEST(BinaryTreeTest, WhereAll) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {10, 5, 15, 20, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> temp = tree.Where(IsAll);

    EXPECT_EQ(temp.GetSize(), 5u);

    auto root = temp.GetRoot();
    EXPECT_EQ(root->key, 10);
    EXPECT_EQ(root->left->key, 5);
    EXPECT_EQ(root->right->key, 20);
    EXPECT_EQ(root->right->left->key, 15);
    EXPECT_EQ(root->right->right->key, 25);
}


TEST(BinaryTreeTest, MapSquare) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {10, 5, 15, 20, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> temp = tree.Map(Square);

    EXPECT_EQ(temp.GetSize(), 5u);

    auto root = temp.GetRoot();
    EXPECT_EQ(root->key, 10 * 10);
    EXPECT_EQ(root->left->key, 5 * 5);
    EXPECT_EQ(root->right->key, 20 * 20);
    EXPECT_EQ(root->right->left->key, 15 * 15);
    EXPECT_EQ(root->right->right->key, 25 * 25);
}

TEST(BinaryTreeTest, MapEmptyTree) {
    BinaryTree<int> tree;
    
    BinaryTree<int> temp = tree.Map(Square);

    EXPECT_EQ(temp.GetSize(), 0u);
    EXPECT_TRUE(temp.IsEmpty());
    EXPECT_EQ(temp.GetRoot(), nullptr);
}

TEST(BinaryTreeTest, MapIdentity) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {10, 5, 15, 20, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> temp = tree.Map(Identity);
    EXPECT_EQ(temp.GetSize(), 5u);

    auto root = temp.GetRoot();
    EXPECT_EQ(root->key, 10);
    EXPECT_EQ(root->left->key, 5);
    EXPECT_EQ(root->right->key, 20);
    EXPECT_EQ(root->right->left->key, 15);
    EXPECT_EQ(root->right->right->key, 25);
}


TEST(BinaryTreeTest, MapDuplicates) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {10, 5, 15, 20, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> temp = tree.Map(Constant);

    EXPECT_EQ(temp.GetSize(), 1u);
    EXPECT_EQ(temp.GetRoot()->key, 42);
}

TEST(BinaryTreeTest, MapNegative) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {10, 5, 15, 20, 25};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> temp = tree.Map(Negate);

    EXPECT_EQ(temp.GetSize(), 5u);
    auto root = temp.GetRoot();

    EXPECT_EQ(root->key, -10);
    EXPECT_EQ(root->left->key, -20);
    EXPECT_EQ(root->left->left->key, -25);
    EXPECT_EQ(root->left->right->key, -15);
    EXPECT_EQ(root->right->key, -5);
}

TEST(BinaryTreeTest, ReduceSum) {
    BinaryTree<int> tree;
    int sum = 0;
    std::vector<int> nodes = {10, 5, 15, 20, 25};
    for (auto node : nodes) {
        tree.Insert(node);
        sum += node;
    }

    int result = tree.Reduce(Sum, 0);

    EXPECT_EQ(result, sum);
}

TEST(BinaryTreeTest, ReduceMultiply) {
    BinaryTree<int> tree;
    int mult = 1;
    std::vector<int> nodes = {10, 5, 15, 20, 25};
    for (auto node : nodes) {
        tree.Insert(node);
        mult *= node;
    }

    int result = tree.Reduce(Mult, 1);

    EXPECT_EQ(result, mult);
}

TEST(BinaryTreeTest, ReduceEmptyTree) {
    BinaryTree<int> tree;

    int result = tree.Reduce(Mult, 1);

    EXPECT_EQ(result, 1);
}

TEST(BinaryTreeTest, ReduceInitialValue) {
    BinaryTree<int> tree;

    tree.Insert(10);
    tree.Insert(20);

    EXPECT_EQ(tree.Reduce(Sum, 100), 130);
}

TEST(BinaryTreeTest, InsertAVL_LL) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {30, 20, 10};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    EXPECT_EQ(tree.GetSize(), 3u);

    auto root = tree.GetRoot();
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_TRUE(root->parent.expired());
    EXPECT_EQ(root->left->parent.lock(), root);
    EXPECT_EQ(root->right->parent.lock(), root);

    EXPECT_EQ(root->key, 20);
    EXPECT_EQ(root->left->key, 10);
    EXPECT_EQ(root->right->key, 30);
}

TEST(BinaryTreeTest, InsertAVL_RR) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {10, 20, 30};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    EXPECT_EQ(tree.GetSize(), 3u);

    auto root = tree.GetRoot();
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_TRUE(root->parent.expired());
    EXPECT_EQ(root->left->parent.lock(), root);
    EXPECT_EQ(root->right->parent.lock(), root);

    EXPECT_EQ(root->key, 20);
    EXPECT_EQ(root->left->key, 10);
    EXPECT_EQ(root->right->key, 30);
}

TEST(BinaryTreeTest, InsertAVL_LR) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {30, 10, 20};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    EXPECT_EQ(tree.GetSize(), 3u);

    auto root = tree.GetRoot();
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_TRUE(root->parent.expired());
    EXPECT_EQ(root->left->parent.lock(), root);
    EXPECT_EQ(root->right->parent.lock(), root);

    EXPECT_EQ(root->key, 20);
    EXPECT_EQ(root->left->key, 10);
    EXPECT_EQ(root->right->key, 30);
}

TEST(BinaryTreeTest, InsertAVL_RL) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {10, 30, 20};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    EXPECT_EQ(tree.GetSize(), 3u);

    auto root = tree.GetRoot();
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);


    EXPECT_EQ(root->key, 20);
    EXPECT_EQ(root->left->key, 10);
    EXPECT_EQ(root->right->key, 30);
}

TEST(BinaryTreeTest, RemoveAVL_RebalanceLL) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {30, 20, 40, 10};

    for (auto node : nodes) {
        tree.Insert(node);
    }

    tree.Remove(40);

    EXPECT_EQ(tree.GetSize(), 3u);

    auto root = tree.GetRoot();
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_EQ(root->key, 20);
    EXPECT_EQ(root->left->key, 10);
    EXPECT_EQ(root->right->key, 30);

    EXPECT_TRUE(root->parent.expired());
    EXPECT_EQ(root->left->parent.lock(), root);
    EXPECT_EQ(root->right->parent.lock(), root);

    EXPECT_EQ(tree.GetHeight(root), 1);
    EXPECT_EQ(tree.GetHeight(root->left), 0);
    EXPECT_EQ(tree.GetHeight(root->right), 0);
    EXPECT_EQ(tree.GetBalanceFactor(root), 0);

    EXPECT_FALSE(tree.Contains(40));
}

TEST(BinaryTreeTest, RemoveAVL_SuccessorRebalance) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 60, 80, 90};

    for (auto value : nodes)
        tree.Insert(value);

    tree.Remove(50);

    auto root = tree.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->right, nullptr);
    ASSERT_NE(root->right->left, nullptr);
    ASSERT_NE(root->right->right, nullptr);

    EXPECT_EQ(root->key, 60);
    EXPECT_EQ(root->right->key, 80);
    EXPECT_EQ(root->right->left->key, 70);
    EXPECT_EQ(root->right->right->key, 90);

    EXPECT_EQ(tree.GetSize(), 6u);
    EXPECT_FALSE(tree.Contains(50));
    EXPECT_EQ(tree.GetBalanceFactor(root->right), 0);
}

TEST(BinaryTreeTest, RemoveAVL_ZeroBalanceChild) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {30, 20, 40, 10, 25};
    for (auto node : nodes)
        tree.Insert(node);

    tree.Remove(40);

    auto root = tree.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);
    ASSERT_NE(root->right->left, nullptr);

    EXPECT_EQ(root->key, 20);
    EXPECT_EQ(root->left->key, 10);
    EXPECT_EQ(root->right->key, 30);
    EXPECT_EQ(root->right->left->key, 25);

    EXPECT_EQ(tree.GetSize(), 4u);
    EXPECT_EQ(tree.GetBalanceFactor(root), -1);
}

TEST(BinaryTreeTest, ExtraсtSubtreeBasic) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> subtree = tree.ExtractSubtree(tree.GetRoot()->left);
    auto root = subtree.GetRoot();

    
    EXPECT_EQ(subtree.GetSize(), 3u);

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_EQ(root->key, 30);
    EXPECT_EQ(root->left->key, 20);
    EXPECT_EQ(root->right->key, 40);

    EXPECT_EQ(tree.GetSize(), 7u);
}

TEST(BinaryTreeTest, ExtractSubtreeDeepCopy) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> subtree = tree.ExtractSubtree(tree.GetRoot()->left);
    auto root = subtree.GetRoot();
    auto root2 = tree.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root2, nullptr);
    ASSERT_NE(root2->left, nullptr);
    ASSERT_NE(root2->left->left, nullptr);
    ASSERT_NE(root2->left->right, nullptr);

    EXPECT_NE(root, root2->left);
    EXPECT_NE(root->left, root2->left->left);
    EXPECT_NE(root->right, root2->left->right);
}

TEST(BinaryTreeTest, ExtractSubrtreeIndependence) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> subtree = tree.ExtractSubtree(tree.GetRoot()->left);

    subtree.Remove(20);

    EXPECT_EQ(tree.GetSize(), 7u);
    EXPECT_TRUE(tree.Contains(20));

    EXPECT_FALSE(subtree.Contains(20));
    EXPECT_EQ(subtree.GetSize(), 2u);
}

TEST(BinaryTreeTest, ExtractSubtreeParentAndHeight) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> subtree = tree.ExtractSubtree(tree.GetRoot()->left);

    auto root = subtree.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->right, nullptr);
    ASSERT_NE(root->left, nullptr);

    EXPECT_TRUE(root->parent.expired());
    EXPECT_EQ(root->left->parent.lock(), root);
    EXPECT_EQ(root->right->parent.lock(), root);

    EXPECT_EQ(root->height, 1);
    EXPECT_EQ(root->left->height, 0);
    EXPECT_EQ(root->right->height, 0);

    EXPECT_EQ(subtree.GetBalanceFactor(root), 0);
}

TEST(BinaryTreeTest, ExtractSubtreeNullptr) {
    BinaryTree<int> tree;
    BinaryTree<int> subtree = tree.ExtractSubtree(tree.GetRoot());

    EXPECT_EQ(subtree.GetSize(), 0u);
    EXPECT_EQ(subtree.GetRoot(), nullptr);
    EXPECT_TRUE(subtree.IsEmpty());
}

TEST(BinaryTreeTest, ExtractSubtreeRoot) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> subtree = tree.ExtractSubtree(tree.GetRoot());

    EXPECT_EQ(subtree.GetSize(), 7u);
    for (auto node : nodes) {
        EXPECT_TRUE(subtree.Contains(node));
        EXPECT_NE(subtree.Find(node), tree.Find(node));
    }
}

TEST(BinaryTreeTest, ExtractSubtreeLeaf) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> subtree = tree.ExtractSubtree(tree.GetRoot()->left->left);

    EXPECT_EQ(subtree.GetSize(), 1u);

    auto root = subtree.GetRoot();
    ASSERT_NE(root, nullptr);

    EXPECT_EQ(root->key, 20);
    EXPECT_EQ(root->right, nullptr);
    EXPECT_EQ(root->left, nullptr);
}

TEST(BinaryTreeTest, ContainsSubtreeExisting) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> tree2;
    nodes = {30, 20, 40};
    for (auto node : nodes) {
        tree2.Insert(node);
    }

    EXPECT_TRUE(tree.ContainsSubtree(tree2));
    EXPECT_EQ(tree.GetSize(), 7u);
    EXPECT_EQ(tree2.GetSize(), 3u);
}

TEST(BinaryTreeTest, ContainsSubtreeStructureMismatch) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> tree2;
    nodes = {30, 20};
    for (auto node : nodes) {
        tree2.Insert(node);
    }

    auto root = tree2.GetRoot();
    
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);

    EXPECT_FALSE(tree.ContainsSubtree(tree2));
    EXPECT_TRUE(tree.Contains(root->key));
    EXPECT_TRUE(tree.Contains(root->left->key));
}

TEST(BinaryTreeTest, ContainsSubtreeRight) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> tree2;
    nodes = {70, 60, 80};
    for (auto node : nodes) {
        tree2.Insert(node);
    }

    EXPECT_TRUE(tree.ContainsSubtree(tree2));
}

TEST(BinaryTreeTest, ContainsSubtreeLeaf) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> tree2;
    nodes = {20};
    for (auto node : nodes) {
        tree2.Insert(node);
    }

    EXPECT_TRUE(tree.ContainsSubtree(tree2));
}

TEST(BinaryTreeTest, ContainsSubtreeWholeTree) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> tree2;
    for (auto node : nodes) {
        tree2.Insert(node);
    }
    
    EXPECT_TRUE(tree.ContainsSubtree(tree2));
}

TEST(BinaryTreeTest, ContainsSubtreeDifferentValues) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    nodes = {70, 60, 90};

    BinaryTree<int> tree2;

    for (auto node : nodes) {
        tree2.Insert(node);
    }

    EXPECT_FALSE(tree.ContainsSubtree(tree2));
}

TEST(BinaryTreeTest, ContainsSubtreeEmpty1) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    BinaryTree<int> tree2;

    EXPECT_TRUE(tree.ContainsSubtree(tree2));
}

TEST(BinaryTreeTest, ContainsSubtreeEmpty2) {
    BinaryTree<int> tree2;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree2.Insert(node);
    }

    BinaryTree<int> tree;

    EXPECT_FALSE(tree.ContainsSubtree(tree2));
}

TEST(BinaryTreeTest, ContainsSubtreeEmpty3) {
    BinaryTree<int> tree;
    BinaryTree<int> tree2;

    EXPECT_TRUE(tree.ContainsSubtree(tree2));
}

TEST(BinaryTreeTest, ContainsSubtreeNotFound) {
    BinaryTree<int> tree;
    
    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};
    for (auto node : nodes) {
        tree.Insert(node);
    }

    nodes = {100, 90, 110};

    BinaryTree<int> tree2;
    for (auto node : nodes) {
        tree2.Insert(node);
    }

    EXPECT_FALSE(tree.ContainsSubtree(tree2));
}

TEST(BinaryTreeTest, ContainsSubtreeSameValuesDifferentStructure) {
    BinaryTree<int> tree;
    BinaryTree<int> tree2;

    std::vector<int> nodes = {30, 20, 40, 10, 50};

    for (auto node : nodes) {
        tree.Insert(node);
    }

    nodes = {30, 10, 50, 20, 40};

    for (auto node : nodes) {
        tree2.Insert(node);
    }

    EXPECT_FALSE(tree.ContainsSubtree(tree2));
    EXPECT_FALSE(tree2.ContainsSubtree(tree));
}

TEST(BinaryTreeTest, ToStringEmpty) {
    BinaryTree<int> tree;

    std::string result = tree.ToString();

    EXPECT_EQ(result, "#");
}

TEST(BinaryTreeTest, ToStringSingleNode) {
    BinaryTree<int> tree;

    tree.Insert(10);

    std::string result = tree.ToString();

    EXPECT_EQ(result, "10(#,#)");
}

TEST(BinaryTreeTest, ToStringLeftChild) {
    BinaryTree<int> tree;

    tree.Insert(10);
    tree.Insert(5);

    std::string result = tree.ToString();

    EXPECT_EQ(result, "10(5(#,#),#)");
}

TEST(BinaryTreeTest, ToStringRightChild) {
    BinaryTree<int> tree;

    tree.Insert(10);
    tree.Insert(20);

    std::string result = tree.ToString();

    EXPECT_EQ(result, "10(#,20(#,#))");
}

TEST(BinaryTreeTest, ToStringAfterRotation) {
    BinaryTree<int> tree;

    tree.Insert(30);
    tree.Insert(20);
    tree.Insert(10);

    std::string result = tree.ToString();

    EXPECT_EQ(result, "20(10(#,#),30(#,#))");
}

TEST(BinaryTreeTest, ToStringNegativeValues) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {0, -10, 10, -20};

    for (auto node : nodes) {
        tree.Insert(node);
    }

    std::string result = tree.ToString();

    EXPECT_EQ(result, "0(-10(-20(#,#),#),10(#,#))");
}

TEST(BinaryTreeTest, ToStringComplexTree) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {40, 20, 60, 10, 30, 50, 70, 25};

    for (auto node : nodes) {
        tree.Insert(node);
    }

    std::string result = tree.ToString();

    EXPECT_EQ(result, "40(20(10(#,#),30(25(#,#),#)),60(50(#,#),70(#,#)))");
}

TEST(BinaryTreeTest, FromStringEmpty) {
    std::string str = "#";

    BinaryTree<int> tree;
    tree = tree.FromString(str);

    EXPECT_TRUE(tree.IsEmpty());
    EXPECT_EQ(tree.GetSize(), 0u);
}

TEST(BinaryTreeTest, FromStringBasic) {
    std::string str = "30(20(#,#),40(#,#))";

    BinaryTree<int> tree;

    tree = tree.FromString(str);
    
    auto root = tree.GetRoot();

    EXPECT_EQ(tree.GetSize(), 3u);
    
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_EQ(root->key, 30);
    EXPECT_EQ(root->left->key, 20);
    EXPECT_EQ(root->right->key, 40);
}

TEST(BinaryTreeTest, FromStringNegative) {
    std::string str = "0(-10(#,#),10(#,#))";

    BinaryTree<int> tree;

    tree = tree.FromString(str);
    
    auto root = tree.GetRoot();

    EXPECT_EQ(tree.GetSize(), 3u);
    
    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_EQ(root->key, 0);
    EXPECT_EQ(root->left->key, -10);
    EXPECT_EQ(root->right->key, 10);
}

TEST(BinaryTreeTest, RoundTrip) {
    BinaryTree<int> tree;
    std::vector<int> nodes = {50, 25, 70, 15, 75};

    for (auto node : nodes) {
        tree.Insert(node);
    }

    std::string str = tree.ToString();
    BinaryTree<int> restored = tree.FromString(str);

    EXPECT_EQ(restored.ToString(), str);
    EXPECT_EQ(restored.GetSize(), tree.GetSize());

    auto root = restored.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);
    ASSERT_NE(root->left->left, nullptr);
    ASSERT_NE(root->right->right, nullptr);

    EXPECT_EQ(root->key, 50);
    EXPECT_EQ(root->left->key, 25);
    EXPECT_EQ(root->left->left->key, 15);
    EXPECT_EQ(root->right->right->key, 75);

    EXPECT_TRUE(root->parent.expired());
    EXPECT_EQ(root->left->parent.lock(), root);
    EXPECT_EQ(root->right->parent.lock(), root);

    EXPECT_EQ(root->height, 2);
    EXPECT_EQ(root->left->height, 1);
    EXPECT_EQ(root->right->height, 1);
}

TEST(BinaryTreeTest, EnumeratorEmpty) {
    BinaryTree<int> tree;

    auto it = tree.GetEnumerator();

    EXPECT_TRUE(tree.IsEmpty());
    EXPECT_FALSE(it->HasNext());

    delete it;
}

TEST(BinaryTreeTest, EnumeratorSingleNode) {
    BinaryTree<int> tree;

    tree.Insert(10);

    auto it = tree.GetEnumerator();

    EXPECT_EQ(it->Next(), 10);
    EXPECT_FALSE(it->HasNext());

    delete it;
}

TEST(BinaryTreeTest, EnumeratorBalanced) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 30, 70, 20, 40, 60, 80};

    for (auto node : nodes) {
        tree.Insert(node);
    }

    auto it = tree.GetEnumerator();

    EXPECT_EQ(it->Next(), 20);
    EXPECT_EQ(it->Next(), 30);
    EXPECT_EQ(it->Next(), 40);
    EXPECT_EQ(it->Next(), 50);
    EXPECT_EQ(it->Next(), 60);
    EXPECT_EQ(it->Next(), 70);
    EXPECT_EQ(it->Next(), 80);

    EXPECT_FALSE(it->HasNext());

    delete it;
}

TEST(BinaryTreeTest, EnumeratorAfterRotation) {
    BinaryTree<int> tree;

    std::vector<int> nodes = {50, 40, 30, 20, 10};

    for (auto node : nodes) {
        tree.Insert(node);
    }

    auto it = tree.GetEnumerator();

    EXPECT_EQ(it->Next(), 10);
    EXPECT_EQ(it->Next(), 20);
    EXPECT_EQ(it->Next(), 30);
    EXPECT_EQ(it->Next(), 40);
    EXPECT_EQ(it->Next(), 50);

    EXPECT_FALSE(it->HasNext());

    delete it;
}

TEST(BinaryTreeTest, EnumeratorEnd) {
    BinaryTree<int> tree;

    tree.Insert(10);
    tree.Insert(20);
    tree.Insert(30);

    auto it = tree.GetEnumerator();

    EXPECT_EQ(it->Next(), 10);
    EXPECT_EQ(it->Next(), 20);
    EXPECT_EQ(it->Next(), 30);

    EXPECT_FALSE(it->HasNext());

    EXPECT_THROW(it->Next(), std::out_of_range);

    delete it;
}

TEST(BinaryTreeTest, InsertKeyValue) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");

    EXPECT_EQ(tree.GetSize(), 3u);
    
    auto root = tree.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_EQ(root->key, 50);        EXPECT_EQ(root->value, "Ivan");
    EXPECT_EQ(root->left->key, 30);  EXPECT_EQ(root->left->value, "Alex");
    EXPECT_EQ(root->right->key, 70); EXPECT_EQ(root->right->value, "Max");
}

TEST(BinaryTreeTest, InsertDuplicateKey) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(50, "Alex");

    EXPECT_EQ(tree.GetSize(), 1u);

    auto root = tree.GetRoot();

    ASSERT_NE(root, nullptr);
    
    EXPECT_EQ(root->key, 50);
    EXPECT_EQ(root->value, "Ivan");
}

TEST(BinaryTreeTest, FindByKey) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(20, "Taylor");

    auto find = tree.Find(50);

    ASSERT_NE(find, nullptr);

    EXPECT_EQ(find->key, 50);
    EXPECT_EQ(find->value, "Ivan");

    find = tree.Find(150);

    EXPECT_EQ(find, nullptr);
}

TEST(BinaryTreeTest, RemoveLeafKV) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");

    tree.Remove(30);

    EXPECT_EQ(tree.GetSize(), 2u);
    EXPECT_EQ(tree.Find(30), nullptr);

    ASSERT_NE(tree.Find(50), nullptr);
    ASSERT_NE(tree.Find(70), nullptr);

    EXPECT_EQ(tree.Find(50)->value, "Ivan");
    EXPECT_EQ(tree.Find(70)->value, "Max");
}

TEST(BinaryTreeTest, RemoveOneChildKV) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");
    tree.Insert(20, "Taylor");

    tree.Remove(30);

    EXPECT_EQ(tree.GetSize(), 3u);
    EXPECT_EQ(tree.Find(30), nullptr);

    auto root = tree.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);

    EXPECT_EQ(root->left->key, 20);
    EXPECT_EQ(root->left->value, "Taylor");
    EXPECT_EQ(root->left->parent.lock(), root);

    EXPECT_EQ(tree.Find(70)->value, "Max");
}

TEST(BinaryTreeTest, RemoveTwoChildrenKV) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");
    tree.Insert(20, "Taylor");
    tree.Insert(40, "Bob");
    tree.Insert(60, "Anna");
    tree.Insert(80, "Kate");

    tree.Remove(30);

    EXPECT_EQ(tree.GetSize(), 6u);
    EXPECT_EQ(tree.Find(30), nullptr);

    auto node = tree.Find(40);

    ASSERT_NE(node, nullptr);

    EXPECT_EQ(node->key, 40);
    EXPECT_EQ(node->value, "Bob");

    ASSERT_NE(node->left, nullptr);

    EXPECT_EQ(node->left->key, 20);
    EXPECT_EQ(node->left->value, "Taylor");

    EXPECT_EQ(tree.Find(50)->value, "Ivan");
    EXPECT_EQ(tree.Find(70)->value, "Max");

    BinaryTree<int, std::string> second_tree;

    second_tree.Insert(50, "Ivan");
    second_tree.Insert(30, "Alex");
    second_tree.Insert(70, "Max");
    second_tree.Insert(20, "Taylor");
    second_tree.Insert(40, "Bob");
    second_tree.Insert(60, "Anna");
    second_tree.Insert(80, "Kate");
    second_tree.Insert(55, "John");
    second_tree.Insert(65, "Mike");

    second_tree.Remove(50);

    EXPECT_EQ(second_tree.GetSize(), 8u);
    EXPECT_EQ(second_tree.Find(50), nullptr);

    auto root = second_tree.GetRoot();

    ASSERT_NE(root, nullptr);

    EXPECT_EQ(root->key, 55);
    EXPECT_EQ(root->value, "John");

    EXPECT_EQ(second_tree.Find(60)->value, "Anna");
    EXPECT_EQ(second_tree.Find(65)->value, "Mike");
}

TEST(BinaryTreeTest, RemoveNonExistingKey) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");

    EXPECT_THROW(tree.Remove(100), std::logic_error);

    EXPECT_EQ(tree.GetSize(), 3u);

    EXPECT_EQ(tree.Find(50)->value, "Ivan");
    EXPECT_EQ(tree.Find(30)->value, "Alex");
    EXPECT_EQ(tree.Find(70)->value, "Max");
}

TEST(BinaryTreeTest, CopyConstructorKeyValue) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");
    tree.Insert(20, "Taylor");
    tree.Insert(40, "Bob");
    tree.Insert(60, "Anna");
    tree.Insert(80, "Kate");

    BinaryTree<int, std::string> copy(tree);

    EXPECT_EQ(copy.GetSize(), 7u);
    EXPECT_NE(tree.GetRoot(), copy.GetRoot());

    EXPECT_EQ(copy.Find(50)->value, "Ivan");
    EXPECT_EQ(copy.Find(30)->value, "Alex");
    EXPECT_EQ(copy.Find(70)->value, "Max");
    EXPECT_EQ(copy.Find(20)->value, "Taylor");
    EXPECT_EQ(copy.Find(40)->value, "Bob");
    EXPECT_EQ(copy.Find(60)->value, "Anna");
    EXPECT_EQ(copy.Find(80)->value, "Kate");

    auto root = copy.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_EQ(root->key, 50);
    EXPECT_EQ(root->left->key, 30);
    EXPECT_EQ(root->right->key, 70);

    tree.Remove(20);
    tree.Find(50)->value = "Changed";

    EXPECT_EQ(copy.GetSize(), 7u);
    EXPECT_EQ(copy.Find(50)->value, "Ivan");
    EXPECT_EQ(copy.Find(20)->value, "Taylor");
}

TEST(BinaryTreeTest, CopyAssignmentKeyValue) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");

    BinaryTree<int, std::string> copy;

    copy.Insert(100, "Old");
    copy = tree;

    EXPECT_EQ(copy.GetSize(), 3u);
    EXPECT_EQ(copy.Find(100), nullptr);

    EXPECT_EQ(copy.Find(50)->value, "Ivan");
    EXPECT_EQ(copy.Find(30)->value, "Alex");
    EXPECT_EQ(copy.Find(70)->value, "Max");

    EXPECT_NE(copy.GetRoot(), tree.GetRoot());

    tree.Find(50)->value = "Changed";

    EXPECT_EQ(copy.Find(50)->value, "Ivan");
}

TEST(BinaryTreeTest, MoveConstructorKeyValue) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");

    auto old_root = tree.GetRoot();

    BinaryTree<int, std::string> moved(std::move(tree));

    EXPECT_EQ(moved.GetSize(), 3u);
    EXPECT_EQ(moved.GetRoot(), old_root);

    EXPECT_EQ(moved.Find(50)->value, "Ivan");
    EXPECT_EQ(moved.Find(30)->value, "Alex");
    EXPECT_EQ(moved.Find(70)->value, "Max");

    EXPECT_EQ(tree.GetSize(), 0u);
    EXPECT_EQ(tree.GetRoot(), nullptr);
    EXPECT_TRUE(tree.IsEmpty());
}

TEST(BinaryTreeTest, ExtractSubtreeKeyValue) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");
    tree.Insert(20, "Taylor");
    tree.Insert(40, "Bob");

    auto node = tree.Find(30);

    ASSERT_NE(node, nullptr);

    auto subtree = tree.ExtractSubtree(node);

    EXPECT_EQ(subtree.GetSize(), 3u);

    auto root = subtree.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    EXPECT_EQ(root->key, 30);
    EXPECT_EQ(root->value, "Alex");

    EXPECT_EQ(root->left->key, 20);
    EXPECT_EQ(root->left->value, "Taylor");

    EXPECT_EQ(root->right->key, 40);
    EXPECT_EQ(root->right->value, "Bob");

    EXPECT_TRUE(root->parent.expired());

    tree.Find(20)->value = "Changed";

    EXPECT_EQ(subtree.Find(20)->value, "Taylor");
}

TEST(BinaryTreeTest, AVLRotationsPreserveValues) {
    // LL
    {
        BinaryTree<int, std::string> tree;

        tree.Insert(30, "Max");
        tree.Insert(20, "Alex");
        tree.Insert(10, "Ivan");

        auto root = tree.GetRoot();

        ASSERT_NE(root, nullptr);
        ASSERT_NE(root->left, nullptr);
        ASSERT_NE(root->right, nullptr);

        EXPECT_EQ(root->key, 20);
        EXPECT_EQ(root->value, "Alex");

        EXPECT_EQ(root->left->key, 10);
        EXPECT_EQ(root->left->value, "Ivan");

        EXPECT_EQ(root->right->key, 30);
        EXPECT_EQ(root->right->value, "Max");

        EXPECT_EQ(tree.GetBalanceFactor(root), 0);
        EXPECT_EQ(root->left->parent.lock(), root);
        EXPECT_EQ(root->right->parent.lock(), root);
    }

    // RR
    {
        BinaryTree<int, std::string> tree;

        tree.Insert(10, "Ivan");
        tree.Insert(20, "Alex");
        tree.Insert(30, "Max");

        auto root = tree.GetRoot();

        ASSERT_NE(root, nullptr);
        ASSERT_NE(root->left, nullptr);
        ASSERT_NE(root->right, nullptr);

        EXPECT_EQ(root->key, 20);
        EXPECT_EQ(root->value, "Alex");

        EXPECT_EQ(root->left->key, 10);
        EXPECT_EQ(root->left->value, "Ivan");

        EXPECT_EQ(root->right->key, 30);
        EXPECT_EQ(root->right->value, "Max");

        EXPECT_EQ(tree.GetBalanceFactor(root), 0);
    }

    // LR
    {
        BinaryTree<int, std::string> tree;

        tree.Insert(30, "Max");
        tree.Insert(10, "Ivan");
        tree.Insert(20, "Alex");

        auto root = tree.GetRoot();

        ASSERT_NE(root, nullptr);
        ASSERT_NE(root->left, nullptr);
        ASSERT_NE(root->right, nullptr);

        EXPECT_EQ(root->key, 20);
        EXPECT_EQ(root->value, "Alex");

        EXPECT_EQ(root->left->key, 10);
        EXPECT_EQ(root->left->value, "Ivan");

        EXPECT_EQ(root->right->key, 30);
        EXPECT_EQ(root->right->value, "Max");

        EXPECT_EQ(tree.GetBalanceFactor(root), 0);
    }

    // RL
    {
        BinaryTree<int, std::string> tree;

        tree.Insert(10, "Ivan");
        tree.Insert(30, "Max");
        tree.Insert(20, "Alex");

        auto root = tree.GetRoot();

        ASSERT_NE(root, nullptr);
        ASSERT_NE(root->left, nullptr);
        ASSERT_NE(root->right, nullptr);

        EXPECT_EQ(root->key, 20);
        EXPECT_EQ(root->value, "Alex");

        EXPECT_EQ(root->left->key, 10);
        EXPECT_EQ(root->left->value, "Ivan");

        EXPECT_EQ(root->right->key, 30);
        EXPECT_EQ(root->right->value, "Max");

        EXPECT_EQ(tree.GetBalanceFactor(root), 0);
    }
}

TEST(BinaryTreeTest, WhereAndMapKeyValue) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");

    auto filtered = tree.Where([](const int& key) {
        return key >= 50;
    });

    EXPECT_EQ(filtered.GetSize(), 2u);

    EXPECT_EQ(filtered.Find(30), nullptr);

    ASSERT_NE(filtered.Find(50), nullptr);
    ASSERT_NE(filtered.Find(70), nullptr);

    EXPECT_EQ(filtered.Find(50)->value, "Ivan");
    EXPECT_EQ(filtered.Find(70)->value, "Max");

    auto mapped = tree.Map([](const int& key) {
        return key + 100;
    });

    EXPECT_EQ(mapped.GetSize(), 3u);

    EXPECT_EQ(mapped.Find(50), nullptr);
    EXPECT_EQ(mapped.Find(30), nullptr);
    EXPECT_EQ(mapped.Find(70), nullptr);

    ASSERT_NE(mapped.Find(130), nullptr);
    ASSERT_NE(mapped.Find(150), nullptr);
    ASSERT_NE(mapped.Find(170), nullptr);

    EXPECT_EQ(mapped.Find(130)->value, "Alex");
    EXPECT_EQ(mapped.Find(150)->value, "Ivan");
    EXPECT_EQ(mapped.Find(170)->value, "Max");

    EXPECT_EQ(tree.Find(50)->value, "Ivan");
}

TEST(BinaryTreeTest, CompareSubtreesKeyValue) {
    BinaryTree<int, std::string> first;
    BinaryTree<int, std::string> second;

    first.Insert(50, "Ivan");
    first.Insert(30, "Alex");
    first.Insert(70, "Max");

    second.Insert(50, "Ivan");
    second.Insert(30, "Alex");
    second.Insert(70, "Max");

    EXPECT_TRUE(first.CompareSubtrees(first.GetRoot(), second.GetRoot()));

    second.Find(70)->value = "Changed";

    EXPECT_FALSE(first.CompareSubtrees(first.GetRoot(), second.GetRoot()));

    second.Find(70)->value = "Max";

    EXPECT_TRUE(first.CompareSubtrees(first.GetRoot(), second.GetRoot()));

    second.Remove(30);

    EXPECT_FALSE(first.CompareSubtrees(first.GetRoot(), second.GetRoot()));
}

TEST(BinaryTreeTest, AVLRotationInsideSubtree) {
    BinaryTree<int, std::string> tree;

    tree.Insert(50, "Ivan");
    tree.Insert(30, "Alex");
    tree.Insert(70, "Max");
    tree.Insert(20, "Bob");
    tree.Insert(10, "John");

    auto root = tree.GetRoot();

    ASSERT_NE(root, nullptr);
    ASSERT_NE(root->left, nullptr);
    ASSERT_NE(root->right, nullptr);

    auto left = root->left;

    ASSERT_NE(left->left, nullptr);
    ASSERT_NE(left->right, nullptr);

    EXPECT_EQ(root->key, 50);
    EXPECT_EQ(left->key, 20);
    EXPECT_EQ(left->left->key, 10);
    EXPECT_EQ(left->right->key, 30);
    EXPECT_EQ(root->right->key, 70);

    EXPECT_TRUE(root->parent.expired());
    EXPECT_EQ(left->parent.lock(), root);
    EXPECT_EQ(left->left->parent.lock(), left);
    EXPECT_EQ(left->right->parent.lock(), left);

    EXPECT_EQ(left->value, "Bob");
    EXPECT_EQ(left->left->value, "John");
    EXPECT_EQ(left->right->value, "Alex");

    EXPECT_EQ(root->height, 2);
    EXPECT_EQ(left->height, 1);
    EXPECT_EQ(left->left->height, 0);
    EXPECT_EQ(left->right->height, 0);

    EXPECT_EQ(tree.GetBalanceFactor(left), 0);
    EXPECT_EQ(tree.GetBalanceFactor(root), 1);

    EXPECT_EQ(tree.GetSize(), 5u);
}