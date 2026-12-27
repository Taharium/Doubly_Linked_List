#pragma once
#include <iostream>
#include <stdexcept>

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
        void pop_back();
        void pop_front();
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


    private:
        void swap(List<T>& other) noexcept;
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