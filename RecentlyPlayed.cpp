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

        cout << "Last played song: "
             << history.peek() << endl;
    }

    void showRecentlyPlayed()
    {
        if (history.isempty())
        {
            cout << "No songs played." << endl;
            return;
        }

        cout << "Recently played songs:" << endl;
        history.display();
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