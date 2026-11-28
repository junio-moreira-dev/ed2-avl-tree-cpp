//
// Created by Junio Moreira on 26/11/26.
//
#ifndef ED2_TREE_AVL_CPP_AVLTREE_H
#define ED2_TREE_AVL_CPP_AVLTREE_H

#include "Tree.h"
#include "LinkedQueue.h"
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <algorithm>

template <typename T>
class AVLTree : public Tree<T> {
private:
    // Internal node. Stores its own height to allow O(1) balance checks
    struct Node {
        T item;
        Node* left;
        Node* right;
        int height;

        explicit Node(const T& item)
            : item(item), left(nullptr), right(nullptr), height(0) {}
    };

    Node* root;
    int count;
    bool showRotations;  // when true, every rotation is printed (didactic purposes)

    // Naming convention used in the rotations and in rebalance:
    //   x = the parent node (the unbalanced one)
    //   y = the left child of x
    //   z = the right child of x
    //   A, B, C = the subtrees, in left-to-right (in-order) order

    // ---------- Height and balance helpers ----------

    // Height in edges: an empty subtree is -1 and a leaf is 0
    int heightOf(Node* node) const {
        return node == nullptr ? -1 : node->height;
    }

    void updateHeight(Node* node) {
        node->height = 1 + std::max(heightOf(node->left), heightOf(node->right));
    }

    // Balance factor = height(left) - height(right). Valid values: -1, 0, 1
    int balanceFactor(Node* node) const {
        return node == nullptr ? 0 : heightOf(node->left) - heightOf(node->right);
    }

    // ---------- Rotations ----------

    /*
     * Right rotation on x (fixes the Left-Left case)
     *
     *         x                y
     *        / \              / \
     *       y   C    --->    A   x
     *      / \                  / \
     *     A   B                B   C
     */
    Node* rotateRight(Node* x) {
        Node* y = x->left;
        Node* subtreeB = y->right;  // B changes parent from y to x

        y->right = x;
        x->left = subtreeB;

        // x is now below y, so it must be updated first
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    /*
     * Left rotation on x (fixes the Right-Right case)
     *
     *       x                    z
     *      / \                  / \
     *     A   z      --->      x   C
     *        / \              / \
     *       B   C            A   B
     */
    Node* rotateLeft(Node* x) {
        Node* z = x->right;
        Node* subtreeB = z->left;  // B changes parent from z to x

        z->left = x;
        x->right = subtreeB;

        updateHeight(x);
        updateHeight(z);
        return z;
    }

    // Checks the balance factor (BF) and applies the correct rotation (4 cases)
    // Restores the AVL property on x and returns the new root of the subtree
    Node* rebalance(Node* x) {
        updateHeight(x);
        int balance = balanceFactor(x);

        // Left-heavy: y = x->left
        if (balance > 1) {
            Node* y = x->left;

            // BF(y) >= 0 (it can be 0 after a removal): the extra weight is on y's left side
            if (balanceFactor(y) >= 0) {
                // Case LL (Left-Left): single right rotation
                if (showRotations) {
                    std::cout << "  [LL] node " << x->item
                              << " (BF=+2): single RIGHT rotation" << std::endl;
                }
                return rotateRight(x);
            } else {
                // Case LR (Left-Right): double rotation
                if (showRotations) {
                    std::cout << "  [LR] node " << x->item
                              << " (BF=+2, child BF=-1): double rotation (LEFT on "
                              << y->item << ", RIGHT on " << x->item << ")" << std::endl;
                }
                x->left = rotateLeft(y);
                return rotateRight(x);
            }
        }

        // Right-heavy: z = x->right
        if (balance < -1) {
            Node* z = x->right;

            // BF(z) <= 0 (it can be 0 after a removal): the extra weight is on z's right side
            if (balanceFactor(z) <= 0) {
                // Case RR (Right-Right): single left rotation
                if (showRotations) {
                    std::cout << "  [RR] node " << x->item
                              << " (BF=-2): single LEFT rotation" << std::endl;
                }
                return rotateLeft(x);
            } else {
                // Case RL (Right-Left): double rotation
                if (showRotations) {
                    std::cout << "  [RL] node " << x->item
                              << " (BF=-2, child BF=+1): double rotation (RIGHT on "
                              << z->item << ", LEFT on " << x->item << ")" << std::endl;
                }
                x->right = rotateRight(z);
                return rotateLeft(x);
            }
        }

        return x;
    }

    // ---------- Recursive operations ----------
    // Only operator< is required from T; equality is derived from it

    Node* insertNode(Node* node, const T& item, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node(item);
        }

        if (item < node->item) {
            node->left = insertNode(node->left, item, inserted);
        } else if (node->item < item) {
            node->right = insertNode(node->right, item, inserted);
        } else {
            inserted = false;  // duplicates are ignored
            return node;
        }

        return rebalance(node);
    }

    bool searchNode(Node* node, const T& item) const {
        if (node == nullptr) return false;

        if (item < node->item) return searchNode(node->left, item);
        if (node->item < item) return searchNode(node->right, item);
        return true;
    }

    Node* findMinNode(Node* node) const {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* removeNode(Node* node, const T& item, bool& removed) {
        if (node == nullptr) {
            removed = false;
            return nullptr;
        }

        if (item < node->item) {
            node->left = removeNode(node->left, item, removed);
        } else if (node->item < item) {
            node->right = removeNode(node->right, item, removed);
        } else {
            removed = true;

            // Zero or one child
            if (node->left == nullptr || node->right == nullptr) {
                Node* child = (node->left != nullptr) ? node->left : node->right;
                delete node;
                return child;
            }

            // Two children: replace with the in-order successor
            Node* successor = findMinNode(node->right);
            node->item = successor->item;
            bool ignored = false;
            node->right = removeNode(node->right, successor->item, ignored);
        }

        return rebalance(node);
    }

    void destroyTree(Node* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    // ---------- Printing helpers ----------

    void inOrder(Node* node) const {
        if (node == nullptr) return;
        inOrder(node->left);
        std::cout << node->item << " ";
        inOrder(node->right);
    }

    void preOrder(Node* node) const {
        if (node == nullptr) return;
        std::cout << node->item << " ";
        preOrder(node->left);
        preOrder(node->right);
    }

    void postOrder(Node* node) const {
        if (node == nullptr) return;
        postOrder(node->left);
        postOrder(node->right);
        std::cout << node->item << " ";
    }

    // Breadth-first traversal, one level per line
    void levelOrder(Node* start) const {
        LinkedQueue<Node*> pending;
        pending.push(start);

        while (!pending.isEmpty()) {
            int levelSize = pending.size();
            for (int i = 0; i < levelSize; i++) {
                Node* current = pending.pop();

                std::cout << current->item << " ";
                if (current->left != nullptr) pending.push(current->left);
                if (current->right != nullptr) pending.push(current->right);
            }
            std::cout << "\n";
        }
    }

    // Item followed by its balance factor (BF): 20[0], 30[-1], 10[+1]
    std::string label(Node* node) const {
        int balance = balanceFactor(node);
        std::ostringstream builder;
        builder << node->item << "[" << (balance > 0 ? "+" : "") << balance << "]";
        return builder.str();
    }

    void drawTree() const {
        std::cout << label(root) << "\n";
        drawNode(root->left, "", root->right == nullptr);
        drawNode(root->right, "", true);
    }

    void drawNode(Node* node, const std::string& prefix, bool isLast) const {
        if (node == nullptr) return;
        std::cout << prefix << (isLast ? "└── " : "├── ") << label(node) << "\n";
        std::string nextPrefix = prefix + (isLast ? "    " : "│   ");
        drawNode(node->left, nextPrefix, node->right == nullptr);
        drawNode(node->right, nextPrefix, true);
    }

public:
    AVLTree() : root(nullptr), count(0), showRotations(false) {}

    // Copying is disabled: a shallow copy would cause a double delete
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    // Does not call the virtual clear() from inside the destructor
    ~AVLTree() override {
        destroyTree(root);
    }

    // Turns on/off the printing of each rotation (AVL only, it is not part of the Tree contract)
    void setShowRotations(bool show) {
        showRotations = show;
    }

    // Core Operations
    // Inserts an item and rebalances - O(log n). Duplicates are ignored
    void insert(const T& item) override {
        bool inserted = false;
        root = insertNode(root, item, inserted);
        if (inserted) count++;
    }

    // Inserts a random integer in [lowerBound, upperBound]. Only for numeric types
    void insertRandom(int lowerBound, int upperBound) override {
        if constexpr (std::is_arithmetic_v<T>) {
            static std::random_device device;
            static std::mt19937 generator(device());
            std::uniform_int_distribution<int> distribution(lowerBound, upperBound);
            insert(static_cast<T>(distribution(generator)));
        } else {
            throw std::logic_error("insertRandom requires a numeric item type.");
        }
    }

    // Removes an item and rebalances - O(log n). Does nothing if the item is not found
    void remove(const T& item) override {
        bool removed = false;
        root = removeNode(root, item, removed);
        if (removed) count--;
    }

    // Inspection
    // O(log n): the tree is always balanced
    bool search(const T& item) const override {
        return searchNode(root, item);
    }

    void print(PrintStrategy strategy) const override {
        if (root == nullptr) {
            std::cout << "Empty tree\n\n";
            return;
        }

        switch (strategy) {
            case PrintStrategy::IN_ORDER:
                inOrder(root);
                std::cout << "\n";
                break;
            case PrintStrategy::PRE_ORDER:
                preOrder(root);
                std::cout << "\n";
                break;
            case PrintStrategy::POST_ORDER:
                postOrder(root);
                std::cout << "\n";
                break;
            case PrintStrategy::LEVEL_ORDER:
                levelOrder(root);
                break;
            case PrintStrategy::DRAW:
                drawTree();
                break;
        }
        std::cout << "\n";
    }

    // State
    // O(1): the counter is updated on every insert and remove
    int size() const override {
        return count;
    }

    // O(1): each node stores its own height
    int height() const override {
        return heightOf(root);
    }

    bool isEmpty() const override {
        return count == 0;
    }

    void clear() override {
        destroyTree(root);
        root = nullptr;
        count = 0;
    }
};

#endif //ED2_TREE_AVL_CPP_AVLTREE_H