#include <iostream>
#include <string>
#include "songclass2.cpp"
#include "Users.cpp"
#include "BT.cpp"
#include "DLinkedNode.cpp"
#include "DLL.cpp"
#include "BST.cpp"

using namespace std;

void shuffle(DLL<Song> &list) {

if (list.size() == 0) {
    cout << "The playlist is empty" << endl;
    return;
}

cout<<"Choose a type :"<<endl;
cout<<"(1) InOrder"<<endl;
cout<<"(2) PreOrder"<<endl;
cout<<"(3) PostOrder"<<endl;

int t;
if (!(cin >> t)) {
    cin.clear();
    cin.ignore(1000, '\n');
    cout << "Wrong order!" << endl;
    return;
}
cin.ignore(1000, '\n');

if (!(t==1||t==2||t==3)) {
    cout<<"Wrong order!";
    return;
}

vector<Song> playlist;
for (int i = 0; i < list.size(); i++) {
    playlist.push_back(list.get(i));
}

BT<Song> binaryTree;

binaryTree.insert(playlist);

if(t==1) {
    binaryTree.DepthFirstPrint(0);
} else if(t==2) {
    binaryTree.DepthFirstPrint(1);
} else if(t==3) {
    binaryTree.DepthFirstPrint(2);
}

}

void search(vector<Song> &list, string key, int type) {
    
BST<Song> bst;
bst.insert(list);

// type = 0 : song name
// type = 1 : artist name

cout<<"--- Results ---"<<endl;
bst.DepthFirstPrint(0,key,type);

}