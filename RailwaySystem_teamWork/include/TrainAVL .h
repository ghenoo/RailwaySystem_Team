//abdo men3em

#ifndef TRAIN_AVL_H
#define TRAIN_AVL_H

#include <string>
using namespace std;

// IMPORTANT: Include the project header that defines RouteStops before this
// header, or add its exact #include here. RouteStops is stored by value, so a
// forward declaration alone is not sufficient.

// Train information stored in each AVL node. trainNumber is the unique key.
struct Train {
    int trainNumber;
    string trainName;
    string source;
    string destination;
    string departureTime; // Formatted as "HH:MM".
    int departureMinutes;      // Minutes since 00:00 (0..1439).
    int totalSeats;
    int availableSeats;
    double fare;

    RouteStops stops;
};

// A node stores one Train, its child pointers, and the height of its subtree.
struct AVLNode {
    Train data;
    AVLNode* left;
    AVLNode* right;
    int height;
};

class TrainAVL {
private:
    AVLNode* root; // Root node; nullptr when the tree is empty.
    int count;     // Number of trains currently stored.

    // Node-only helpers do not access a particular TrainAVL object's state.
    static int getHeight(const AVLNode* node);
    static int getBalance(const AVLNode* node);
    static void updateHeight(AVLNode* node);
    static AVLNode* findMin(AVLNode* node);



    // Each rotation returns the new root of the rotated subtree.
    static AVLNode* rotateRight(AVLNode* node);       // LL correction.
    static AVLNode* rotateLeft(AVLNode* node);        // RR correction.
    static AVLNode* rotateLeftRight(AVLNode* node);   // LR correction.
    static AVLNode* rotateRightLeft(AVLNode* node);   // RL correction.

    // These recursive operations access count, so they remain non-static.
    AVLNode* insertNode(AVLNode* node, const Train& train, bool& inserted);
    AVLNode* removeNode(AVLNode* node, int trainNumber, bool& removed);

    // Helpers that only operate on the supplied nodes can be static.
    static AVLNode* searchNode(AVLNode* node, int trainNumber);
    static void inorderPrint(const AVLNode* node);
    static void destroyTree(AVLNode* node);

public:
    TrainAVL();
    ~TrainAVL();

    

    bool isEmpty() const;
    int size() const;
    int height() const;

    // Inserts by trainNumber. Returns false if the key already exists.
    bool insert(const Train& train);

    // Removes the train with this key. Returns false if it is not found.
    bool remove(int trainNumber);

    // Returns a pointer to the stored Train, or nullptr when not found.
    // Do not delete the returned pointer; it is owned by the AVL tree.
    Train* search(int trainNumber);

    // Displays all trains in ascending trainNumber order.
    void displayInorder() const;
};

#endif // TRAIN_AVL_H
