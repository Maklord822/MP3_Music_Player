#pragma once
#include <string>
#include <sstream>

using namespace std;

template <typename T>

class TreeNode {

public:
  T value;
  TreeNode* left;
  TreeNode* right;
  TreeNode() {
    left = right = nullptr;
  }

  TreeNode(T key, TreeNode* leftt = nullptr, TreeNode* rightt = nullptr) {
    value = key;
    left = leftt;
    right = rightt;
  }

};