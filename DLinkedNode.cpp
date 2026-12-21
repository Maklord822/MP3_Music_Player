#pragma once
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

template <typename T>

class DLinkedNode {

public:
T value;
  DLinkedNode * next;
  DLinkedNode * previous;
  DLinkedNode();
  DLinkedNode(T value, DLinkedNode * next = 0, DLinkedNode * previous = 0);

};


template <typename T>

DLinkedNode<T>::DLinkedNode() {

    this->next = 0;
    this->previous = 0;

}


template <typename T>

DLinkedNode<T>::DLinkedNode(T value, DLinkedNode * next, DLinkedNode * previous) {

  this->value = value;
  this->next = next;
  this->previous = previous;

}