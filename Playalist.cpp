// Playlist.cpp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#pragma once
#include <iostream>
#include <string>
#include "songclass2.cpp"
#include "DLinkedNode.cpp"
#include "DLL.cpp"

using namespace std;


class Playlist {

private:
    string playlistName;
    DLL<Song> songs;

public:


    Playlist(string name = "") {
        playlistName = name;
    }

    void setName(string name) {
        playlistName = name;
    }

    string getName() {
        return playlistName;
    }

    bool isEmpty() {
        return songs.size() == 0;
    }


    void addSong(Song s, int position) {

        if (position < 1 || position > songs.size() + 1) {
            cout << "Invalid position." << endl;
            return;
        }

        if (position == 1) {
            songs.addToHead(s);
        }
        else if (position == songs.size() + 1) {
            songs.addToTail(s);
        }
        else {
            songs.addToMiddle(s, position - 1);
        }

        cout << "Song successfully added" << endl;
    }


    void addSong(Song s) {
        addSong(s, songs.size() + 1);
    }


    void deleteSong(int position) {

        if (isEmpty()) {
            cout << "The playlist is empty" << endl;
            return;
        }

        if (position < 1 || position > songs.size()) {
            cout << "Invalid position." << endl;
            return;
        }

        if (position == 1) {
            songs.deleteFromHead();
        }
        else if (position == songs.size()) {
            songs.deleteFromTail();
        }
        else {
            songs.deleteFromMiddle(position - 1);
        }

        cout << "Song deleted successfully" << endl;
    }


    void deleteSongByID(int id) {

        if (isEmpty()) {
            cout << "The playlist is empty" << endl;
            return;
        }

        for (int i = 0; i < songs.size(); i++) {

            Song s = songs.get(i);

            if (s.getID() == id) {
                deleteSong(i + 1);
                return;
            }
        }

        cout << "Song doesn't exist" << endl;
    }


    void displayPlaylist() {

        cout << "Playlist Name: " << playlistName << endl;

        if (isEmpty()) {
            cout << "The playlist is empty" << endl;
            return;
        }

        for (int i = 0; i < songs.size(); i++) {

            Song s = songs.get(i);

            cout << "------------------" << endl;
            s.displaySong();
        }
    }


    void showTotalSongs() {
        cout << "Total Songs: " << songs.size() << endl;
    }


    int getTotalSongs() {
        return songs.size();
    }


    DLL<Song>& getSongs() {
        return songs;
    }

        bool hasSong(int id) {
        for (int i = 0; i < songs.size(); i++) {
            Song s = songs.get(i);
            if (s.getID() == id) {
                return true;
            }
        }
        return false;
    }

    // replaces every copy of this song (same ID) with the new version
    void updateSong(Song updated) {
        for (int i = 0; i < songs.size(); i++) {
            Song s = songs.get(i);
            if (s.getID() != updated.getID()) {
                continue;
            }

            // remove the old copy
            if (i == 0) {
                songs.deleteFromHead();
            } else if (i == songs.size() - 1) {
                songs.deleteFromTail();
            } else {
                songs.deleteFromMiddle(i);
            }

            // insert the new one at the same place
            if (i == 0) {
                songs.addToHead(updated);
            } else if (i == songs.size()) {
                songs.addToTail(updated);
            } else {
                songs.addToMiddle(updated, i);
            }
        }
    }

void removeDuplicateSongs() {

    if (isEmpty()) {
        cout << "The playlist is empty." << endl;
        return;
    }
    int removed = 0;
    for (int i = 0; i < songs.size(); i++) {
        Song current = songs.get(i);
        for (int j = i + 1; j < songs.size(); j++) {
            Song next = songs.get(j);
            if (current.getID() == next.getID()) {
                deleteSong(j + 1);
                j--;
                removed++;
            }
        }
    }

    if (removed == 0)
        cout << "No duplicate songs found" << endl;
    else
        cout << removed << " duplicate songs removed" << endl;
}

};

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
