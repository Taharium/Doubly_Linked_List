#pragma once
#include <iterator>
#include <cstddef>
#include "Node.h"

template<class T>
class Iterator{
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using reference = T&;
        using pointer = T*;
        using node_pointer = Node<T>*;
        
        Iterator();
        Iterator(node_pointer ptr, node_pointer tail);
        
        pointer operator->() const;
        reference operator*() const;
        Iterator operator++(int);
        Iterator operator--(int);
        Iterator& operator++();
        Iterator& operator--();
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;
        
    private:
        node_pointer m_ptr;
        node_pointer m_tail;
};

#include "../source/Iterator.cpp"