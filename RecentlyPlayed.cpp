#pragma once

#include <iostream>
#include <vector>
#include "songclass.cpp"
#include "Stack.cpp"

using namespace std;

class RecentlyPlayed
{
private:
    Stack<Song> history;

public:

    void addPlayedSong(Song song)
    {
        history.push(song);
    }


    void showLastPlayed()
    {
        if (history.isempty())
        {
            cout << "No songs played." << endl;
            return;
        }

        Song song = history.peek();

        song.displaySong();
    }


    void showRecentlyPlayed()
    {
        if (history.isempty())
        {
            cout << "No songs played." << endl;
            return;
        }

        Stack<Song> temp;

        cout << "Recently played songs:" << endl;

        while (!history.isempty())
        {
            Song song = history.peek();

            song.displaySong();

            temp.push(song);

            history.pop();
        }

        while (!temp.isempty())
        {
            history.push(temp.peek());

            temp.pop();
        }
    }
};


inline void playSong(vector<Song>& library,
                     int id,
                     RecentlyPlayed& recent)
{
    for (int i = 0; i < library.size(); i++)
    {
        if (library[i].getID() == id)
        {
            library[i].incrementPlayCount();

            recent.addPlayedSong(library[i]);

            cout << "Playing: "
                 << library[i].getTitle() << endl;

            return;
        }
    }

    cout << "Invalid song ID." << endl;
}