
#include "../include/Playlist.h"
#include <iostream>
#include <vector>
#include <random>
#include <algorithm>

using namespace std;

// Constructor
// Constructor
Playlist::Playlist()
    : repeatMode(RepeatMode::OFF),
      head(nullptr),
      tail(nullptr),
      current(nullptr),
      songCount(0) {}

// Destructor
Playlist::~Playlist() {

    Node* temp = head;

    while (temp != nullptr) {
        Node* nextNode = temp->next;
        delete temp;
        temp = nextNode;
    }

    head = nullptr;
    tail = nullptr;
    current = nullptr;
    songCount = 0;
}

// Add song
void Playlist::addSong(const Song& song) {

    // Prevent duplicate Song IDs
    Node* temp = head;

    while (temp != nullptr) {
        if (temp->song.songID == song.songID) {
            cout << "Song already exists in playlist!\n";
            return;
        }

        temp = temp->next;
    }

    Node* newNode = new Node(song);

    if (head == nullptr) {
        head = tail = current = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    songCount++;

    cout << "Song added to playlist successfully!\n";
}

// Remove song
bool Playlist::removeSong(const string& songID) {

    Node* temp = head;

    while (temp != nullptr &&
           temp->song.songID != songID) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Song not found in playlist.\n";
        return false;
    }

    if (temp->prev != nullptr) {
        temp->prev->next = temp->next;
    }
    else {
        head = temp->next;
    }

    if (temp->next != nullptr) {
        temp->next->prev = temp->prev;
    }
    else {
        tail = temp->prev;
    }

    if (current == temp) {
        current = (temp->next != nullptr)
                    ? temp->next
                    : temp->prev;
    }

    delete temp;
    songCount--;

    cout << "Song removed successfully!\n";
    return true;
}

// Update song details in the playlist
bool Playlist::updateSong(const Song& song) {

    Node* temp = head;

    while (temp != nullptr &&
           temp->song.songID != song.songID) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        return false;
    }

    temp->song = song;
    return true;
}

// Check whether a song is in the playlist
bool Playlist::contains(const string& songID) const {

    Node* temp = head;

    while (temp != nullptr) {
        if (temp->song.songID == songID) {
            return true;
        }
        temp = temp->next;
    }

    return false;
}

// Display playlist
void Playlist::displayPlaylist() const {

    if (head == nullptr) {
        cout << "Playlist is empty.\n";
        return;
    }

    Node* temp = head;

    cout << "\n========== PLAYLIST ==========\n";

    while (temp != nullptr) {

        cout << "Song ID: " << temp->song.songID << endl;
        cout << "Title: " << temp->song.title << endl;
        cout << "Artist: " << temp->song.artist << endl;
        cout << "Album: " << temp->song.album << endl;
        cout << "Duration: " << temp->song.duration
             << " seconds\n";

        if (temp == current) {
            cout << "Currently selected song\n";
        }

        cout << "-----------------------------\n";

        temp = temp->next;
    }
}

// Play current song
void Playlist::playCurrentSong() const {

    if (current == nullptr) {
        cout << "Playlist is empty.\n";
        return;
    }

    cout << "\nNow playing: "
         << current->song.title
         << " - "
         << current->song.artist << endl;
}

// Move to next song
void Playlist::nextSong() {

    if (current == nullptr) {
        cout << "Playlist is empty.\n";
        return;
    }

    // Repeat ONE: Stay on the current song
    if (repeatMode == RepeatMode::ONE) {
        playCurrentSong();
        return;
    }

    // Move to the next song
    if (current->next != nullptr) {
        current = current->next;
        playCurrentSong();
    }

    // Repeat ALL: Return to the first song
    else if (repeatMode == RepeatMode::ALL) {
        current = head;
        cout << "Playlist repeated from beginning!\n";
        playCurrentSong();
    }

    // Repeat OFF: Stop at the last song
    else {
        cout << "You are at the last song.\n";
    }
}


// Move to previous song
// Move to previous song
void Playlist::previousSong() {

    if (current == nullptr) {
        cout << "Playlist is empty.\n";
        return;
    }

    if (current->prev != nullptr) {
        current = current->prev;
        playCurrentSong();
    }
    else if (repeatMode == RepeatMode::ALL) {
        current = tail;
        cout << "Playlist moved to the last song!\n";
        playCurrentSong();
    }
    else {
        cout << "You are at the first song.\n";
    }
}

// Shuffle playlist using Fisher-Yates algorithm
void Playlist::shuffleSongs() {

    if (head == nullptr) {
        cout << "Playlist is empty. Cannot shuffle.\n";
        return;
    }

    if (songCount < 2) {
        cout << "Not enough songs to shuffle.\n";
        return;
    }

    // Store all linked-list nodes in a vector
    vector<Node*> nodes;

    Node* temp = head;

    while (temp != nullptr) {
        nodes.push_back(temp);
        temp = temp->next;
    }

    // Random number generator
    random_device rd;
    mt19937 generator(rd());

    // Fisher-Yates shuffle
    for (int i = static_cast<int>(nodes.size()) - 1; i > 0; i--) {

        uniform_int_distribution<int> distribution(0, i);

        int j = distribution(generator);

        swap(nodes[i], nodes[j]);
    }

    // Reconnect the doubly linked list
    head = nodes[0];
    tail = nodes[nodes.size() - 1];

    for (size_t i = 0; i < nodes.size(); i++) {

        nodes[i]->prev = (i == 0) ? nullptr : nodes[i - 1];

        nodes[i]->next =
            (i == nodes.size() - 1) ? nullptr : nodes[i + 1];
    }
    current = head;

    cout << "Playlist shuffled successfully!\n";

    playCurrentSong();
}

// Get song count
int Playlist::getSongCount() const {
    return songCount;
}

// Check if empty
bool Playlist::isEmpty() const {
    return head == nullptr;
}


// Set repeat mode
void Playlist::setRepeatMode(int mode) {

    if (mode == 0) {
        repeatMode = RepeatMode::OFF;
        cout << "Repeat mode: OFF\n";
    }
    else if (mode == 1) {
        repeatMode = RepeatMode::ONE;
        cout << "Repeat mode: ONE\n";
    }
    else if (mode == 2) {
        repeatMode = RepeatMode::ALL;
        cout << "Repeat mode: ALL\n";
    }
    else {
        cout << "Invalid repeat mode!\n";
    }
}

// Display current repeat mode
void Playlist::displayRepeatMode() const {

    cout << "\nCurrent Repeat Mode: ";

    switch (repeatMode) {

        case RepeatMode::OFF:
            cout << "OFF\n";
            break;

        case RepeatMode::ONE:
            cout << "ONE\n";
            break;

        case RepeatMode::ALL:
            cout << "ALL\n";
            break;
    }
}

std::vector<Song> Playlist::getSongsInOrder() const {

    vector<Song> songs;

    Node* temp = head;

    while (temp != nullptr) {
        songs.push_back(temp->song);
        temp = temp->next;
    }

    return songs;
}

void Playlist::clear() {

    Node* temp = head;

    while (temp != nullptr) {

        Node* nextNode = temp->next;

        delete temp;

        temp = nextNode;
    }

    head = nullptr;
    tail = nullptr;
    current = nullptr;
    songCount = 0;
}