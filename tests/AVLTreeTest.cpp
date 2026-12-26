
#include <iostream>
#include "../include/AVLTree.h"

using namespace std;

int main() {

    AVLTree tree;

    cout << "\n========== AVL TREE TESTING ==========\n";

    // TEST 1: Insert songs
    cout << "\nTEST 1: INSERT SONGS\n";

    Song s1("S101", "Blinding Lights", "The Weeknd", "After Hours", 200);
    Song s2("S102", "Shape of You", "Ed Sheeran", "Divide", 240);
    Song s3("S103", "Perfect", "Ed Sheeran", "Divide", 260);
    Song s4("S104", "Believer", "Imagine Dragons", "Evolve", 210);
    Song s5("S105", "Starboy", "The Weeknd", "Starboy", 230);

    tree.insert(s1);
    tree.insert(s2);
    tree.insert(s3);
    tree.insert(s4);
    tree.insert(s5);

    // TEST 2: Display songs in sorted order
    cout << "\nTEST 2: DISPLAY SONGS IN SORTED ORDER\n";
    tree.displayInorder();

    // TEST 3: Search an existing song
    cout << "\nTEST 3: SEARCH EXISTING SONG\n";

    Song* result = tree.search("Blinding Lights", "S101");

    if (result != nullptr) {
        cout << "Song found!\n";
        cout << "Song ID: " << result->songID << endl;
        cout << "Title: " << result->title << endl;
        cout << "Artist: " << result->artist << endl;
    } else {
        cout << "Song not found!\n";
    }

    // TEST 4: Search a missing song
    cout << "\nTEST 4: SEARCH MISSING SONG\n";

    result = tree.search("Unknown Song", "S999");

    if (result == nullptr) {
        cout << "Correct: Song does not exist.\n";
    } else {
        cout << "Unexpected result: Song found.\n";
    }

    // TEST 5: Delete a song
    cout << "\nTEST 5: DELETE SONG\n";

    tree.remove("Perfect", "S103");

    // TEST 6: Verify deletion
    cout << "\nTEST 6: VERIFY DELETION\n";

    result = tree.search("Perfect", "S103");

    if (result == nullptr) {
        cout << "Correct: Song successfully deleted!\n";
    } else {
        cout << "Error: Song still exists.\n";
    }

    // TEST 7: Display remaining songs
    cout << "\nTEST 7: DISPLAY REMAINING SONGS\n";

    tree.displayInorder();

    cout << "\n========== TESTING COMPLETED ==========\n";

    return 0;
}
