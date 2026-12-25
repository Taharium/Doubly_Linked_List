#pragma once
#include <iostream>

template<class T>
class List{
    public:
        List();
        ~List();
        void clear();


    private:
        struct Node{
            T data;
            Node* next;
            Node* prev;
        };
        
        Node* m_head;
        Node* m_tail;
        size_t m_size;
};

#include "../source/List.cpp"