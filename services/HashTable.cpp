
#include "../include/HashTable.h"
#include <iostream>

using namespace std;

// Constructor
HashTable::HashTable() : elementCount(0) {

    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = nullptr;
    }
}

// Destructor
HashTable::~HashTable() {

    for (int i = 0; i < TABLE_SIZE; i++) {

        Node* current = table[i];

        while (current != nullptr) {

            Node* temp = current;

            current = current->next;

            delete temp;
        }
    }
}

// Hash Function
int HashTable::hashFunction(const string& songID) const {

    unsigned long long hash = 0;

    for (char ch : songID) {
        hash = (hash * 31 + static_cast<unsigned char>(ch))
               % TABLE_SIZE;
    }

    return static_cast<int>(hash);
}

// Insert Song
bool HashTable::insert(const Song& song) {

    int index = hashFunction(song.songID);

    Node* current = table[index];

    // Check duplicate Song ID
    while (current != nullptr) {

        if (current->song.songID == song.songID) {
            cout << "Song already exists in Hash Table!\n";
            return false;
        }

        current = current->next;
    }

    // Create new node
    Node* newNode = new Node(song);

    // Insert at beginning of linked list
    newNode->next = table[index];

    table[index] = newNode;
    elementCount++;

    cout << "Song inserted into Hash Table successfully!\n";

    return true;
}

// Search Song
Song* HashTable::search(const string& songID) {

    int index = hashFunction(songID);

    Node* current = table[index];

    while (current != nullptr) {

        if (current->song.songID == songID) {
            return &(current->song);
        }

        current = current->next;
    }

    return nullptr;
}

// Delete Song
bool HashTable::remove(const string& songID) {

    int index = hashFunction(songID);

    Node* current = table[index];

    Node* previous = nullptr;

    while (current != nullptr) {

        if (current->song.songID == songID) {

            if (previous == nullptr) {
                table[index] = current->next;
            }
            else {
                previous->next = current->next;
            }

            delete current;
            elementCount--;

            cout << "Song deleted from Hash Table!\n";

            return true;
        }

        previous = current;

        current = current->next;
    }

    cout << "Song not found in Hash Table!\n";

    return false;
}

// Display All Songs
void HashTable::display() const {

    cout << "\n========== HASH TABLE ==========\n";

    for (int i = 0; i < TABLE_SIZE; i++) {

        Node* current = table[i];

        if (current != nullptr) {

            cout << "\nBucket " << i << ": ";

            while (current != nullptr) {

                cout << "[" << current->song.songID << "]";

                if (current->next != nullptr) {
                    cout << " -> ";
                }

                current = current->next;
            }
        }
    }

    cout << "\n================================\n";
}

int HashTable::getSize() const {
    return elementCount;
}