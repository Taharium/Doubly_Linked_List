
#include "../include/List.h"

template<class T>
List<T>::List() : m_head(nullptr), m_size(0), m_tail(nullptr){
    for(size_t i = 0; i < 3; ++i){
        Node* newNode = new Node{};
        newNode->data = "TEST";
        newNode->next = nullptr;
        newNode->prev = m_tail;
        
        if(m_tail){
            m_tail->next = newNode;
        } else {
            m_head = newNode;
        }
        
        m_tail = newNode;

        ++m_size;
    }
}

template <class T>
List<T>::~List(){
    clear();
}

template<class T>
void List<T>::clear(){
    Node* current = m_head;
    while(current != nullptr){
        Node* next = current->next;
        delete current;
        current = next;
    }
    m_size = 0;
    m_head = nullptr;
    m_tail = nullptr;
}