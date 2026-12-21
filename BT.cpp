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
public:
     BT();
  void insert(const vector<T>& playlist);
  void clear();
  bool isEmpty();
  void DepthFirstPrint(int order);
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

template <typename T>
BT<T>::~BT() {

 clear();
 root = nullptr;


}