#pragma once
#include <string>
#include <sstream>
#include <iostream>
#include <vector>
#include <algorithm>
#include "TreeNode.cpp"
#include "NodeQueueList.cpp"

using namespace std;

template <typename T>

class BST {

private:
  TreeNode<T> * root;
  TreeNode<T>* build(const vector<T>& v, int low, int high); 
    int height(TreeNode<T>* node);
     int drawNode(TreeNode<T>* node, int row, int& column, vector<string>& lines);
     void clearer(TreeNode<T>* node);
     void printInorder(TreeNode<T>* node, string key, int type);
     void printPreorder(TreeNode<T>* node);
     void printPostorder(TreeNode<T>* node);
     bool isBalancedCheck(TreeNode<T>* node);

public:
  BST();
  void insert(const vector<T>& playlist);
  //void insert(T value);
  void remove(T value);
  TreeNode<T> * search(T value);
  bool exists(T value);
  void clear();
  bool isEmpty();
  void BreadFirstPrint();
  void DepthFirstPrint(int order, string key, int type);
  int getHeight();
  int getLevel(T value);
  bool isBalanced();
   void printTree();
  ~BST();

};

template <typename T>
BST<T>::BST() {
    root = 0;
}

template <typename T>
TreeNode<T>* BST<T>::build(const vector<T>& v, int low, int high) {
    if (low > high) return nullptr;

    int mid = low + (high - low) / 2;
    TreeNode<T>* node = new TreeNode<T>(v[mid]);

    node->left  = build(v, low, mid - 1);
    node->right = build(v, mid + 1, high);

    return node;
}

template <typename T>
void BST<T>::insert(const vector<T>& playlist) {
    if (playlist.empty()) return;

    vector<T> sorted = playlist;          
    sort(sorted.begin(), sorted.end());

    root = build(sorted, 0, static_cast<int>(sorted.size()) - 1);
}

// template <typename T>
// void BST<T>::insert(T value) {

//  if (isEmpty()) {root = new TreeNode<T>(value); return;}

//  TreeNode<T>* counterNode = root;
// while (true) {
//     if (value == counterNode->value) {
//         break;                                   
//     } else if (value < counterNode->value) {
//         if (counterNode->left == 0) {
//             TreeNode<T>* newNode = new TreeNode<T>(value);
//             counterNode->left = newNode;        
//             break;
//         } else {
//             counterNode = counterNode->left;
//         }
//     } else {
//         if (counterNode->right == 0) {
//             TreeNode<T>* newNode = new TreeNode<T>(value);
//             counterNode->right = newNode;       
//             break;
//         } else {
//             counterNode = counterNode->right;
//         }
//     }
// }

// }

template <typename T>
bool BST<T>::isEmpty() {

 return root == 0;

}

template <typename T>
bool BST<T>::exists(T value) {

    return search(value)!=nullptr;

}


template <typename T>
void BST<T>::remove(T value) {

 if (isEmpty()) return;

 TreeNode<T>*parent =nullptr, * node = root;

 while (node!=nullptr) {

  if (node->value==value) {
    break;
  }

  if (node->value>value) {
    parent = node;
    node = node->left;
  } else if (node->value<value) {
    parent = node;
    node = node->right;
  }

 }

 if (node==nullptr) {
    return;
 }

 TreeNode<T>* tmp = node;  

if (node->left == nullptr || node->right == nullptr) {

    TreeNode<T>* child = (node->left != nullptr) ? node->left : node->right;

    if (parent == nullptr) {          
        root = child;
    } else if (parent->left == node) {
        parent->left = child;
    } else {
        parent->right = child;
    }

} else {

    TreeNode<T>* prev = node;         
    tmp = node->left;

    while (tmp->right != nullptr) {
        prev = tmp;
        tmp = tmp->right;
    }

    node->value = tmp->value;

    if (prev == node) {
        prev->left = tmp->left;
    } else {
        prev->right = tmp->left;
    }
}

delete tmp;

}

template<typename T>
TreeNode<T>* BST<T>::search(T value) {

 if (isEmpty()) return nullptr;

 TreeNode<T>* node = root;

 while (node!=nullptr) {

  if (node->value==value) {
    return node;
  }

  if (node->value>value) {
    node = node->left;
  } else if (node->value<value) {
    node = node->right;
  }

 }

 return node;

}

template <typename T>
int BST<T>::getLevel(T value) {
    TreeNode<T>* node = root;
    int level = 0;
    while (node != nullptr) {
        if (value == node->value) return level;
        node = (value < node->value) ? node->left : node->right;
        level++;
    }
    return -1;
}

template <typename T>
int BST<T>::getHeight() {

 if (isEmpty()) return -1;

 return height(root);

}


template <typename T>
int BST<T>::height(TreeNode<T>* node) {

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
void BST<T>::clear() {

 clearer(root);
 root = nullptr;

}


template <typename T>
void BST<T>::clearer(TreeNode<T>*node) {

    if (node==nullptr) return;

    clearer(node->left);
    clearer(node->right);
    delete node;

}


template <typename T>
void BST<T>::BreadFirstPrint() {

if(isEmpty()) {
    cout<<"[ ]"<<endl;
    return;
}

NodeQueueList<TreeNode<T>*> printer;

printer.enqueue(root);

cout<<"[ ";

while (!printer.isEmpty()) {

  TreeNode<T>* dequeuedNode = printer.dequeue();
 cout << dequeuedNode->value << " ";
  if (dequeuedNode->left!=0) {
    printer.enqueue(dequeuedNode->left);
  }  if (dequeuedNode->right!=0) {
    printer.enqueue(dequeuedNode->right);
  }
     
}

cout<<"]";
cout<<endl;

}

template <typename T>
void BST<T>::DepthFirstPrint(int order, string key, int type) {

  //  cout<<"[ ";

    if (order==0) {
      printInorder(root, key, type);
    } else if (order==1) {
        printPreorder(root);
    } else if (order==2) {
        printPostorder(root);
    } else {
   //     cout<<" ]";
        cout<<endl;
        return;
    }

   // cout<<" ]";
    cout<<endl;

}


template <typename T>
void BST<T>::printInorder(TreeNode<T>* node, string key, int type) {

  if (node==nullptr) {
    return;
  }

 printInorder(node->left);

if (type==0) {

    string title = node->value.getTitle();

     bool contains = title.find(key) != std::string::npos;

   if (contains) {
    cout << node->value.getTitle() << " (" << node->value.getID() << ") "<<endl;
}
} else if (type==1) {

     string artist = node->value.getArtist();

     bool contains = artist.find(key) != std::string::npos;

   if (contains) {
    cout << node->value.getTitle() << " (" << node->value.getID() << ") "<<endl;
}

}

// cout<<node->value<<" ";
 printInorder(node->right);

}


template <typename T>
void BST<T>::printPreorder(TreeNode<T>* node) {

  if (node==nullptr) {
    return;
  }

 cout<<node->value<<" "; 
 printPreorder(node->left);
 printPreorder(node->right);

}


template <typename T>
void BST<T>::printPostorder(TreeNode<T>* node) {

  if (node==nullptr) {
    return;
  }

 printPostorder(node->left);
 printPostorder(node->right);
 cout<<node->value<<" ";

}

template <typename T>
bool BST<T>::isBalanced() {
 

 return isBalancedCheck(root);



}

template <typename T>
bool BST<T>::isBalancedCheck(TreeNode<T>* node) {

    if (node==nullptr) {
        return true;
    }
    
 int leftHeight = height(node->left);
 int rightHeight = height(node->right);

 if (!(leftHeight-rightHeight==0||leftHeight-rightHeight==1||leftHeight-rightHeight==-1)) {
    return false;
 }

return isBalancedCheck(node->left) && isBalancedCheck(node->right);

 }

// puts a character at a given position, padding the line with spaces if needed
inline void placeChar(string& line, int pos, char c) {
    if ((int)line.length() <= pos) line.resize(pos + 1, ' ');
    line[pos] = c;
}

template <typename T>
void BST<T>::printTree() {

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
int BST<T>::drawNode(TreeNode<T>* node, int row, int& column, vector<string>& lines) {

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
BST<T>::~BST() {

 clear();
 root = nullptr;


}