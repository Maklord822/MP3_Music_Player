#include <iostream>
#include <string>

using namespace std;
class Song {
private:
    string title;
    string artist;
    int ID ;
    int number_of_times_played;
    public:
    Song(){
        title = "";
        artist = "";
        ID = 0;
        number_of_times_played = 0;
    }
    Song(string t, string a, int id, int n){
        title = t;
        artist = a;
        ID = id;
        number_of_times_played = n;
    }
    void deleteSong(){
        title = "";
        artist = "";
        ID = 0;
        number_of_times_played = 0;
        cout << "Song deleted successfully." << endl;
    }
    void displaySong(){
        cout << "Title: " << title << endl;
        cout << "Artist: " << artist << endl;
        cout << "ID: " << ID << endl;
        cout << "Number of times played: " << number_of_times_played << endl;
    }
    void editSong(string t = Song().title, string a = Song().artist, int id = Song().ID, int n = Song().number_of_times_played){
        title = t;
        artist = a;
        ID = id;
        number_of_times_played = n;
        cout << "Song edited successfully." << endl;
    }

};

int main() {
   
    cout <<"test test test" << endl;
    
    return 0;
}