
#ifndef AVLTREE_H
#define AVLTREE_H

#include "Song.h"
#include <string>

using namespace std;

class AVLTree {

private:

    // Structure of each AVL Tree node
    struct Node {
        Song song;

        int height;

        Node* left;
        Node* right;

        Node(const Song& s)
            : song(s), height(1),
              left(nullptr), right(nullptr) {}
    };

    // Root node of AVL Tree
    Node* root;

    // Get height of a node
    int getHeight(Node* node);

    // Calculate balance factor
    int getBalanceFactor(Node* node);

    // Find maximum of two integers
    int maxValue(int a, int b);

    // Right rotation
    Node* rotateRight(Node* y);

    // Left rotation
    Node* rotateLeft(Node* x);

    // Insert helper function
    Node* insertNode(Node* node, const Song& song);

    // Search helper function
    Node* searchNode(
        Node* node,
        const string& title,
        const string& songID
    );

    // Delete helper function
    Node* deleteNode(
        Node* node,
        const string& title,
        const string& songID
    );

    // Find minimum node
    Node* findMinimum(Node* node);

    // Display songs in sorted order
    void inorderTraversal(Node* node);

    // Free allocated memory
    void destroyTree(Node* node);
    

public:

    // Constructor
    AVLTree();

    // Destructor
    ~AVLTree();

    // Insert a song
    void insert(const Song& song);

    // Search a song
    Song* search(
        const string& title,
        const string& songID
    );

    // Delete a song
    void remove(
        const string& title,
        const string& songID
    );

    // Display all songs in sorted order
    void displayInorder();
};

#endif
