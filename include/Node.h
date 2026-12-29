#pragma once

template<class T>
struct Node{
    T data;
    Node* next;
    Node* prev;

    Node(const T& value, Node<T>* nextNode = nullptr, Node<T>* prevNode = nullptr) : 
        data(value), next(nextNode), prev(prevNode){
    }
};