#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include "LinkedNode.h"

using namespace std;

template <typename T>

class NodeQueueList {

private:
 LinkedNode<T>* head;
 LinkedNode<T>* tail;

public:
 NodeQueueList();
 void enqueue(T value);
 T dequeue();
 T getFirst();
 bool isEmpty();
 void clear();
 void print();
 ~NodeQueueList();

};


template <typename T>

NodeQueueList<T>::NodeQueueList() {

    head = tail = 0;

}



template <typename T>

bool NodeQueueList<T>::isEmpty() {

return head == 0;

}

template <typename T>

void NodeQueueList<T>::enqueue(T value) {

 LinkedNode<T>* newNode = new LinkedNode<T>(value);

if (isEmpty()) {
    head = tail = newNode;
} else {

    tail->next = newNode;
    tail = newNode;

}

}

template <typename T>

T NodeQueueList<T>::dequeue() {

if (isEmpty()) throw runtime_error("Queue is empty");

if (head==tail) {
    T value = head->value;
    delete head;
    head = tail = 0;
    return value;
}

T value = head->value;
LinkedNode<T>* temp = head;
head = head->next;
delete temp;

return value;

}


template <typename T>

T NodeQueueList<T>::getFirst() {

if (isEmpty()) throw runtime_error("Queue is empty");

return head->value;

}


template <typename T>

void NodeQueueList<T>::clear() {

if (isEmpty()) return;

    LinkedNode<T>* temp = head;
    while (head!=0) {
    head=head->next;
    delete temp;
    temp = head;
    }
    tail = 0;

}


template <typename T>

void NodeQueueList<T>::print() {

 if (isEmpty()) {
    cout<<"[]"<<endl;
    return;
 }

     LinkedNode<T>* temp = head;
     cout<<"[ ";
     while(temp!=tail->next) {

     cout<<temp->value;
     if (temp!=tail) cout<<", ";

     temp = temp->next;

     }

     cout<<" ]";
     cout<<endl;

}


template <typename T>

NodeQueueList<T>::~NodeQueueList() {

  clear();

  head = tail = 0;

}