#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <string>
#include <vector>
#include "Song.h"

class Playlist {

private:
    // Repeat modes
    enum class RepeatMode {
        OFF,
        ONE,
        ALL
    };

RepeatMode repeatMode;

    // Doubly Linked List Node
    struct Node {
        Song song;
        Node* prev;
        Node* next;

        Node(const Song& s)
            : song(s), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    Node* current;

    int songCount;

public:
    
    
    std::vector<Song> getSongsInOrder() const;
    // Constructor
    Playlist();

    // Destructor
    ~Playlist();

    // Add a song
    void addSong(const Song& song);

    // Remove a song using its ID
    bool removeSong(const std::string& songID);

    // Update song details in the playlist by song ID
    bool updateSong(const Song& song);

    // Check whether a song is in the playlist
    bool contains(const std::string& songID) const;

    // Display all playlist songs
    void displayPlaylist() const;

    // Play current song
    void playCurrentSong() const;

    // Move to next song
    void nextSong();

    // Move to previous song
    void previousSong();

    // Shuffle playlist songs randomly
    void shuffleSongs();

    // Set repeat mode
    void setRepeatMode(int mode);

    // Display current repeat mode
    void displayRepeatMode() const;

    void clear();

    // Get total number of songs
    int getSongCount() const;

    // Check whether playlist is empty
    bool isEmpty() const;
};

#endif
