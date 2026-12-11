//abdo men3em

#include "TrainAVL.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// Creates an empty AVL tree.
TrainAVL::TrainAVL() {
    root = nullptr;
    count = 0;
}

// Releases every dynamically allocated node before the tree object is destroyed.
TrainAVL::~TrainAVL() {
    destroyTree(root);
    root = nullptr;
    count = 0;
}

// Deletes a subtree using postorder traversal.
void TrainAVL::destroyTree(AVLNode* node) {
    if (node == nullptr) return;

    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

// Returns the node height. An empty subtree has height 0.
int TrainAVL::getHeight(const AVLNode* node) {
    return (node == nullptr) ? 0 : node->height;
}

// Calculates the AVL balance factor: height(left) - height(right).
int TrainAVL::getBalance(const AVLNode* node) {
    return (node == nullptr)
        ? 0
        : getHeight(node->left) - getHeight(node->right);
}

// Recalculates a node's height using the heights of its children.
void TrainAVL::updateHeight(AVLNode* node) {
    if (node == nullptr) return;

    const int leftHeight = getHeight(node->left);
    const int rightHeight = getHeight(node->right);
    node->height = 1 + max(leftHeight, rightHeight);
}

// Finds the smallest key in a subtree by following left-child pointers.
AVLNode* TrainAVL::findMin(AVLNode* node) {
    AVLNode* current = node;
    while (current != nullptr && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

// Performs a right rotation to correct an LL imbalance.
AVLNode* TrainAVL::rotateRight(AVLNode* node) {
    AVLNode* newRoot = node->left;
    AVLNode* middleSubtree = newRoot->right;

    // Move the middle subtree while preserving the BST ordering.
    newRoot->right = node;
    node->left = middleSubtree;

    // Update the old root first; it is now below the new root.
    updateHeight(node);
    updateHeight(newRoot);
    return newRoot;
}

// Performs a left rotation to correct an RR imbalance.
AVLNode* TrainAVL::rotateLeft(AVLNode* node) {
    AVLNode* newRoot = node->right;
    AVLNode* middleSubtree = newRoot->left;

    // Move the middle subtree while preserving the BST ordering.
    newRoot->left = node;
    node->right = middleSubtree;

    updateHeight(node);
    updateHeight(newRoot);
    return newRoot;
}

// Corrects an LR imbalance: left-rotate the left child, then right-rotate the node.
AVLNode* TrainAVL::rotateLeftRight(AVLNode* node) {
    node->left = rotateLeft(node->left);
    return rotateRight(node);
}

// Corrects an RL imbalance: right-rotate the right child, then left-rotate the node.
AVLNode* TrainAVL::rotateRightLeft(AVLNode* node) {
    node->right = rotateRight(node->right);
    return rotateLeft(node);
}

// Inserts recursively by trainNumber and restores AVL balance on the way back.
// 'inserted' indicates whether a new node was actually created.
AVLNode* TrainAVL::insertNode(AVLNode* node, const Train& train, bool& inserted) {
    if (node == nullptr) {
        inserted = true;
        ++count;
        return new AVLNode{train, nullptr, nullptr, 1};
    }

    if (train.trainNumber < node->data.trainNumber) {
        node->left = insertNode(node->left, train, inserted);
    } else if (train.trainNumber > node->data.trainNumber) {
        node->right = insertNode(node->right, train, inserted);
    } else {
        // trainNumber is the unique key, so duplicates are not inserted.
        inserted = false;
        return node;
    }

    updateHeight(node);
    const int balance = getBalance(node);

    // LL: insertion occurred in the left subtree of the left child.
    if (balance > 1 && train.trainNumber < node->left->data.trainNumber)
        return rotateRight(node);

    // RR: insertion occurred in the right subtree of the right child.
    if (balance < -1 && train.trainNumber > node->right->data.trainNumber)
        return rotateLeft(node);

    // LR: insertion occurred in the right subtree of the left child.
    if (balance > 1 && train.trainNumber > node->left->data.trainNumber)
        return rotateLeftRight(node);

    // RL: insertion occurred in the left subtree of the right child.
    if (balance < -1 && train.trainNumber < node->right->data.trainNumber)
        return rotateRightLeft(node);

    return node;
}

// Removes a key recursively. The returned pointer is the possibly new subtree root.
// Rebalancing is performed while recursion unwinds toward the tree root.
AVLNode* TrainAVL::removeNode(AVLNode* node, int trainNumber, bool& removed) {
    if (node == nullptr) {
        removed = false;
        return nullptr;
    }

    if (trainNumber < node->data.trainNumber) {
        node->left = removeNode(node->left, trainNumber, removed);
    } else if (trainNumber > node->data.trainNumber) {
        node->right = removeNode(node->right, trainNumber, removed);
    } else {
        removed = true;

        // Zero or one child: delete this node and return its existing child (if any).
        if (node->left == nullptr || node->right == nullptr) {
            AVLNode* child = (node->left != nullptr) ? node->left : node->right;
            delete node;
            --count;
            return child;
        }

        // Two children: copy the inorder successor, then physically delete it.
        AVLNode* successor = findMin(node->right);
        node->data = successor->data;

        // Keep a separate flag because 'removed' refers to the original requested key.
        bool successorRemoved = false;
        node->right = removeNode(
            node->right, successor->data.trainNumber, successorRemoved
        );
    }

    // Update height and restore the AVL balance after the subtree changed.
    updateHeight(node);
    const int balance = getBalance(node);

    // LL (including a left child with balance factor 0 after deletion).
    if (balance > 1 && getBalance(node->left) >= 0)
        return rotateRight(node);

    // LR.
    if (balance > 1 && getBalance(node->left) < 0)
        return rotateLeftRight(node);

    // RR (including a right child with balance factor 0 after deletion).
    if (balance < -1 && getBalance(node->right) <= 0)
        return rotateLeft(node);

    // RL.
    if (balance < -1 && getBalance(node->right) > 0)
        return rotateRightLeft(node);

    return node;
}

// Iteratively searches a subtree using the BST ordering property.
AVLNode* TrainAVL::searchNode(AVLNode* node, int trainNumber) {
    AVLNode* current = node;
    while (current != nullptr) {
        if (trainNumber == current->data.trainNumber) return current;
        current = (trainNumber < current->data.trainNumber)
            ? current->left
            : current->right;
    }
    return nullptr;
}

// Returns true when the tree contains no nodes.
bool TrainAVL::isEmpty() const {
    return root == nullptr;
}

// Returns the number of trains stored in the tree.
int TrainAVL::size() const {
    return count;
}

// Returns the height of the complete AVL tree.
int TrainAVL::height() const {
    return getHeight(root);
}

// Public insertion interface. The root may change after a rotation.
bool TrainAVL::insert(const Train& train) {
    bool inserted = false;
    root = insertNode(root, train, inserted);
    return inserted;
}

// Public deletion interface. The root may change after deletion or rotation.
bool TrainAVL::remove(int trainNumber) {
    bool removed = false;
    root = removeNode(root, trainNumber, removed);
    return removed;
}

// Returns a pointer to the stored Train, or nullptr if the key is not found.
// The returned pointer is owned by the tree; the caller must not delete it.
Train* TrainAVL::search(int trainNumber) {
    AVLNode* found = searchNode(root, trainNumber);
    return (found != nullptr) ? &found->data : nullptr;
}

// Inorder traversal prints all trains in ascending trainNumber order.
void TrainAVL::inorderPrint(const AVLNode* node) {
    if (node == nullptr) return;

    inorderPrint(node->left);

    // A reference avoids copying the complete Train object.
    const Train& train = node->data;
    cout << left
         << setw(8) << train.trainNumber
         << setw(22) << train.trainName
         << setw(14) << train.source
         << setw(14) << train.destination
         << setw(7) << train.departureTime
         << setw(10) << (to_string(train.availableSeats) + "/" +
                         to_string(train.totalSeats))
         << setw(8) << fixed << setprecision(2) << train.fare
         << "h=" << node->height << ",bf=" << getBalance(node) << '\n';

    inorderPrint(node->right);
}

// Displays the complete tree in ascending order of trainNumber.
void TrainAVL::displayInorder() const {
    if (root == nullptr) {
        cout << "No trains indexed in the AVL tree.\n";
        return;
    }

    cout << "\n--- Trains (AVL Inorder Traversal, Total: " << count
         << ", Tree Height: " << getHeight(root) << ") ---\n";
    cout << left
         << setw(8) << "Train#"
         << setw(22) << "Name"
         << setw(14) << "From"
         << setw(14) << "To"
         << setw(7) << "Dep"
         << setw(10) << "Seats"
         << setw(8) << "Fare"
         << "AVL\n";
    cout << string(90, '-') << '\n';
    inorderPrint(root);
}
