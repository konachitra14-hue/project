
#ifndef SONG_H
#define SONG_H

#include <string>


struct Song {
    std::string songID;
    std::string title;
    std::string artist;
    std::string album;
    int duration;
    int playCount;

    Song()
        : duration(0), playCount(0) {}

    Song(
        const std::string& id,
        const std::string& songTitle,
        const std::string& songArtist,
        const std::string& songAlbum,
        int songDuration,
        int plays = 0
    ) {
        songID = id;
        title = songTitle;
        artist = songArtist;
        album = songAlbum;
        duration = songDuration;
        playCount = plays;
    }
};

#endif
