
#include "Database.h"

// Constructor
Database::Database() {
    db = nullptr;
}

// Destructor
Database::~Database() {
    disconnect();
}

// Connect to SQLite
// Connect to SQLite
bool Database::connect(const string& databasePath) {

    int result = sqlite3_open(databasePath.c_str(), &db);

    if (result != SQLITE_OK) {

        cout << "Database Connection Failed!\n";

        if (db != nullptr) {
            cout << sqlite3_errmsg(db) << endl;
        }

        disconnect();
        return false;
    }

    // Enable foreign key constraints
    int fkResult = sqlite3_exec(
        db,
        "PRAGMA foreign_keys = ON;",
        nullptr,
        nullptr,
        nullptr
    );

    if (fkResult != SQLITE_OK) {
        cout << "Failed to enable foreign keys!\n";
        disconnect();
        return false;
    }

    cout << "Database Connected Successfully!\n";

    return true;
}

// Disconnect database
void Database::disconnect() {

    if (db != nullptr) {
        sqlite3_close(db);
        db = nullptr;
        cout << "Database Connection Closed.\n";
    }
}

// Check connection
bool Database::isConnected() const {
    return db != nullptr;
}

// Create Songs table
bool Database::createTables() {

    if (!isConnected()) {
        cout << "Database is not connected!\n";
        return false;
    }

    const char* sql = R"(
    CREATE TABLE IF NOT EXISTS songs (
        song_id TEXT PRIMARY KEY,
        title TEXT NOT NULL,
        artist TEXT NOT NULL,
        album TEXT NOT NULL,
        duration INTEGER NOT NULL CHECK(duration > 0),
        play_count INTEGER DEFAULT 0
    );

    CREATE TABLE IF NOT EXISTS playlists (
        playlist_id INTEGER PRIMARY KEY AUTOINCREMENT,
        playlist_name TEXT NOT NULL
    );

    CREATE TABLE IF NOT EXISTS playlist_songs (
        playlist_id INTEGER NOT NULL,
        song_id TEXT NOT NULL,
        position INTEGER NOT NULL,
        PRIMARY KEY (playlist_id, song_id),
        FOREIGN KEY (playlist_id)
            REFERENCES playlists(playlist_id)
            ON DELETE CASCADE,
        FOREIGN KEY (song_id)
            REFERENCES songs(song_id)
            ON DELETE CASCADE
    );

    INSERT INTO playlists (playlist_name)
    SELECT 'My Playlist'
    WHERE NOT EXISTS (
        SELECT 1 FROM playlists
        WHERE playlist_name = 'My Playlist'
    );
)";
    char* errorMessage = nullptr;

    int result = sqlite3_exec(
        db, sql, nullptr, nullptr, &errorMessage
    );

    if (result != SQLITE_OK) {

        cout << "Table Creation Failed: "
             << errorMessage << endl;

        sqlite3_free(errorMessage);
        return false;
    }

    cout << "Songs Table Ready!\n";
    return true;
}

// CREATE - Insert song
bool Database::insertSong(
    const string& songID,
    const string& title,
    const string& artist,
    const string& album,
    int duration
) {

    if (!isConnected()) return false;

    if (songID.empty() || title.empty() ||
        artist.empty() || album.empty() || duration <= 0) {

        cout << "Invalid song information!\n";
        return false;
    }

    const char* sql = R"(
        INSERT INTO songs
        (song_id, title, artist, album, duration)
        VALUES (?, ?, ?, ?, ?);
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    sqlite3_bind_text(stmt, 1, songID.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, artist.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, album.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 5, duration);

    result = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE) {

        if (result == SQLITE_CONSTRAINT) {
            cout << "Duplicate Song ID! Try another ID.\n";
        } else {
            cout << "Song insertion failed: "
                 << sqlite3_errmsg(db) << endl;
        }

        return false;
    }

    cout << "Song Added Successfully!\n";
    return true;
}

// Helper function to display one song
static void printSong(sqlite3_stmt* stmt) {

    cout << "\nSong ID : "
         << reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 0));

    cout << "\nTitle   : "
         << reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 1));

    cout << "\nArtist  : "
         << reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 2));

    cout << "\nAlbum   : "
         << reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 3));

    cout << "\nDuration: "
         << sqlite3_column_int(stmt, 4)
         << " seconds";

    cout << "\nPlays   : "
         << sqlite3_column_int(stmt, 5);

    cout << "\n-----------------------------------\n";
}


// READ - Search by ID
bool Database::searchSongByID(const string& songID) {

    if (!isConnected()) {
        cout << "Database is not connected!\n";
        return false;
    }

    const char* sql = R"(
        SELECT song_id, title, artist, album, duration, play_count
        FROM songs
        WHERE TRIM(song_id) = TRIM(?) COLLATE NOCASE;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    int bindResult = sqlite3_bind_text(
        stmt, 1, songID.c_str(), -1, SQLITE_TRANSIENT
    );

    if (bindResult != SQLITE_OK) {
        cout << "Binding Error: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        return false;
    }

    result = sqlite3_step(stmt);

    if (result == SQLITE_ROW) {

        cout << "\n========== SONG FOUND ==========\n";

        printSong(stmt);

        sqlite3_finalize(stmt);
        return true;
    }

    if (result != SQLITE_DONE) {
        cout << "Search Error: " << sqlite3_errmsg(db) << endl;
    } else {
        cout << "Song not found!\n";
    }

    sqlite3_finalize(stmt);
    return false;
}




// READ - Search by title
bool Database::searchSongsByTitle(const string& title) {

    if (!isConnected()) {
        cout << "Database is not connected!\n";
        return false;
    }

    const char* sql = R"(
        SELECT song_id, title, artist, album, duration, play_count
        FROM songs
        WHERE title LIKE ? COLLATE NOCASE
        ORDER BY title;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
        return false;
    }

    string searchPattern = "%" + title + "%";

    int bindResult = sqlite3_bind_text(
        stmt, 1, searchPattern.c_str(), -1, SQLITE_TRANSIENT
    );

    if (bindResult != SQLITE_OK) {
        cout << "Binding Error: " << sqlite3_errmsg(db) << endl;
        sqlite3_finalize(stmt);
        return false;
    }

    bool found = false;

    cout << "\n========== SEARCH RESULTS ==========\n";

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW) {
        found = true;
        printSong(stmt);
    }

    if (result != SQLITE_DONE) {
        cout << "Search Error: " << sqlite3_errmsg(db) << endl;
    }

    sqlite3_finalize(stmt);

    if (!found) {
        cout << "No matching songs found!\n";
    }

    return found;
}

// READ - Display all songs
bool Database::displaySongs() {

    if (!isConnected()) {
    cout << "Database is not connected!\n";
    return false;
    }

    const char* sql = R"(
        SELECT song_id, title, artist, album, duration, play_count
        FROM songs
        ORDER BY title;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) return false;

    bool found = false;

    cout << "\n========== ALL SONGS ==========\n";

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW) {
        found = true;
        printSong(stmt);
    }

    sqlite3_finalize(stmt);

    if (!found) {
        cout << "No songs available!\n";
    }

    return found;
}

// UPDATE - Update song
bool Database::updateSong(
    const string& songID,
    const string& title,
    const string& artist,
    const string& album,
    int duration
) {

    if (songID.empty() || title.empty() ||
        artist.empty() || album.empty() || duration <= 0) {

        cout << "Invalid song information!\n";
        return false;
    }

    const char* sql = R"(
        UPDATE songs
        SET title = ?,
            artist = ?,
            album = ?,
            duration = ?
        WHERE song_id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) return false;

    sqlite3_bind_text(stmt, 1, title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, artist.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, album.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 4, duration);
    sqlite3_bind_text(stmt, 5, songID.c_str(), -1, SQLITE_TRANSIENT);

    result = sqlite3_step(stmt);

    int changes = sqlite3_changes(db);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE) {
        cout << "Song update failed!\n";
        return false;
    }

    if (changes == 0) {
        cout << "Song ID not found!\n";
        return false;
    }

    cout << "Song Updated Successfully!\n";
    return true;
}

// DELETE - Delete song
bool Database::deleteSong(const string& songID) {

    const char* sql = R"(
        DELETE FROM songs WHERE song_id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) return false;

    sqlite3_bind_text(
        stmt, 1, songID.c_str(), -1, SQLITE_TRANSIENT
    );

    result = sqlite3_step(stmt);

    int changes = sqlite3_changes(db);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE) {
        cout << "Song deletion failed!\n";
        return false;
    }

    if (changes == 0) {
        cout << "Song ID not found!\n";
        return false;
    }

    cout << "Song Deleted Successfully!\n";
    return true;
}


// ========================================
// ADD SONG TO SELECTED PLAYLIST
// ========================================

bool Database::addSongToPlaylist(
    int playlistID,
    const string& songID
) {

    if (db == nullptr) {
        cout << "Database is not connected!\n";
        return false;
    }

    const char* sql = R"(
        INSERT INTO playlist_songs
        (playlist_id, song_id, position)
        VALUES (
            ?,
            ?,
            (
                SELECT COALESCE(MAX(position), 0) + 1
                FROM playlist_songs
                WHERE playlist_id = ?
            )
        );
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "Failed to prepare playlist insert.\n";
        return false;
    }

    sqlite3_bind_int(stmt, 1, playlistID);

    sqlite3_bind_text(
        stmt, 2, songID.c_str(),
        -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_int(stmt, 3, playlistID);

    result = sqlite3_step(stmt);

    if (result != SQLITE_DONE) {

    int extendedCode = sqlite3_extended_errcode(db);

    if (extendedCode == SQLITE_CONSTRAINT_PRIMARYKEY ||
        extendedCode == SQLITE_CONSTRAINT_UNIQUE) {

        cout << "This song is already present in this playlist!\n";
    }
    else if (extendedCode == SQLITE_CONSTRAINT_FOREIGNKEY) {

        cout << "Invalid playlist ID or song ID!\n";
    }
    else {

        cout << "Failed to add song: "
             << sqlite3_errmsg(db) << "\n";
    }

    sqlite3_finalize(stmt);
    return false;
    }

    sqlite3_finalize(stmt);

    cout << "Song added to selected playlist successfully!\n";
    return true;
}


// ========================================
// REMOVE SONG FROM DATABASE PLAYLIST
// ========================================

bool Database::removeSongFromPlaylist(
    int playlistID,
    const string& songID
) {
    if (db == nullptr) {
        cout << "Database is not connected!\n";
        return false;
    }

   const char* sql = R"(
        DELETE FROM playlist_songs
        WHERE playlist_id = ? AND song_id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "Failed to prepare playlist removal: "
             << sqlite3_errmsg(db) << "\n";
        return false;
    }

    sqlite3_bind_int(stmt, 1, playlistID);

    sqlite3_bind_text(
        stmt, 2, songID.c_str(), -1, SQLITE_TRANSIENT
    );
    result = sqlite3_step(stmt);

    int changes = sqlite3_changes(db);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE || changes == 0) {
        cout << "Song not found in selected playlist.\n";
        return false;
    }

    cout << "Song removed from database playlist!\n";
    return true;
}


// ========================================
// GET ALL DATABASE PLAYLIST SONGS
// ========================================

vector<Song> Database::getPlaylistSongs(int playlistID) {

    vector<Song> songs;

    const char* sql = R"(
        SELECT s.song_id, s.title, s.artist,
               s.album, s.duration, s.play_count
        FROM songs s
        INNER JOIN playlist_songs ps
            ON s.song_id = ps.song_id
        WHERE ps.playlist_id = ?
        ORDER BY ps.position;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "Failed to retrieve playlist songs: "
             << sqlite3_errmsg(db) << "\n";
        return songs;
    }

    // Bind the selected playlist ID
    sqlite3_bind_int(stmt, 1, playlistID);

    while (sqlite3_step(stmt) == SQLITE_ROW) {

        Song song(
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 0)
            ),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 1)
            ),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 2)
            ),
            reinterpret_cast<const char*>(
                sqlite3_column_text(stmt, 3)
            ),
            sqlite3_column_int(stmt, 4),
            sqlite3_column_int(stmt, 5)
        );

        songs.push_back(song);
    }

    sqlite3_finalize(stmt);

    return songs;
}


// ========================================
// GET DATABASE PLAYLIST SONG COUNT
// ========================================

int Database::getPlaylistSongCount(int playlistID) {

    if (db == nullptr) {
        cout << "Database is not connected!\n";
        return -1;
    }

    const char* sql = R"(
        SELECT COUNT(*)
        FROM playlist_songs
        WHERE playlist_id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;
    int count = 0;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        cout << "SQL error: " << sqlite3_errmsg(db) << "\n";
        return -1;
    }

    sqlite3_bind_int(stmt, 1, playlistID);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);

    return count;
}

// ========================================
// CREATE A NEW PLAYLIST
// ========================================

int Database::createPlaylist(const string& playlistName) {

    if (db == nullptr) {
        cout << "Database is not connected!\n";
        return -1;
    }

    if (playlistName.empty()) {
        cout << "Playlist name cannot be empty!\n";
        return -1;
    }

    const char* sql = R"(
        INSERT INTO playlists (playlist_name)
        VALUES (?);
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "Failed to prepare playlist creation.\n";
        return -1;
    }

    sqlite3_bind_text(
        stmt, 1, playlistName.c_str(),
        -1, SQLITE_TRANSIENT
    );

    result = sqlite3_step(stmt);

    int playlistID = -1;

    if (result == SQLITE_DONE) {
        playlistID = static_cast<int>(
            sqlite3_last_insert_rowid(db)
        );

        cout << "Playlist created successfully!\n";
        cout << "Playlist ID: " << playlistID << "\n";
    }
    else {
        cout << "Failed to create playlist: "
             << sqlite3_errmsg(db) << "\n";
    }

    sqlite3_finalize(stmt);

    return playlistID;
}

// ========================================
// DISPLAY ALL PLAYLISTS
// ========================================

void Database::displayAllPlaylists() {

    if (db == nullptr) {
        cout << "Database is not connected!\n";
        return;
    }

    const char* sql = R"(
        SELECT playlist_id, playlist_name
        FROM playlists
        ORDER BY playlist_id;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "Failed to retrieve playlists!\n";
        return;
    }

    cout << "\n========== ALL PLAYLISTS ==========\n";

    bool found = false;

    while (sqlite3_step(stmt) == SQLITE_ROW) {

        found = true;

        int id = sqlite3_column_int(stmt, 0);

        const char* name = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 1)
        );

        cout << "Playlist ID: " << id << endl;
        cout << "Playlist Name: " << name << endl;
        cout << "----------------------------------\n";
    }

    if (!found) {
        cout << "No playlists found.\n";
    }

    sqlite3_finalize(stmt);
}

// ==========================================
// RENAME EXISTING PLAYLIST
// ==========================================

bool Database::renamePlaylist(
    int playlistID,
    const string& newName
) {

    if (db == nullptr) {
        cout << "Database is not connected!\n";
        return false;
    }

    if (newName.empty()) {
        cout << "Playlist name cannot be empty!\n";
        return false;
    }

    const char* sql = R"(
        UPDATE playlists
        SET playlist_name = ?
        WHERE playlist_id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "SQL Error: " << sqlite3_errmsg(db) << "\n";
        return false;
    }

    sqlite3_bind_text(
        stmt, 1, newName.c_str(), -1, SQLITE_TRANSIENT
    );

    sqlite3_bind_int(stmt, 2, playlistID);

    result = sqlite3_step(stmt);

    int changes = sqlite3_changes(db);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE || changes == 0) {
        cout << "Playlist not found or name unchanged.\n";
        return false;
    }

    cout << "Playlist renamed successfully!\n";
    return true;
}

// ==========================================
// DELETE EXISTING PLAYLIST
// ==========================================

bool Database::deletePlaylist(int playlistID) {

    if (db == nullptr) {
        cout << "Database is not connected!\n";
        return false;
    }

    // Start transaction
    if (sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr)
        != SQLITE_OK) {
        cout << "Failed to start transaction.\n";
        return false;
    }

    // First delete songs belonging to this playlist
    const char* deleteSongsSQL = R"(
        DELETE FROM playlist_songs
        WHERE playlist_id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(
        db, deleteSongsSQL, -1, &stmt, nullptr
    ) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        cout << "Failed to prepare song deletion.\n";
        return false;
    }

    sqlite3_bind_int(stmt, 1, playlistID);

    int result = sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        cout << "Failed to delete playlist songs.\n";
        return false;
    }

    // Now delete the playlist itself
    const char* deletePlaylistSQL = R"(
        DELETE FROM playlists
        WHERE playlist_id = ?;
    )";

    if (sqlite3_prepare_v2(
        db, deletePlaylistSQL, -1, &stmt, nullptr
    ) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        cout << "Failed to prepare playlist deletion.\n";
        return false;
    }

    sqlite3_bind_int(stmt, 1, playlistID);

    result = sqlite3_step(stmt);
    int changes = sqlite3_changes(db);

    sqlite3_finalize(stmt);

    if (result != SQLITE_DONE || changes == 0) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        cout << "Playlist not found.\n";
        return false;
    }

    // Save transaction
    if (sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr)
        != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        cout << "Failed to commit playlist deletion.\n";
        return false;
    }

    cout << "Playlist deleted successfully!\n";
    return true;
}

// Retrieve all songs from SQLite database
vector<Song> Database::getAllSongs() {

    vector<Song> songs;

    if (!isConnected()) {
        cout << "Database is not connected!\n";
        return songs;
    }

    const char* sql = R"(
        SELECT song_id, title, artist, album, duration, play_count
        FROM songs
        ORDER BY title;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "SQL Error: " << sqlite3_errmsg(db) << endl;
        return songs;
    }

    while ((result = sqlite3_step(stmt)) == SQLITE_ROW) {

        Song song;

        song.songID = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 0)
        );

        song.title = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 1)
        );

        song.artist = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 2)
        );

        song.album = reinterpret_cast<const char*>(
            sqlite3_column_text(stmt, 3)
        );

        song.duration = sqlite3_column_int(stmt, 4);

        song.playCount = sqlite3_column_int(stmt, 5);

        songs.push_back(song);
    }

    if (result != SQLITE_DONE) {
        cout << "Database reading error: "
             << sqlite3_errmsg(db) << endl;
    }

    sqlite3_finalize(stmt);

    return songs;
}

bool Database::updatePlaylistOrder(
    int playlistID,
    const vector<Song>& songs
) {
    if (db == nullptr) {
        cout << "Database is not connected!\n";
        return false;
    }

    const char* sql = R"(
        UPDATE playlist_songs
        SET position = ?
        WHERE playlist_id = ? AND song_id = ?;
    )";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    ) != SQLITE_OK) {
        cout << "SQL Error: " << sqlite3_errmsg(db) << "\n";
        return false;
    }

    if (sqlite3_exec(
        db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr
    ) != SQLITE_OK) {
        sqlite3_finalize(stmt);
        return false;
    }

    for (size_t i = 0; i < songs.size(); i++) {

        sqlite3_reset(stmt);
        sqlite3_clear_bindings(stmt);

        sqlite3_bind_int(stmt, 1, static_cast<int>(i + 1));
        sqlite3_bind_int(stmt, 2, playlistID);

        sqlite3_bind_text(
            stmt, 3,
            songs[i].songID.c_str(),
            -1,
            SQLITE_TRANSIENT
        );

        if (sqlite3_step(stmt) != SQLITE_DONE) {

            cout << "Failed to update playlist order: "
                 << sqlite3_errmsg(db) << "\n";

            sqlite3_finalize(stmt);
            sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);

            return false;
        }
    }

    sqlite3_finalize(stmt);

    if (sqlite3_exec(
        db, "COMMIT;", nullptr, nullptr, nullptr
    ) != SQLITE_OK) {

        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    cout << "Shuffled order saved in database!\n";

    return true;
}

// Get the ID of the first existing playlist, or -1 if none exists
int Database::getFirstPlaylistID() {

    if (db == nullptr) {
        return -1;
    }

    const char* sql = R"(
        SELECT playlist_id
        FROM playlists
        ORDER BY playlist_id
        LIMIT 1;
    )";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return -1;
    }

    int playlistID = -1;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        playlistID = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);
    return playlistID;
}

// Check whether a playlist exists in the database
bool Database::playlistExists(int playlistID) {

    if (db == nullptr) {
        cout << "Database is not connected!\n";
        return false;
    }

    const char* sql = R"(
        SELECT 1
        FROM playlists
        WHERE playlist_id = ?
        LIMIT 1;
    )";

    sqlite3_stmt* stmt = nullptr;

    int result = sqlite3_prepare_v2(
        db, sql, -1, &stmt, nullptr
    );

    if (result != SQLITE_OK) {
        cout << "SQL Error: " << sqlite3_errmsg(db) << "\n";
        return false;
    }

    sqlite3_bind_int(stmt, 1, playlistID);

    result = sqlite3_step(stmt);

    bool exists = (result == SQLITE_ROW);

    sqlite3_finalize(stmt);

    return exists;
}