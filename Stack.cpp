#pragma once
#include <iostream>
using namespace std;
template<class T>
struct Node{
    T data;
    Node<T>*next;
    Node(T value){
    data=value;
    next =NULL;
    }
};
template < class T>
class Stack{
private:
    Node<T>* top;
public:
    Stack(){
    top=NULL;
    }
    bool isempty(){
    return top==NULL;
    }
    void push(T value ){
    Node<T>*newnode= new Node<T>(value);
    newnode->next =top;
    top=newnode;

    }
    void pop(){
    if(isempty())
        return;
        Node<T>*temp =top;
        top=top -> next;
        delete temp;


    }
    T peek(){
    if(isempty()){
        cout<<"stack is empty"<<endl;
return T();
    }
    return top->data;
    }
    void display(){
    Node<T>*temp= top;
    while(temp != NULL){
        cout<<temp->data<<endl;
        temp=temp->next;
    }

    }
    ~Stack(){
    while(!isempty())
        pop();
    }


};


