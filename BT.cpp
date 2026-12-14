#pragma once
#include <string>
#include <sstream>
#include <iostream>
#include <vector>
#include "TreeNode.cpp"
#include "songclass2.cpp"

using namespace std;

template <typename T>

class BT {

private:
 TreeNode<T>* root;
  void clearer(TreeNode<T>* node);
    int height(TreeNode<T>* node);
     void printInorder(TreeNode<T>* node);
     void printPreorder(TreeNode<T>* node);
     void printPostorder(TreeNode<T>* node);
    int drawNode(TreeNode<T>* node, int row, int& column, vector<string>& lines);
public:
     BT();
  void insert(const vector<T>& playlist);
  void clear();
  bool isEmpty();
  void DepthFirstPrint(int order);
   void printTree();
     int getHeight();
  ~BT();
};

template <typename T>
BT<T>::BT() {
    root = 0;
}


template <typename T>
void BT<T>::insert(const vector<T>& playlist) {
    int size = playlist.size();
    if (size == 0) return;

   
    vector<TreeNode<T>*> nodes(size);
    for (int i = 0; i < size; i++)
        nodes[i] = new TreeNode<T>(playlist[i]);

  
    for (int i = 0; i < size / 2; i++) {
        nodes[i]->left = nodes[2*i + 1];        
        if (2*i + 2 < size)
            nodes[i]->right = nodes[2*i + 2];
    }

    root = nodes[0];
}

template <typename T>
void BT<T>::clear() {


 clearer(root);
 root = nullptr;


}


template <typename T>
void BT<T>::clearer(TreeNode<T>*node) {

    if (node==nullptr) return;

    clearer(node->left);
    clearer(node->right);
    delete node;

}


template <typename T>
bool BT<T>::isEmpty() {

 return root == 0;

}


template <typename T>
void BT<T>::DepthFirstPrint(int order) {

    cout<<"[ ";

    if (order==0) {
      printInorder(root);
    } else if (order==1) {
        printPreorder(root);
    } else if (order==2) {
        printPostorder(root);
    } else {
        cout<<" ]";
        cout<<endl;
        return;
    }

    cout<<" ]";
    cout<<endl;

}


template <typename T>
void BT<T>::printInorder(TreeNode<T>* node) {

  if (node==nullptr) {
    return;
  }

 printInorder(node->left);
 cout<<node->value<<" ";
 printInorder(node->right);

}


template <typename T>
void BT<T>::printPreorder(TreeNode<T>* node) {

  if (node==nullptr) {
    return;
  }

 cout<<node->value<<" "; 
 printPreorder(node->left);
 printPreorder(node->right);

}


template <typename T>
void BT<T>::printPostorder(TreeNode<T>* node) {

  if (node==nullptr) {
    return;
  }

 printPostorder(node->left);
 printPostorder(node->right);
 cout<<node->value<<" ";

}



template <typename T>
int BT<T>::getHeight() {

 if (isEmpty()) return -1;

 return height(root);

}


template <typename T>
int BT<T>::height(TreeNode<T>* node) {

 if (node==nullptr) {
    return -1;
 }

if (node->left==nullptr&&node->right==nullptr) {
    return 0;
} else if (node->left==nullptr) {
    return 1 + height(node->right);
} else if (node->right==nullptr) {
      return 1 + height(node->left);
} else {
   
    int leftHeight = height(node->left);
    int rightHeight = height(node->right);

    return 1 + (leftHeight >= rightHeight ? leftHeight : rightHeight);
}

}




// puts a character at a given position, padding the line with spaces if needed
inline void placeChar(string& line, int pos, char c) {
    if ((int)line.length() <= pos) line.resize(pos + 1, ' ');
    line[pos] = c;
}

template <typename T>
void BT<T>::printTree() {

    if (isEmpty()) {
        cout << "[ ]" << endl;
        return;
    }

    // each level needs a line for values and a line for branches
    vector<string> lines(2 * getHeight() + 1);
    int column = 0;

    drawNode(root, 0, column, lines);

    for (const string& line : lines) cout << line << endl;
}

// draws the subtree and returns the column of this node's middle
template <typename T>
int BT<T>::drawNode(TreeNode<T>* node, int row, int& column, vector<string>& lines) {

    if (node == nullptr) return -1;

    // 1. left subtree first, so it takes the columns on the left
    int leftPos = drawNode(node->left, row + 2, column, lines);

    // 2. this node
    stringstream ss;
    ss << node->value;
    string text = ss.str();

    int start = column;
    int end = start + text.length();

    lines[row].resize(start, ' ');
    lines[row] += text;
    column = end + 1;

    // 3. right subtree
    int rightPos = drawNode(node->right, row + 2, column, lines);

    // 4. branches
    if (leftPos != -1) {
        for (int i = leftPos + 2; i < start; i++) placeChar(lines[row], i, '_');
        placeChar(lines[row + 1], leftPos + 1, '/');
    }
    if (rightPos != -1) {
        for (int i = end; i < rightPos - 1; i++) placeChar(lines[row], i, '_');
        placeChar(lines[row + 1], rightPos - 1, '\\');
    }

    return start + text.length() / 2;
}


template <typename T>
BT<T>::~BT() {

 clear();
 root = nullptr;


}