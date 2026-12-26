
#include <iostream>
#include "Playlist.h"

using namespace std;

int main() {

    Playlist playlist;

    Song s1("S101", "Blinding Lights", "The Weeknd", "After Hours", 200);
    Song s2("S102", "Shape of You", "Ed Sheeran", "Divide", 240);
    Song s3("S103", "Perfect", "Ed Sheeran", "Divide", 263);

    cout << "===== PLAYLIST TEST =====\n\n";

    // Test 1: Add songs
    cout << "TEST 1: ADD SONGS\n";

    playlist.addSong(s1);
    playlist.addSong(s2);
    playlist.addSong(s3);

    // Test 2: Display playlist
    cout << "\nTEST 2: DISPLAY PLAYLIST\n";
    playlist.displayPlaylist();

    // Test 3: Play current song
    cout << "\nTEST 3: PLAY CURRENT SONG\n";
    playlist.playCurrentSong();

    // Test 4: Next song
    cout << "\nTEST 4: NEXT SONG\n";
    playlist.nextSong();

    // Test 5: Previous song
    cout << "\nTEST 5: PREVIOUS SONG\n";
    playlist.previousSong();

    // Test 6: Remove song
    cout << "\nTEST 6: REMOVE SONG\n";
    playlist.removeSong("S102");

    // Test 7: Display remaining songs
    cout << "\nTEST 7: DISPLAY REMAINING SONGS\n";
    playlist.displayPlaylist();

    cout << "\n===== PLAYLIST TEST COMPLETED =====\n";

    return 0;
}
