#pragma once 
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
    int getID(){
        return ID;
    }
    int getNumberOfTimesPlayed(){
        return number_of_times_played;
    }
    void incrementPlayCount()
    {
        
    number_of_times_played++;
    }

    string getTitle(){
        return title;
    }
    string getArtist(){
        return artist;
    }
    void checkSong(){
        if(title == "" && artist == "" && ID == 0 && number_of_times_played == 0){
            cout << "Song is empty." << endl;
        }else{
            cout << "Song is not empty." << endl;
        }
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
    void editSong(string t = "", string a = "", int id = 0, int n = 0){
        title = t;
        artist = a;
        ID = id;
        number_of_times_played = n;
        cout << "Song edited successfully." << endl;
    }

 // new: lets you write cout << song
    friend ostream& operator<<(ostream& out, const Song& s) {
        out << s.title;
        return out;
    }

    // new: lets sort() compare two songs
    friend bool operator<(const Song& a, const Song& b) {
        return a.title < b.title;
    }

    friend bool operator==(const Song& a, const Song& b) {
    return a.title == b.title;
}

friend bool operator>(const Song& a, const Song& b) {
    return b < a;
}

};
