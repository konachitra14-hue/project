
#include <iostream>
#include <string>
#include <limits>
#include <vector>

#include "Database.h"
#include "Song.h"
#include "HashTable.h"
#include "AVLTree.h"
#include "Playlist.h"

using namespace std;

// ==========================================
// DISPLAY MAIN MENU
// ==========================================

void displayMenu() {

    std::cout << "\n========================================\n";
    std::cout << "   MUSIC STREAMING PLAYLIST MANAGER\n";
    std::cout << "========================================\n";

    std::cout << "1. Add Song\n";
    std::cout << "2. Search Song by ID\n";
    std::cout << "3. Search Song by Title\n";
    std::cout << "4. Update Song\n";
    std::cout << "5. Delete Song\n";
    std::cout << "6. Display All Songs\n";
    std::cout << "7. Display Songs Using AVL Tree\n";
    std::cout << "8. Display Hash Table\n";
    std::cout << "9. Add Song to Playlist\n";
    std::cout << "10. Remove Song from Playlist\n";
    std::cout << "11. Display Playlist\n";
    std::cout << "12. Play Current Song\n";
    std::cout << "13. Play Next Song\n";
    std::cout << "14. Play Previous Song\n";
    std::cout << "15. Display Playlist Song Count\n";
    std::cout << "16. Create New Playlist\n";
    std::cout << "17. Display All Playlists\n";
    std::cout << "18. Rename Playlist\n";
    std::cout << "19. Delete Playlist\n";
    std::cout << "20. Set Repeat Mode\n";
    std::cout << "21. Shuffle Playlist\n";
    std::cout << "22. Select Active Playlist\n";
    std::cout << "0. Exit\n";

    std::cout << "========================================\n";
    std::cout << "Enter your choice: ";
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main() {

    Database database;

    HashTable hashTable;
    AVLTree avlTree;
    Playlist playlist;

    // Active playlist loaded into the linked list
    int activePlaylistID = -1;

    // ========================================
    // 1. CONNECT TO SQLITE DATABASE
    // ========================================

    if (!database.connect("database/music.db")) {
        std::cout << "Unable to start Music Manager.\n";
        return 1;
    }

    if (!database.createTables()) {
        std::cout << "Unable to create database tables.\n";
        database.disconnect();
        return 1;
    }

    // ========================================
    // 2. LOAD SONGS INTO DSA STRUCTURES
    // ========================================

    std::cout << "\nLoading songs from database...\n";

    vector<Song> allSongs = database.getAllSongs();

    for (const Song& song : allSongs) {

        hashTable.insert(song);
        avlTree.insert(song);
    }

    std::cout << "\nSongs loaded successfully!\n";
    std::cout << "Total songs loaded: "
              << allSongs.size() << "\n";

    // ========================================
    // 3. LOAD ACTIVE PLAYLIST
    // ========================================

    // Load a playlist into the linked list
    auto loadActivePlaylist = [&](int playlistID) {

        playlist.clear();
        activePlaylistID = playlistID;

        if (playlistID == -1) {
            return;
        }

        vector<Song> savedPlaylistSongs =
            database.getPlaylistSongs(playlistID);

        for (const Song& song : savedPlaylistSongs) {
            playlist.addSong(song);
        }
    };

    std::cout << "\nLoading playlist from database...\n";

    activePlaylistID = database.getFirstPlaylistID();

    if (activePlaylistID != -1) {

        loadActivePlaylist(activePlaylistID);

        std::cout << "Playlist loaded successfully!\n";

        std::cout << "Active Playlist ID: "
                  << activePlaylistID << "\n";

        std::cout << "Total playlist songs: "
                  << playlist.getSongCount() << "\n";

    } else {

        std::cout << "No playlist available.\n";
    }

    // ========================================
    // 4. MAIN MENU LOOP
    // ========================================

    int choice = -1;

    do {

        displayMenu();

        if (!(cin >> choice)) {

            std::cout << "Invalid input! Enter a number.\n";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            continue;
        }

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        string id;
        string title;
        string artist;
        string album;

        int duration;

        switch (choice) {

        // ====================================
        // CASE 1: ADD SONG
        // ====================================

        case 1: {

            std::cout << "\nEnter Song ID: ";
            getline(cin, id);

            std::cout << "Enter Song Title: ";
            getline(cin, title);

            std::cout << "Enter Artist: ";
            getline(cin, artist);

            std::cout << "Enter Album: ";
            getline(cin, album);

            std::cout << "Enter Duration (seconds): ";

            if (!(cin >> duration)) {

                std::cout << "Invalid duration!\n";

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                break;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            if (id.empty() || title.empty() ||
                artist.empty() || album.empty() ||
                duration <= 0) {

                std::cout << "Invalid song information!\n";
                break;
            }

            Song song(
                id,
                title,
                artist,
                album,
                duration
            );

            if (database.insertSong(
                id,
                title,
                artist,
                album,
                duration
            )) {

                hashTable.insert(song);
                avlTree.insert(song);

                std::cout << "Song added successfully!\n";
            }

            break;
        }

        // ====================================
        // CASE 2: SEARCH SONG BY ID
        // ====================================

        case 2: {

            std::cout << "\nEnter Song ID: ";
            getline(cin, id);

            Song* result = hashTable.search(id);

            if (result != nullptr) {

                std::cout << "\n========== SONG FOUND ==========\n";

                std::cout << "Song ID: "
                          << result->songID << "\n";

                std::cout << "Title: "
                          << result->title << "\n";

                std::cout << "Artist: "
                          << result->artist << "\n";

                std::cout << "Album: "
                          << result->album << "\n";

                std::cout << "Duration: "
                          << result->duration
                          << " seconds\n";

            } else {

                std::cout << "Song not found in Hash Table!\n";
            }

            break;
        }

        // ====================================
        // CASE 3: SEARCH SONG BY TITLE
        // ====================================

        case 3: {

            std::cout << "\nEnter Song Title: ";
            getline(cin, title);

            database.searchSongsByTitle(title);

            break;
        }

        // ====================================
        // CASE 4: UPDATE SONG
        // ====================================

        case 4: {

            std::cout << "\nEnter Song ID to Update: ";
            getline(cin, id);

            Song* oldSong = hashTable.search(id);

            if (oldSong == nullptr) {

                std::cout << "Song not found!\n";
                break;
            }

            // Save old information before removing the record
            string oldTitle = oldSong->title;
            int oldPlayCount = oldSong->playCount;

            std::cout << "Enter New Title: ";
            getline(cin, title);

            std::cout << "Enter New Artist: ";
            getline(cin, artist);

            std::cout << "Enter New Album: ";
            getline(cin, album);

            std::cout << "Enter New Duration: ";

            if (!(cin >> duration)) {

                std::cout << "Invalid duration!\n";

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );

                break;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            if (title.empty() || artist.empty() ||
                album.empty() || duration <= 0) {

                std::cout << "Invalid song information!\n";
                break;
            }

            if (database.updateSong(
                id,
                title,
                artist,
                album,
                duration
            )) {

                // Remove old DSA records
                avlTree.remove(oldTitle, id);
                hashTable.remove(id);

                // Create updated song
                Song updatedSong(
                    id,
                    title,
                    artist,
                    album,
                    duration,
                    oldPlayCount
                );

                // Insert updated records
                hashTable.insert(updatedSong);
                avlTree.insert(updatedSong);

                // Keep the active playlist copy in sync
                if (activePlaylistID != -1) {
                    playlist.updateSong(updatedSong);
                }

                std::cout << "Song updated successfully!\n";
                std::cout << "DSA structures synchronized.\n";
            }

            break;
        }

        // ====================================
        // CASE 5: DELETE SONG
        // ====================================

        case 5: {

            std::cout << "\nEnter Song ID to Delete: ";
            getline(cin, id);

            Song* song = hashTable.search(id);

            if (song == nullptr) {

                std::cout << "Song not found!\n";
                break;
            }

            string oldTitle = song->title;

            if (database.deleteSong(id)) {

                hashTable.remove(id);
                avlTree.remove(oldTitle, id);
                if (playlist.contains(id)) {
                    playlist.removeSong(id);
                }

                std::cout << "Song deleted successfully!\n";
            }

            break;
        }

        // ====================================
        // CASE 6: DISPLAY ALL SONGS
        // ====================================

        case 6: {

            database.displaySongs();

            break;
        }

        // ====================================
        // CASE 7: DISPLAY AVL TREE
        // ====================================

        case 7: {

            std::cout
                << "\n========== AVL TREE SONG CATALOGUE ==========\n";

            avlTree.displayInorder();

            break;
        }

        // ====================================
        // CASE 8: DISPLAY HASH TABLE
        // ====================================

        case 8: {

            hashTable.display();

            break;
        }

        // ====================================
        // CASE 9: ADD SONG TO PLAYLIST
        // ====================================

        case 9: {

            int playlistID;
            string songID;

            std::cout << "\nEnter Playlist ID: ";

            if (!(cin >> playlistID)) {

                std::cout << "Invalid playlist ID!\n";
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
                break;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            std::cout << "Enter Song ID to Add: ";
            getline(cin, songID);

            Song* song = hashTable.search(songID);
            if (song == nullptr) {

                std::cout << "Song does not exist!\n";
                break;
            }

            if (database.addSongToPlaylist(playlistID, songID)) {
                    // Update the active playlist's linked list only
                    if (playlistID == activePlaylistID) {
                            playlist.addSong(*song);
                    }
            }
            break;

// Close CASE 9
        }

        // CASE 10: REMOVE SONG FROM PLAYLIST

        case 10: {
            int playlistID;
            string songID;

            std::cout << "\nEnter Playlist ID: ";

            if (!(cin >> playlistID)) {

                std::cout << "Invalid playlist ID!\n";
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
                break;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            std::cout << "Enter Song ID to Remove: ";
            getline(cin, songID);

            if (database.removeSongFromPlaylist(
                playlistID,
                songID
            )) {

                std::cout
                    << "Song removed from database playlist successfully!\n";

                if (playlistID == activePlaylistID) {

                    playlist.removeSong(songID);
                }

            } else {

                std::cout << "Failed to remove song from playlist.\n";
            }

            break;
        }

        // ====================================
        // CASE 11: DISPLAY SPECIFIC PLAYLIST
        // ====================================

        case 11: {

            int playlistID;

            cout << "\nEnter Playlist ID to Display: ";

            if (!(cin >> playlistID)) {
                cout << "Invalid playlist ID!\n";
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
                break;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

           // First check whether the playlist exists
           if (!database.playlistExists(playlistID)) {
                cout << "\nPlaylist does not exist!\n";
                break;
            }

            // Retrieve songs from the existing playlist
            vector<Song> songs =
            database.getPlaylistSongs(playlistID);

           // Check whether the playlist is empty
           if (songs.empty()) {
                cout << "\nThis playlist is empty!\n";
                break;
            }

            cout << "\n========== PLAYLIST DETAILS ==========\n";

            cout << "Playlist ID: "
                 << playlistID << "\n";

            cout << "Total Songs: "
                 << songs.size() << "\n";

            cout << "======================================\n";

            for (const Song& song : songs) {

                cout << "\nSong ID: "
                     << song.songID << "\n";

                cout << "Title: "
                     << song.title << "\n";

                cout << "Artist: "
                     << song.artist << "\n";

                cout << "Album: "
                     << song.album << "\n";

                cout << "Duration: "
                     << song.duration
                     << " seconds\n";

                cout << "--------------------------------------\n";
            }

            break;
       }

        // ====================================
        // CASE 12: PLAY CURRENT SONG
        // ====================================

        case 12: {

            playlist.playCurrentSong();

            break;
        }

        // ====================================
        // CASE 13: PLAY NEXT SONG
        // ====================================

        case 13: {

            playlist.nextSong();

            break;
        }

        // ====================================
        // CASE 14: PLAY PREVIOUS SONG
        // ====================================

        case 14: {

            playlist.previousSong();

            break;
        }

        // ====================================
        // CASE 15: PLAYLIST SONG COUNT
        // ====================================

        case 15: {

            int playlistID;

            std::cout << "\nEnter Playlist ID: ";

            if (!(cin >> playlistID)) {

                std::cout << "Invalid playlist ID!\n";
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
                break;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            int count =
                database.getPlaylistSongCount(playlistID);

            if (count >= 0) {

                std::cout << "\nTotal Playlist Songs: "
                          << count << "\n";

            } else {

                std::cout
                    << "Unable to retrieve playlist song count.\n";
            }

            break;
        }

        // ========================================
        // CASE 16: CREATE NEW PLAYLIST
        // ========================================

        case 16: {

            string playlistName;

            std::cout << "\nEnter New Playlist Name: ";
            getline(cin, playlistName);

            if (playlistName.empty()) {

                std::cout << "Playlist name cannot be empty!\n";
                break;
            }

            int playlistID =
                database.createPlaylist(playlistName);

            if (playlistID != -1) {

                std::cout << "Playlist created successfully!\n";
                std::cout << "New Playlist ID: "
                          << playlistID << "\n";
            }

            break;
        }

        // ========================================
        // CASE 17: DISPLAY ALL PLAYLISTS
        // ========================================

        case 17: {

            database.displayAllPlaylists();

            break;
        }

        // ========================================
        // CASE 18: RENAME PLAYLIST
        // ========================================

        case 18: {

            int playlistID;
            string newName;

            std::cout << "\nEnter Playlist ID to Rename: ";

            if (!(cin >> playlistID)) {

                std::cout << "Invalid playlist ID!\n";
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
                break;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            std::cout << "Enter New Playlist Name: ";
            getline(cin, newName);

            if (database.renamePlaylist(
                playlistID,
                newName
            )) {

                std::cout
                    << "Playlist name updated successfully!\n";

            } else {

                std::cout << "Failed to rename playlist.\n";
            }

            break;
        }

        // ========================================
        // CASE 19: DELETE PLAYLIST
        // ========================================

        case 19: {

            int playlistID;

            std::cout << "\nEnter Playlist ID to Delete: ";

            if (!(cin >> playlistID)) {

                std::cout << "Invalid playlist ID!\n";
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
                break;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            if (database.deletePlaylist(playlistID)) {

                std::cout << "Playlist deleted successfully!\n";

                if (playlistID == activePlaylistID) {

                    int nextPlaylistID =
                        database.getFirstPlaylistID();

                    if (nextPlaylistID != -1) {

                        loadActivePlaylist(nextPlaylistID);

                        std::cout
                            << "Active playlist changed to ID: "
                            << activePlaylistID << "\n";

                    } else {

                        playlist.clear();

                        activePlaylistID = -1;

                        std::cout
                            << "Active playlist has been cleared.\n";
                    }
                }

            } else {

                std::cout << "Failed to delete playlist.\n";
            }

            break;
        }

        // ========================================
        // CASE 20: SET REPEAT MODE
        // ========================================

        case 20: {

            int mode;

            std::cout << "\nSelect Repeat Mode:\n";
            std::cout << "0. OFF\n";
            std::cout << "1. ONE\n";
            std::cout << "2. ALL\n";
            std::cout << "Enter your choice: ";

            if (!(cin >> mode)) {

                std::cout << "Invalid repeat mode!\n";
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
                break;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            if (mode < 0 || mode > 2) {

                std::cout << "Choose 0, 1 or 2.\n";
                break;
            }

            playlist.setRepeatMode(mode);

            break;
        }

        // ========================================
        // CASE 21: SHUFFLE PLAYLIST
        // ========================================

        case 21: {

            if (activePlaylistID == -1) {

                std::cout << "No active playlist selected.\n";
                break;
            }

            playlist.shuffleSongs();

            vector<Song> shuffledSongs =
                playlist.getSongsInOrder();

            if (!shuffledSongs.empty()) {

                if (database.updatePlaylistOrder(
                    activePlaylistID,
                    shuffledSongs
                )) {

                    std::cout
                        << "Shuffled playlist order saved!\n";

                } else {

                    std::cout
                        << "Failed to save shuffled playlist order!\n";
                }
            }

            break;
        }

        // ========================================
        // CASE 22: SELECT ACTIVE PLAYLIST
        // ========================================

        case 22: {

            int playlistID;

            std::cout << "\nEnter Playlist ID to Activate: ";

            if (!(cin >> playlistID)) {

                std::cout << "Invalid playlist ID!\n";
                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
                break;
            }

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );

            if (!database.playlistExists(playlistID)) {

                std::cout << "Playlist does not exist!\n";
                break;
            }

            loadActivePlaylist(playlistID);

            std::cout << "Active playlist set to ID: "
                      << activePlaylistID << "\n";
            std::cout << "Total playlist songs: "
                      << playlist.getSongCount() << "\n";

            break;
        }

        // ====================================
        // CASE 0: EXIT
        // ====================================

        case 0: {

            std::cout
                << "\nThank you for using Music Manager!\n";

            break;
        }

        // ====================================
        // DEFAULT: INVALID CHOICE
        // ====================================

        default: {

            std::cout
                << "Invalid choice! Try again.\n";

            break;
        }

        }

    } while (choice != 0);

    // ========================================
    // 5. CLOSE DATABASE
    // ========================================

    database.disconnect();

    std::cout
        << "\nApplication closed successfully.\n";

    return 0;
}
