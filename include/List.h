#pragma once
#include <iostream>
#include <stdexcept>
#include "Node.h"
#include "Iterator.h"

template<class T>
class List{
    public:
        List();
        List(const List<T>& other);
        List& operator=(const List<T>& other);
        List(List<T>&& other) noexcept;
        List& operator=(List<T>&& other) noexcept;
        ~List();

        void clear();
        void push_back(const T& value);
        void push_front(const T& value);
        void pop_back() noexcept;
        void pop_front() noexcept;
        void insert(size_t index, const T& value);
        void erase(size_t index);
        
        size_t get_size() const;
        bool empty() const;
        
        T& front() noexcept;
        const T& front() const noexcept;
        T& back() noexcept;
        const T& back() const noexcept;
        T& at(size_t index);
        const T& at(size_t index) const;

        Iterator<T> begin();
        Iterator<T> end();

    private:
        void swap(List<T>& other) noexcept;
        Node<T>* m_head;
        Node<T>* m_tail;
        size_t m_size;
};

#include "../source/List.cpp"