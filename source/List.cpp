
#include "../include/List.h"

template<class T>
List<T>::List() : m_head(nullptr), m_tail(nullptr), m_size(0){
}

template <class T>
List<T>::List(const List<T>& other) : m_head(nullptr), m_tail(nullptr), m_size(0){
    Node<T>* temp = other.m_head;

    while (temp != nullptr){
        push_back(temp->data);
        temp = temp->next;
    }
}

template <class T>
List<T>& List<T>::operator=(const List<T>& other){
    List<T> newList(other);
    swap(newList);
    return *this;
}

template <class T>
List<T>::List(List<T>&& other) noexcept : m_head(other.m_head), m_tail(other.m_tail), m_size(other.m_size) {
    other.m_head = nullptr;
    other.m_tail = nullptr;
    other.m_size = 0;
}

template <class T>
List<T>& List<T>::operator=(List<T>&& other) noexcept {
    if(this == &other){
        return *this;
    }
    
    clear();

    m_head = other.m_head;
    m_tail = other.m_tail;
    m_size = other.m_size;

    other.m_head = nullptr;
    other.m_tail = nullptr;
    other.m_size = 0;

    return *this;
}

template <class T>
List<T>::~List(){
    clear();
}

template<class T>
void List<T>::clear(){
    Node<T>* current = m_head;
    while(current != nullptr){
        Node<T>* next = current->next;
        delete current;
        current = next;
    }
    m_size = 0;
    m_head = nullptr;
    m_tail = nullptr;
}

template <class T>
void List<T>::push_back(const T& value){
    Node<T>* newNode = new Node<T>{value, nullptr, nullptr};
    if(m_size == 0){
        m_head = newNode;
        m_tail = newNode;
    } else {
        m_tail->next = newNode;
        newNode->prev = m_tail;
        m_tail = newNode;
    }

    ++m_size;
}

template <class T>
void List<T>::push_front(const T& value){
    Node<T>* newNode = new Node<T>{value, m_head, nullptr};
    
    if(m_size != 0){
        m_head->prev = newNode;
    } else {
        m_tail = newNode;
    }
    m_head = newNode;
    
    ++m_size;
}

template <class T>
void List<T>::pop_back(){
    if(m_size == 0){
        return;
    }

    if(m_size == 1){
        delete m_tail;
        m_tail = nullptr;
        m_head = nullptr;
    } else {
        Node<T>* temp = m_tail;
        m_tail = temp->prev;
        m_tail->next = nullptr;
        delete temp;
    }

    --m_size;
}

template <class T>
void List<T>::pop_front(){
    if(m_size == 0){
        return;
    }

    if(m_size == 1){
        delete m_head;
        m_head = nullptr;
        m_tail = nullptr;
    } else {
        Node<T>* temp = m_head;
        m_head = temp->next;
        m_head->prev = nullptr;
        delete temp;
    }
    --m_size;
}

template <class T>
size_t List<T>::get_size() const {
    return m_size;
}

template <class T>
bool List<T>::empty() const {
    return (m_size == 0);
}

//List cannot be empty
template <class T>
T& List<T>::front() noexcept {
    return m_head->data;
}

//List cannot be empty
template <class T>
const T& List<T>::front() const noexcept {
    return m_head->data; 
}

//List cannot be empty
template <class T>
T& List<T>::back() noexcept{
    return m_tail->data;
}

//List cannot be empty
template <class T>
const T& List<T>::back() const noexcept{
    return m_tail->data;
}

template <class T>
T& List<T>::at(size_t index){
    if(index < 0 || index >= m_size){
        throw std::out_of_range("Index out of range");
    }
    
    Node<T>* temp = nullptr;
    if(index < (m_size / 2)){
        temp = m_head;
        for (size_t i = 0; i < index; ++i){
            temp = temp->next;
        }
    } else {
        temp = m_tail;
        size_t loopRange = m_size - index - 1;
        for (size_t i = 0; i < loopRange; ++i){
            temp = temp->prev;
        }
    }

    return temp->data;
}

template <class T>
const T& List<T>::at(size_t index) const{
    if(index < 0 || index >= m_size){
        throw std::out_of_range("Index out of range");
    }

    Node<T>* temp = nullptr;
    if(index < (m_size / 2)){
        temp = m_head;
        for(size_t i = 0; i < index; ++i){
            temp = temp->next;
        }
    } else {
        temp = m_tail;
        size_t loopRange = m_size - index - 1;
        for (size_t i = 0; i < loopRange; ++i){
            temp = temp->prev;
        }
    }

    return temp->data;
}

template <class T>
void List<T>::insert(size_t index, const T& value){
    if(index < 0 || index > m_size){
        throw std::out_of_range("Index out of range");
    }
    
    if(m_size == 0 || index == 0){
        push_front(value);
        return;
    }

    if(index == m_size){
        push_back(value);
        return;
    }

    Node<T>* temp = m_head;

    for(size_t i = 0; i < index - 1; ++i){
        temp = temp->next;
    }

    Node<T>* newNode = new Node<T>(value);
    newNode->next = temp->next;
    temp->next->prev = newNode;
    temp->next = newNode;
    newNode->prev = temp;

    ++m_size;
}

template <class T>
void List<T>::erase(size_t index){
    if(index < 0 || index >= m_size){
        throw std::out_of_range("Index out of range");
    }

    if(index == 0){
        pop_front();
        return;
    }

    if(index == m_size - 1){
        pop_back();
        return;
    }

    Node<T>* temp = m_head;

    for(size_t i = 0; i < index - 1; ++i){
        temp = temp->next;
    }

    Node<T>* toDelete = temp->next;
    temp->next = toDelete->next;
    toDelete->next->prev = temp;
    delete toDelete;

    --m_size;
}

template <class T>
void List<T>::swap(List<T>& other) noexcept {
    Node<T>* tempHead = other.m_head;
    other.m_head = m_head;
    m_head = tempHead; 
    
    Node<T>* tempTail = other.m_tail;
    other.m_tail = m_tail;
    m_tail = tempTail;
    
    size_t tempSize = other.m_size;
    other.m_size = m_size;
    m_size = tempSize;
}

template <class T>
Iterator<T> List<T>::begin(){
    return Iterator<T>(m_head, m_tail);
}

template <class T>
Iterator<T> List<T>::end(){
    return Iterator<T>(nullptr, m_tail);
}
