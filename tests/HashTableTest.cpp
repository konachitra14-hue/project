
#include <iostream>
#include "../include/HashTable.h"

using namespace std;

int main() {

    cout << "\n===== HASH TABLE TESTING =====\n";

    // Create Hash Table object
    HashTable hashTable;

    // Create sample songs
    Song song1(
        "T901", "Blinding Lights", "The Weeknd",
        "After Hours", 200, 0
    );

    Song song2(
        "T902", "Perfect", "Ed Sheeran",
        "Divide", 263, 0
    );

    // TEST 1: Insert songs
    cout << "\nTEST 1: INSERT SONGS\n";

    hashTable.insert(song1);
    hashTable.insert(song2);

    // TEST 2: Search for a song
    cout << "\nTEST 2: SEARCH SONG\n";

    Song* foundSong = hashTable.search("T901");

    if (foundSong != nullptr) {
        cout << "Song Found!\n";
        cout << "ID: " << foundSong->songID << endl;
        cout << "Title: " << foundSong->title << endl;
        cout << "Artist: " << foundSong->artist << endl;
    } else {
        cout << "Song Not Found!\n";
    }

    // TEST 3: Search for a missing song
    cout << "\nTEST 3: SEARCH MISSING SONG\n";

    if (hashTable.search("T999") == nullptr) {
        cout << "Correct: Song does not exist.\n";
    }

    // TEST 4: Display Hash Table
    cout << "\nTEST 4: DISPLAY HASH TABLE\n";

    hashTable.display();

    // TEST 5: Remove a song
    cout << "\nTEST 5: REMOVE SONG\n";

    hashTable.remove("T901");

    // TEST 6: Verify deletion
    cout << "\nTEST 6: VERIFY DELETION\n";

    if (hashTable.search("T901") == nullptr) {
        cout << "Song successfully removed!\n";
    } else {
        cout << "Song removal failed!\n";
    }

    cout << "\n===== TESTING COMPLETED =====\n";

    return 0;
}
