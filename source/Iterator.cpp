#include "../include/Iterator.h"

template<class T>
Iterator<T>::Iterator() : m_ptr(nullptr), m_tail(nullptr) {
}

template<class T>
Iterator<T>::Iterator(node_pointer ptr, node_pointer tail) : m_ptr(ptr), m_tail(tail) {
}

template<class T>
Iterator<T>::reference Iterator<T>::operator->() const {
    return &(m_ptr->data);
}

template<class T>
Iterator<T>::node_pointer Iterator<T>::operator*() const {
    return m_ptr->data;
}

template<class T>
Iterator<T> Iterator<T>::operator++(int) {
    Iterator<T> temp(m_ptr);
    ++(*this);
    return temp;
}

template<class T>
Iterator<T> Iterator<T>::operator--(int) {
    Iterator<T> temp(m_ptr);
    --(*this);
    return temp;
}

template<class T>
Iterator<T>& Iterator<T>::operator++() {
    m_ptr = m_ptr->next;
    return *this;
}

template<class T>
Iterator<T>& Iterator<T>::operator--() {
    if(m_ptr == nullptr){
        m_ptr = m_tail;
    } else{
        m_ptr = m_ptr->prev;
    }
    
    return *this;
}

template<class T>
bool Iterator<T>::operator==(const Iterator& other) const {
    return (m_ptr == other.m_ptr);
}

template<class T>
bool Iterator<T>::operator!=(const Iterator& other) const {
    return (m_ptr != other.m_ptr);
}
