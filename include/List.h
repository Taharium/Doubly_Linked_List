#pragma once
#include <iostream>
#include <stdexcept>

template<class T>
class List{
    public:
        List();
        ~List();
        void clear();
        void push_back(const T& value);
        void push_front(const T& value);
        void pop_back();
        void pop_front();
        size_t get_size() const;
        bool empty() const;
        T& front() noexcept;
        const T& front() const noexcept;
        T& back() noexcept;
        const T& back() const noexcept;
        T& at(size_t index);
        const T& at(size_t index) const;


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