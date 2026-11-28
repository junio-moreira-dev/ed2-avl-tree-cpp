//
// Created by Junio Moreira on 26/11/26.
//

#include <iostream>
#include <cmath>
#include <string>
#include "../include/AVLTree.h"

using namespace std;

void initialTests() {
    cout << "\n--- [AVLTree] Initial Tests (insert, size, isEmpty, height, and DRAW) ---\n";
    AVLTree<int> tree;

    cout << boolalpha;
    cout << "Is tree initially empty? (true): " << tree.isEmpty() << "\n";
    cout << "Expected initial size (0): " << tree.size() << "\n";
    cout << "Expected initial height (0): " << tree.height() << "\n";

    // The third insertion (1) triggers a Left-Right rotation
    int values[] = {9, 0, 1, 5};
    for (int item : values) {
        cout << "\nInserting " << item << ":\n";
        tree.insert(item);
        tree.print(PrintStrategy::DRAW);
    }

    cout << "Expected size (4): " << tree.size() << "\n";
    cout << "Expected height (3): " << tree.height() << "\n";
    cout << "Is tree empty now? (false): " << tree.isEmpty() << "\n";
}

void testTraversalsAndSearch() {
    cout << "\n--- [AVLTree] Test Traversals and Search ---\n";
    AVLTree<int> tree;
    int values[] = {30, 20, 40, 10, 25, 35, 50};
    for (int item : values) {
        tree.insert(item);
    }

    cout << boolalpha;
    cout << "Search existing element 25 (expected true): " << tree.search(25) << "\n";
    cout << "Search non-existing element 99 (expected false): " << tree.search(99) << "\n";

    cout << "In-order traversal (expected 10 20 25 30 35 40 50): ";
    tree.print(PrintStrategy::IN_ORDER);

    cout << "Pre-order traversal (expected 30 20 10 25 40 35 50): ";
    tree.print(PrintStrategy::PRE_ORDER);

    cout << "Post-order traversal (expected 10 25 20 35 50 40 30): ";
    tree.print(PrintStrategy::POST_ORDER);

    cout << "Level-order traversal (expected 30 / 20 40 / 10 25 35 50):\n";
    tree.print(PrintStrategy::LEVEL_ORDER);
}

void testSingleRotations() {
    cout << "\n--- [AVLTree] Test Each Rotation Separately (LL, RR, LR, RL) ---\n";
    // In all four cases, the final root must be 20 with 10 on the left and 30 on the right

    AVLTree<int> leftLeft;
    for (int item : {30, 20, 10}) leftLeft.insert(item);
    cout << "Left-Left   (expected 20 10 30): ";
    leftLeft.print(PrintStrategy::PRE_ORDER);

    AVLTree<int> rightRight;
    for (int item : {10, 20, 30}) rightRight.insert(item);
    cout << "Right-Right (expected 20 10 30): ";
    rightRight.print(PrintStrategy::PRE_ORDER);

    AVLTree<int> leftRight;
    for (int item : {30, 10, 20}) leftRight.insert(item);
    cout << "Left-Right  (expected 20 10 30): ";
    leftRight.print(PrintStrategy::PRE_ORDER);

    AVLTree<int> rightLeft;
    for (int item : {10, 30, 20}) rightLeft.insert(item);
    cout << "Right-Left  (expected 20 10 30): ";
    rightLeft.print(PrintStrategy::PRE_ORDER);
}

void testRotations() {
    cout << "\n--- [AVLTree] Test Balancing Rotations in Sequence ---\n";
    AVLTree<int> tree;

    // 10,20,30 -> RR | 5,3 -> LL | 25,27 -> LR
    int sequence[] = {10, 20, 30, 5, 3, 25, 27};
    for (int item : sequence) {
        tree.insert(item);
    }

    cout << "Expected size after 7 insertions (7): " << tree.size() << "\n";
    cout << "Expected height (3): " << tree.height() << "\n";
    cout << "Pre-order (expected 20 5 3 10 27 25 30): ";
    tree.print(PrintStrategy::PRE_ORDER);
    cout << "Balanced tree structure (DRAW):\n";
    tree.print(PrintStrategy::DRAW);
}

void testShowRotations() {
    cout << "\n--- [AVLTree] Test Showing the Rotations (setShowRotations) ---\n";

    cout << "Inserting 30, 20, 10 (expected one [LL] rotation):\n";
    AVLTree<int> leftLeft;
    leftLeft.setShowRotations(true);
    for (int item : {30, 20, 10}) leftLeft.insert(item);

    cout << "Inserting 30, 10, 20 (expected one [LR] double rotation):\n";
    AVLTree<int> leftRight;
    leftRight.setShowRotations(true);
    for (int item : {30, 10, 20}) leftRight.insert(item);

    cout << "Inserting 10, 20, 30 (expected one [RR] rotation):\n";
    AVLTree<int> rightRight;
    rightRight.setShowRotations(true);
    for (int item : {10, 20, 30}) rightRight.insert(item);

    cout << "Inserting 10, 30, 20 (expected one [RL] double rotation):\n";
    AVLTree<int> rightLeft;
    rightLeft.setShowRotations(true);
    for (int item : {10, 30, 20}) rightLeft.insert(item);
}

void testBalancing() {
    cout << "\n--- [AVLTree] Test Balancing (sequential insertions) ---\n";
    AVLTree<int> tree;

    // A plain BST would degenerate into a list of height 15
    for (int item = 1; item <= 15; item++) {
        tree.insert(item);
    }

    cout << "Expected size (15): " << tree.size() << "\n";
    cout << "Expected height (4): " << tree.height() << "\n";
    cout << "Pre-order (expected 8 4 2 1 3 6 5 7 12 10 9 11 14 13 15): ";
    tree.print(PrintStrategy::PRE_ORDER);
}

void testRemove() {
    cout << "\n--- [AVLTree] Test Remove Operation (remove) ---\n";
    AVLTree<int> tree;
    int values[] = {30, 20, 40, 10, 25, 50};
    for (int item : values) {
        tree.insert(item);
    }

    cout << boolalpha;
    cout << "Tree before removals:\n";
    tree.print(PrintStrategy::DRAW);

    tree.remove(10); // Leaf removal
    cout << "Search 10 after removal (expected false): " << tree.search(10) << "\n";

    tree.remove(30); // Root removal with two children
    cout << "Search 30 after root removal (expected false): " << tree.search(30) << "\n";
    cout << "Expected size after 2 removals (4): " << tree.size() << "\n";

    cout << "Tree structure after removals:\n";
    tree.print(PrintStrategy::DRAW);
}

void testRemoveWithRotation() {
    cout << "\n--- [AVLTree] Test Remove that Triggers a Rotation ---\n";
    AVLTree<int> tree;
    for (int item : {20, 10, 30, 5}) {
        tree.insert(item);
    }

    cout << "Pre-order before removal (expected 20 10 5 30): ";
    tree.print(PrintStrategy::PRE_ORDER);

    // Removing 30 leaves the root left-heavy, which triggers a Left-Left rotation
    tree.remove(30);
    cout << "Pre-order after removing 30 (expected 10 5 20): ";
    tree.print(PrintStrategy::PRE_ORDER);
    cout << "Expected height (2): " << tree.height() << "\n";
}

void testRemoveNonExistentAndAll() {
    cout << "\n--- [AVLTree] Test Remove Non-Existent Item and Remove All ---\n";
    AVLTree<int> tree;
    for (int item : {2, 1, 3}) {
        tree.insert(item);
    }

    tree.remove(99);
    cout << "Expected size after removing a non-existent item (3): " << tree.size() << "\n";

    tree.remove(1);
    tree.remove(2);
    tree.remove(3);

    cout << boolalpha;
    cout << "Is tree empty after removing everything? (true): " << tree.isEmpty() << "\n";
    cout << "Expected size (0): " << tree.size() << "\n";
}

void testDuplicates() {
    cout << "\n--- [AVLTree] Test Duplicates ---\n";
    AVLTree<int> tree;
    tree.insert(10);
    tree.insert(10);
    tree.insert(10);

    cout << "Expected size after inserting 10 three times (1): " << tree.size() << "\n";
}

void testInsertRandom() {
    cout << "\n--- [AVLTree] Test Insert Random ---\n";
    AVLTree<int> tree;
    for (int i = 0; i < 50; i++) {
        tree.insertRandom(1, 100);
    }

    // AVL height bound: height <= 1.44 * log2(size + 2)
    double maxHeight = 1.44 * log2(tree.size() + 2);

    cout << boolalpha;
    cout << "Size (between 1 and 50): " << tree.size() << "\n";
    cout << "Height: " << tree.height() << "\n";
    cout << "Height respects the AVL bound? (true): " << (tree.height() <= maxHeight) << "\n";
}

void testClear() {
    cout << "\n--- [AVLTree] Test Clear Operation (clear) ---\n";
    AVLTree<int> tree;
    tree.insert(100);
    tree.insert(200);
    tree.insert(300);

    cout << boolalpha;
    cout << "Size before clear (expected 3): " << tree.size() << "\n";
    tree.clear();
    cout << "Is tree empty after clear? (expected true): " << tree.isEmpty() << "\n";
    cout << "Expected size after clear (0): " << tree.size() << "\n";
    cout << "Printing an empty tree (expected 'Empty tree'):\n";
    tree.print(PrintStrategy::DRAW);
}

void testStringTree() {
    cout << "\n--- [AVLTree] Test with std::string ---\n";
    AVLTree<string> tree;
    for (const char* item : {"cherry", "apple", "banana"}) {
        tree.insert(item);
    }

    cout << "In-order (expected apple banana cherry): ";
    tree.print(PrintStrategy::IN_ORDER);
    cout << "Pre-order (expected banana apple cherry): ";
    tree.print(PrintStrategy::PRE_ORDER);

    try {
        tree.insertRandom(1, 10);
    } catch (const std::logic_error& e) {
        cout << "Caught expected exception on insertRandom(): " << e.what() << "\n";
    }
}

int main() {
    initialTests();
    testTraversalsAndSearch();
    testSingleRotations();
    testRotations();
    testShowRotations();
    testBalancing();
    testRemove();
    testRemoveWithRotation();
    testRemoveNonExistentAndAll();
    testDuplicates();
    testInsertRandom();
    testClear();
    testStringTree();

    return 0;
}
