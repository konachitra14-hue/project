
#ifndef DATABASE_H
#define DATABASE_H

#include <iostream>
#include <string>
#include <sqlite3.h>

#include "Song.h"
#include <vector>

using namespace std;

class Database {

private:
    sqlite3* db;

public:
    std::vector<Song> getAllSongs();

    bool playlistExists(int playlistID);

    // Get the ID of the first existing playlist, or -1 if none exists
    int getFirstPlaylistID();

    // Add a song to a selected playlist
    bool addSongToPlaylist(
    int playlistID,
    const string& songID
    );

    bool removeSongFromPlaylist(
        int playlistID,
        const string& songID
    );

    bool updatePlaylistOrder(
        int playlistID,
        const vector<Song>& songs
    );
    // DELETE - Delete an existing playlist
    bool deletePlaylist(int playlistID);
    vector<Song> getPlaylistSongs(int playlistID);

    int getPlaylistSongCount(int playlistID);

    // CREATE - Create a new playlist
    int createPlaylist(const string& playlistName);
    bool renamePlaylist(
        int playlistID,
        const string& newName
    );

    // READ - Display all playlists
    void displayAllPlaylists();

    // Constructor and Destructor
    Database();
    ~Database();

    // Database connection
    bool connect(const string& databasePath);
    void disconnect();
    bool isConnected() const;

    // Create database tables
    bool createTables();

    // CREATE - Add song
    bool insertSong(
        const string& songID,
        const string& title,
        const string& artist,
        const string& album,
        int duration
    );

    // READ - Search song by ID
    bool searchSongByID(const string& songID);

    // READ - Search songs by title
    bool searchSongsByTitle(const string& title);

    // READ - Display all songs
    bool displaySongs();

    // UPDATE - Update song details
    bool updateSong(
        const string& songID,
        const string& title,
        const string& artist,
        const string& album,
        int duration
    );

    // DELETE - Delete song
    bool deleteSong(const string& songID);
};

#endif
