
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Song.h"
#include <string>

class HashTable {

private:

    struct Node {
        Song song;
        Node* next;

        Node(const Song& s)
            : song(s), next(nullptr) {}
    };

    static const int TABLE_SIZE = 101;

    Node* table[TABLE_SIZE];
    int elementCount;

    int hashFunction(const std::string& songID) const;

public:

    HashTable();
    ~HashTable();

    bool insert(const Song& song);

    Song* search(const std::string& songID);

    bool remove(const std::string& songID);

    void display() const;
    int getSize() const;
};

#endif
