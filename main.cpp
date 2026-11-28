#include <iostream>
#include "include/AVLTree.h"

using namespace std;

int main() {
    AVLTree<int> tree;
    tree.setShowRotations(true);  // AVL only: prints every rotation (remove this line if you want)

    // Same sorted insertion in every tree: only the structure changes
    for (int item = 1; item <= 7; item++) {
        tree.insert(item);
    }

    cout << "AVL tree after inserting 1 to 7:\n";
    tree.print(PrintStrategy::DRAW);

    cout << "In-order: ";
    tree.print(PrintStrategy::IN_ORDER);

    cout << "Size: " << tree.size() << " | Height: " << tree.height() << "\n";
    return 0;
}
