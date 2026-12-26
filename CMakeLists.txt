
cmake_minimum_required(VERSION 3.16)

project(MusicStreamingPlaylistManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SQLite header
find_path(SQLITE3_INCLUDE_DIR
    NAMES sqlite3.h
    PATHS C:/msys64/ucrt64/include
    REQUIRED
)

# Find SQLite library
find_library(SQLITE3_LIBRARY
    NAMES sqlite3
    PATHS C:/msys64/ucrt64/lib
    REQUIRED
)

# Create executable
set(SERVICE_SOURCES
    services/AVLTree.cpp
    services/HashTable.cpp
    services/Playlist.cpp
)

add_executable(MusicManager
    src/main.cpp
    database/Database.cpp
    ${SERVICE_SOURCES}
)

# Include directories
target_include_directories(MusicManager PRIVATE
    include
    database
    ${SQLITE3_INCLUDE_DIR}
)

# Link SQLite library
target_link_libraries(MusicManager PRIVATE
    ${SQLITE3_LIBRARY}
)

# Unit test executables
enable_testing()

add_executable(AVLTreeTest
    tests/AVLTreeTest.cpp
    services/AVLTree.cpp
)
target_include_directories(AVLTreeTest PRIVATE include)

add_executable(HashTableTest
    tests/HashTableTest.cpp
    services/HashTable.cpp
)
target_include_directories(HashTableTest PRIVATE include)

add_executable(PlaylistTest
    tests/PlaylistTest.cpp
    services/Playlist.cpp
)
target_include_directories(PlaylistTest PRIVATE include)

add_test(NAME AVLTreeTest COMMAND AVLTreeTest)
add_test(NAME HashTableTest COMMAND HashTableTest)
add_test(NAME PlaylistTest COMMAND PlaylistTest)
