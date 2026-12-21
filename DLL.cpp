#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include "DLinkedNode.cpp"

using namespace std;

template <typename T>

class DLL {

private:

DLinkedNode<T> * head;
 DLinkedNode<T> * tail;

public:

  DLL();
  void addToHead(T value);
  void addToTail(T value);
  void addToMiddle(T value, int location);
  void deleteFromHead();
  void deleteFromTail();
  void deleteFromMiddle(int location);
  T get(int location);
  int search(T value);
  void clear();
  int size();
  
  string toString();

 ~DLL();

};

template <typename T>
DLL<T>::DLL() {

 head = tail = nullptr;

}


template <typename T>
void DLL<T>::addToHead(T value) {

  if (head==nullptr) {

    DLinkedNode<T> * node = new DLinkedNode<T>(value);
    head = node;

  } else {

   DLinkedNode<T> * node = new DLinkedNode<T>(value, head);
   head->previous = node;
   head = node;

  }

  if (tail==nullptr) {
    tail = head;
  }

}


template <typename T>
void DLL<T>::addToTail(T value) {

    DLinkedNode<T> * node = new DLinkedNode<T>(value);

    if (tail==nullptr) {

    head = tail = node;

    } else {

    tail->next = node;
    node->previous = tail;
    tail = node;
    }

}

template <typename T>
void DLL<T>::addToMiddle(T value, int location) {
    int currentSize = size();
    if (location > currentSize || location < 0) {
        throw out_of_range("Index out of bounds");
    }

    if (location == 0) {
        addToHead(value);
        return;
    }

    if (location == currentSize) {
    addToTail(value);
    return;
}

    DLinkedNode<T>* nodeCounter = head;
    for (int i = 0; i < location; i++) {
        nodeCounter = nodeCounter->next;
    }

    
    DLinkedNode<T>* prevNodeCounter = nodeCounter->previous;
    
  
    DLinkedNode<T>* newNode = new DLinkedNode<T>(value, nodeCounter, prevNodeCounter);
    
    prevNodeCounter->next = newNode;
    nodeCounter->previous = newNode;
}

template <typename T>
void DLL<T>::deleteFromHead() {

if (head == nullptr) throw out_of_range("List is empty");

DLinkedNode<T> * node = head;
head = head->next;
 if (head == nullptr) tail = nullptr; 
 else head->previous = nullptr;
delete node;


}

template <typename T>
void DLL<T>::deleteFromTail() {

if (tail == nullptr) throw out_of_range("List is empty");

DLinkedNode<T> * node = tail;
tail = tail->previous;
if (tail == nullptr) head = nullptr;
else tail->next = nullptr;
delete node;


}

template <typename T>
void DLL<T>::deleteFromMiddle(int location) {

 if (location >= size() || location < 0) {
        throw out_of_range("Index out of bounds");
    }


if (location==0) {
    deleteFromHead();
    return;
}

if (location==size()-1) {
    deleteFromTail();
    return;
}

 DLinkedNode<T>* nodeCounter = head;
    for (int i = 0; i < location; i++) {
        nodeCounter = nodeCounter->next;
    }

    nodeCounter->previous->next = nodeCounter->next;
    nodeCounter->next->previous = nodeCounter->previous;
    delete nodeCounter;


}


template <typename T>
T DLL<T>::get(int location) {

if (location >= size() || location < 0) {
        throw out_of_range("Index out of bounds");
    }

    DLinkedNode<T>* node = head;

    for (int i = 0; i<location; i++) {

     node = node->next;

    }

    return node->value;

}

template <typename T>
int DLL<T>::search(T value) {

for (int i = 0; i <size(); i++) {

 if (get(i)==value) return i;

}

  throw ("Not Found");

}

template <typename T>
void DLL<T>::clear() {

   DLinkedNode<T>* node = head;
    while (node != nullptr) {
        DLinkedNode<T>* next = node->next;
        delete node;
        node = next;
    }
    head = tail = nullptr;

}

template <typename T>
int DLL<T>::size() {
    if (head == nullptr) return 0; 
    
    DLinkedNode<T> * nodeCounter = head;
    int counter = 0;
    while (nodeCounter != nullptr) {
        counter++;
        nodeCounter = nodeCounter->next;
    }
    return counter;
}


template <typename T>
string DLL<T>::toString() {
    std::stringstream ss;

     ss << "[";

   DLinkedNode<T> * nodeCounter = head;

   while (nodeCounter!=nullptr) {

   ss << nodeCounter->value;

   if (nodeCounter!=tail) {
    ss<<",";
   }

   nodeCounter = nodeCounter->next;

   }

    ss << "]";

    return ss.str();

}

template <typename T>
DLL<T>::~DLL() {

 clear();

 head = tail = nullptr;

}