#pragma once
#ifndef LINKEDNODE_H
#define LINKEDNODE_H
#include <string>
#include <sstream>

using namespace std;

template <typename T>

class LinkedNode {

public:
T value;
  LinkedNode * next;
  LinkedNode();
  LinkedNode(T value, LinkedNode * next = 0);
};


template <typename T>

LinkedNode<T>::LinkedNode() {

    this->next = 0;

}


template <typename T>

LinkedNode<T>::LinkedNode(T value, LinkedNode * next) {

  this->value = value;
  this->next = next;

}

#endif