#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include "songclass2.cpp"
#include "Users.cpp"
#include "Playalist.cpp"
#include "RecentlyPlayed.cpp"
#include "Searchistory.cpp"
#include "Shuffle_Search.cpp"

using namespace std;

vector<Song> library;
vector<Playlist*> playlists;
RecentlyPlayed recent;
Searchistory history;
int nextID = 1;

string readLine() {
    string s;
    if (!getline(cin, s)) {
        exit(0);
    }
    return s;
}

int readInt() {
    string s = readLine();
    if (s.length() == 0 || s.length() > 6) {
        return -1;
    }
    for (int i = 0; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') {
            return -1;
        }
    }
    return stoi(s);
}

int findSongIndex(int id) {
    for (int i = 0; i < library.size(); i++) {
        if (library[i].getID() == id) {
            return i;
        }
    }
    return -1;
}

void updateAllPlaylists(Song s) {
    for (int i = 0; i < playlists.size(); i++) {
        playlists[i]->updateSong(s);
    }
}

void loadSongs() {
    library.push_back(Song("Imagine", "John Lennon", nextID++, 0));
    library.push_back(Song("Yesterday", "The Beatles", nextID++, 0));
    library.push_back(Song("Hello", "Adele", nextID++, 0));
    library.push_back(Song("Thunder", "Imagine Dragons", nextID++, 0));
    library.push_back(Song("Perfect", "Ed Sheeran", nextID++, 0));
}

void addNewSong() {
    cout << "Title: ";
    string t = readLine();
    cout << "Artist: ";
    string a = readLine();
    if (t == "" || a == "") {
        cout << "Title and artist cannot be empty." << endl;
        return;
    }
    Song s(t, a, nextID, 0);
    nextID++;
    library.push_back(s);
    cout << "Song added with ID " << s.getID() << endl;
}

void showLibrary() {
    if (library.size() == 0) {
        cout << "The library is empty." << endl;
        return;
    }
    for (int i = 0; i < library.size(); i++) {
        cout << "------------------" << endl;
        library[i].displaySong();
    }
}

void editLibrarySong() {
    cout << "Song ID: ";
    int id = readInt();
    int i = findSongIndex(id);
    if (i == -1) {
        cout << "Invalid song ID." << endl;
        return;
    }
    cout << "New title: ";
    string t = readLine();
    cout << "New artist: ";
    string a = readLine();
    if (t == "" || a == "") {
        cout << "Title and artist cannot be empty." << endl;
        return;
    }
    int plays = library[i].getNumberOfTimesPlayed();
    library[i].editSong(t, a, id, plays);
    updateAllPlaylists(library[i]);
}

void deleteLibrarySong() {
    cout << "Song ID: ";
    int id = readInt();
    int i = findSongIndex(id);
    if (i == -1) {
        cout << "Invalid song ID." << endl;
        return;
    }
    for (int j = 0; j < playlists.size(); j++) {
        while (playlists[j]->hasSong(id)) {
            playlists[j]->deleteSongByID(id);
        }
    }
    library.erase(library.begin() + i);
    cout << "Song removed from the library." << endl;
}

void libraryMenu() {
    int choice = -1;
    while (choice != 0) {
        bool isAdmin = (user == "admin");

        cout << endl;
        cout << "--- Library ---" << endl;
        cout << "2. Show all songs" << endl;
        if (isAdmin) {
            cout << "1. Add song" << endl;
            cout << "3. Edit song" << endl;
            cout << "4. Delete song" << endl;
        }
        cout << "0. Back" << endl;
        cout << "Choice: ";
        choice = readInt();

        if (choice == 2) {
            showLibrary();
        } else if (!isAdmin && (choice == 1 || choice == 3 || choice == 4)) {
            cout << "Only the admin can do that." << endl;
        } else if (choice == 1) {
            addNewSong();
        } else if (choice == 3) {
            editLibrarySong();
        } else if (choice == 4) {
            deleteLibrarySong();
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    }
}

void playSelectedSong(int id) {
    playSong(library, id, recent);
    int i = findSongIndex(id);
    if (i != -1) {
        updateAllPlaylists(library[i]);
    }
}

int choosePlaylist() {
    if (playlists.size() == 0) {
        cout << "There are no playlists yet." << endl;
        return -1;
    }
    for (int i = 0; i < playlists.size(); i++) {
        cout << i + 1 << ". " << playlists[i]->getName();
        cout << " (" << playlists[i]->getTotalSongs() << " songs)" << endl;
    }
    cout << "Playlist number: ";
    int n = readInt();
    if (n < 1 || n > (int)playlists.size()) {
        cout << "Invalid playlist number." << endl;
        return -1;
    }
    return n - 1;
}

void playlistMenu(Playlist* p) {
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "--- Playlist: " << p->getName() << " ---" << endl;
        cout << "1. Add song" << endl;
        cout << "2. Delete song by position" << endl;
        cout << "3. Delete song by ID" << endl;
        cout << "4. Show playlist" << endl;
        cout << "5. Total songs" << endl;
        cout << "6. Remove duplicate songs" << endl;
        cout << "7. Shuffle" << endl;
        cout << "8. Play song" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        choice = readInt();
        if (choice == 1) {
            cout << "Song ID: ";
            int id = readInt();
            int i = findSongIndex(id);
            if (i == -1) {
                cout << "Invalid song ID." << endl;
            } else {
                cout << "Position (0 for the end): ";
                int pos = readInt();
                if (pos == 0) {
                    p->addSong(library[i]);
                } else {
                    p->addSong(library[i], pos);
                }
            }
        } else if (choice == 2) {
            cout << "Position: ";
            int pos = readInt();
            p->deleteSong(pos);
        } else if (choice == 3) {
            cout << "Song ID: ";
            int id = readInt();
            p->deleteSongByID(id);
        } else if (choice == 4) {
            p->displayPlaylist();
        } else if (choice == 5) {
            p->showTotalSongs();
        } else if (choice == 6) {
            p->removeDuplicateSongs();
        } else if (choice == 7) {
            shuffle(p->getSongs());
        } else if (choice == 8) {
            cout << "Song ID: ";
            int id = readInt();
            if (p->hasSong(id)) {
                playSelectedSong(id);
            } else {
                cout << "This song is not in the playlist." << endl;
            }
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    }
}

void playlistsMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "--- Playlists ---" << endl;
        cout << "1. Create playlist" << endl;
        cout << "2. Show playlists" << endl;
        cout << "3. Open playlist" << endl;
        cout << "4. Rename playlist" << endl;
        cout << "5. Delete playlist" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        choice = readInt();
        if (choice == 1) {
            cout << "Playlist name: ";
            string name = readLine();
            if (name == "") {
                cout << "Name cannot be empty." << endl;
            } else {
                playlists.push_back(new Playlist(name));
                cout << "Playlist created." << endl;
            }
        } else if (choice == 2) {
            if (playlists.size() == 0) {
                cout << "There are no playlists yet." << endl;
            }
            for (int i = 0; i < playlists.size(); i++) {
                cout << i + 1 << ". " << playlists[i]->getName();
                cout << " (" << playlists[i]->getTotalSongs() << " songs)" << endl;
            }
        } else if (choice == 3) {
            int i = choosePlaylist();
            if (i != -1) {
                playlistMenu(playlists[i]);
            }
        } else if (choice == 4) {
            int i = choosePlaylist();
            if (i != -1) {
                cout << "New name: ";
                string name = readLine();
                if (name == "") {
                    cout << "Name cannot be empty." << endl;
                } else {
                    playlists[i]->setName(name);
                    cout << "Playlist renamed." << endl;
                }
            }
        } else if (choice == 5) {
            int i = choosePlaylist();
            if (i != -1) {
                delete playlists[i];
                playlists.erase(playlists.begin() + i);
                cout << "Playlist deleted." << endl;
            }
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    }
}

void searchMenu() {
    cout << "1. Search by title" << endl;
    cout << "2. Search by artist" << endl;
    cout << "Choice: ";
    int c = readInt();
    if (c != 1 && c != 2) {
        cout << "Invalid choice." << endl;
        return;
    }
    cout << "Search for: ";
    string key = readLine();
    if (key == "") {
        cout << "Search text cannot be empty." << endl;
        return;
    }
    history.addsearch(key);
    search(library, key, c - 1);
}

void historyMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "--- Search History ---" << endl;
        cout << "1. Show history" << endl;
        cout << "2. Clear history" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        choice = readInt();
        if (choice == 1) {
            history.showhistory();
        } else if (choice == 2) {
            history.clearhistory();
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    }
}

void recentMenu() {
    int choice = -1;
    while (choice != 0) {
        cout << endl;
        cout << "--- Recently Played ---" << endl;
        cout << "1. Show last played song" << endl;
        cout << "2. Show all recently played songs" << endl;
        cout << "0. Back" << endl;
        cout << "Choice: ";
        choice = readInt();
        if (choice == 1) {
            recent.showLastPlayed();
        } else if (choice == 2) {
            recent.showRecentlyPlayed();
        } else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    }
}

bool loginScreen() {
    while (true) {
        cout << endl;
        cout << "=== MP3 Music Player ===" << endl;
        cout << "1. Login" << endl;
        cout << "2. Register" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        int c = readInt();
        if (c == 1) {
            cout << "Username: ";
            string name = readLine();
            if (login(name)) {
                cout << "Welcome " << user << endl;
                return true;
            }
            cout << "User not found." << endl;
        } else if (c == 2) {
            cout << "Choose a username: ";
            string name = readLine();
            if (name == "") {
                cout << "Username cannot be empty." << endl;
            } else if (registerUser(name)) {
                cout << "Account created. Welcome " << user << endl;
                return true;
            } else {
                cout << "Username already exists." << endl;
            }
        } else if (c == 0) {
            return false;
        } else {
            cout << "Invalid choice." << endl;
        }
    }
}

int main() {
    loadSongs();
    bool running = true;
    while (running) {
        if (!loginScreen()) {
            break;
        }
        bool loggedIn = true;
        while (loggedIn) {
            cout << endl;
            cout << "=== Main Menu (" << user << ") ===" << endl;
            cout << "1. Library" << endl;
            cout << "2. Playlists" << endl;
            cout << "3. Play a song" << endl;
            cout << "4. Search" << endl;
            cout << "5. Search history" << endl;
            cout << "6. Recently played" << endl;
            cout << "7. Logout" << endl;
            cout << "0. Exit" << endl;
            cout << "Choice: ";
            int choice = readInt();
            switch (choice) {
            case 1:
                libraryMenu();
                break;
            case 2:
                playlistsMenu();
                break;
            case 3:
                cout << "Song ID: ";
                playSelectedSong(readInt());
                break;
            case 4:
                searchMenu();
                break;
            case 5:
                historyMenu();
                break;
            case 6:
                recentMenu();
                break;
            case 7:
                logout();
                loggedIn = false;
                break;
            case 0:
                logout();
                loggedIn = false;
                running = false;
                break;
            default:
                cout << "Invalid choice." << endl;
            }
        }
    }
    for (int i = 0; i < playlists.size(); i++) {
        delete playlists[i];
    }
    cout << "Goodbye!" << endl;
    return 0;
}
