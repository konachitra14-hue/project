#include "../include/AVLTree.h"
#include <iostream>
#include <algorithm>

using namespace std;

// Constructor
AVLTree::AVLTree() {
    root = nullptr;
}

// Destructor
AVLTree::~AVLTree() {
    destroyTree(root);
}

// Get height
int AVLTree::getHeight(Node* node) {
    if (node == nullptr) {
        return 0;
    }

    return node->height;
}

// Get maximum value
int AVLTree::maxValue(int a, int b) {
    return (a > b) ? a : b;
}

// Calculate balance factor
int AVLTree::getBalanceFactor(Node* node) {
    if (node == nullptr) {
        return 0;
    }

    return getHeight(node->left) -
           getHeight(node->right);
}


// RIGHT ROTATION (LL CASE)
AVLTree::Node* AVLTree::rotateRight(Node* y) {

    Node* x = y->left;
    Node* T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    y->height = 1 + maxValue(
        getHeight(y->left),
        getHeight(y->right)
    );

    x->height = 1 + maxValue(
        getHeight(x->left),
        getHeight(x->right)
    );

    return x;
}


// LEFT ROTATION (RR CASE)
AVLTree::Node* AVLTree::rotateLeft(Node* x) {

    Node* y = x->right;
    Node* T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    // Update heights
    x->height = 1 + maxValue(
        getHeight(x->left),
        getHeight(x->right)
    );

    y->height = 1 + maxValue(
        getHeight(y->left),
        getHeight(y->right)
    );

    return y;
}



AVLTree::Node* AVLTree::insertNode(
    AVLTree::Node* node,
    const Song& song
) {

    // 1. Normal Binary Search Tree insertion
    if (node == nullptr) {
        return new Node(song);
    }

    // Compare title first, then song ID
    if (song.title < node->song.title ||
        (song.title == node->song.title &&
         song.songID < node->song.songID)) {

        node->left = insertNode(node->left, song);

    } else if (
        song.title > node->song.title ||
        (song.title == node->song.title &&
         song.songID > node->song.songID)) {

        node->right = insertNode(node->right, song);

    } else {
        cout << "Song already exists in AVL Tree!\n";
        return node;
    }

    // 2. Update height
    node->height = 1 + maxValue(
        getHeight(node->left),
        getHeight(node->right)
    );

    // 3. Calculate balance factor
    int balance = getBalanceFactor(node);

    // 4. LL Case
    if (balance > 1 &&
        (song.title < node->left->song.title ||
         (song.title == node->left->song.title &&
          song.songID < node->left->song.songID))) {

        return rotateRight(node);
    }

    // 5. RR Case
    if (balance < -1 &&
        (song.title > node->right->song.title ||
         (song.title == node->right->song.title &&
          song.songID > node->right->song.songID))) {

        return rotateLeft(node);
    }

    // 6. LR Case
    if (balance > 1 &&
        (song.title > node->left->song.title ||
         (song.title == node->left->song.title &&
          song.songID > node->left->song.songID))) {

        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // 7. RL Case
    if (balance < -1 &&
        (song.title < node->right->song.title ||
         (song.title == node->right->song.title &&
          song.songID < node->right->song.songID))) {

        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}


void AVLTree::insert(const Song& song) {

    // Check whether the song already exists
    if (search(song.title, song.songID) != nullptr) {
        cout << "Song already exists in AVL Tree!\n";
        return;
    }

    root = insertNode(root, song);

    cout << "Song inserted into AVL Tree successfully!\n";
}

// Search helper function
AVLTree::Node* AVLTree::searchNode(
    Node* node,
    const string& title,
    const string& songID
) {
    if (node == nullptr) {
        return nullptr;
    }

    if (title == node->song.title &&
        songID == node->song.songID) {
        return node;
    }

    if (title < node->song.title ||
        (title == node->song.title &&
         songID < node->song.songID)) {
        return searchNode(node->left, title, songID);
    }

    return searchNode(node->right, title, songID);
}

// Public search function
Song* AVLTree::search(
    const string& title,
    const string& songID
) {
    Node* result = searchNode(root, title, songID);

    if (result != nullptr) {
        return &(result->song);
    }

    return nullptr;
}

// Find minimum node in a subtree
AVLTree::Node* AVLTree::findMinimum(Node* node) {

    // Start from the given node
    while (node->left != nullptr) {
        node = node->left;
    }

    return node;
}

// Delete a song from AVL Tree
AVLTree::Node* AVLTree::deleteNode(
    Node* node,
    const string& title,
    const string& songID
) {
    // Step 1: Find the node
    if (node == nullptr) {
        return nullptr;
    }

    if (title < node->song.title ||
        (title == node->song.title &&
         songID < node->song.songID)) {

        node->left = deleteNode(node->left, title, songID);

    } else if (
        title > node->song.title ||
        (title == node->song.title &&
         songID > node->song.songID)
    ) {
        node->right = deleteNode(node->right, title, songID);

    } else {
        // Step 2: Node has zero or one child
        if (node->left == nullptr || node->right == nullptr) {
            Node* child = (node->left != nullptr)
                ? node->left
                : node->right;

            delete node;
            return child;
        }

        // Step 3: Node has two children
        Node* successor = findMinimum(node->right);

        node->song = successor->song;

        node->right = deleteNode(
            node->right,
            successor->song.title,
            successor->song.songID
        );
    }

    // Step 4: Update height
    node->height = 1 + maxValue(
        getHeight(node->left),
        getHeight(node->right)
    );

    // Step 5: Calculate balance factor
    int balance = getBalanceFactor(node);

    // LL Case
    if (balance > 1 && getBalanceFactor(node->left) >= 0) {
        return rotateRight(node);
    }

    // LR Case
    if (balance > 1 && getBalanceFactor(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    // RR Case
    if (balance < -1 && getBalanceFactor(node->right) <= 0) {
        return rotateLeft(node);
    }

    // RL Case
    if (balance < -1 && getBalanceFactor(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

void AVLTree::remove(
    const string& title,
    const string& songID
) {

    // Check whether the song exists
    if (search(title, songID) == nullptr) {
        cout << "Song not found in AVL Tree!\n";
        return;
    }

    root = deleteNode(root, title, songID);

    cout << "Song deleted from AVL Tree successfully!\n";
}

// Inorder traversal helper
void AVLTree::inorderTraversal(Node* node) {
    if (node == nullptr) {
        return;
    }

    inorderTraversal(node->left);

    cout << "Song ID: " << node->song.songID << endl;
    cout << "Title: " << node->song.title << endl;
    cout << "Artist: " << node->song.artist << endl;
    cout << "Album: " << node->song.album << endl;
    cout << "Duration: " << node->song.duration << " seconds" << endl;

    cout << "--------------------------\n";

    inorderTraversal(node->right);
}

// Public display function
void AVLTree::displayInorder() {
    if (root == nullptr) {
        cout << "AVL Tree is empty!\n";
        return;
    }

    inorderTraversal(root);
}

// Destroy AVL Tree and free memory
void AVLTree::destroyTree(Node* node) {

    if (node == nullptr) {
        return;
    }

    // Delete left subtree
    destroyTree(node->left);

    // Delete right subtree
    destroyTree(node->right);

    // Delete current node
    delete node;
}