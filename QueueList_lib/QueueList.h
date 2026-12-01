// Copyright 2026 Maksim

#pragma once
#include <iostream>
#include <utility>

#include "../ListNode_lib/ListNode.h"
template <typename T>
class Queue {
 private:
    ListNode<T> data_;
    size_t size_;

 public:
    explicit Queue(size_t size = 0);
    Queue(const Queue<T>& other);
    Queue(Queue<T>&& other) noexcept;
    ~Queue();

    inline size_t size() const noexcept { return size_; }
    inline const T& front() const {
        if (isEmpty()) {
            throw std::logic_error("empty queue");
        }
        return data_.get_tail()->get_data();
    }
    inline size_t count()const noexcept {
        return data_.size();
    }
    inline const T& back() const {
        if (isEmpty()) {
            throw std::logic_error("empty queue");
        }
        return data_.get_head()->get_data();
    }

    inline bool isFull() const noexcept { return (size_ == data_.size()); }
    inline bool isEmpty() const noexcept { return (data_.isEmpty()); }

    void push(const T& elem);
    T pop();
    Queue<T>& operator=(const Queue<T>& other) noexcept;
    Queue<T>& operator=(Queue<T>&& other) noexcept;

    template <typename type>
    friend void swap(Queue<type>& this_q, Queue<type>& other_q);
};

template <typename type>
void swap(Queue<type>& this_q, Queue<type>& other_q) {
    using std::swap;
    swap(this_q.size_, other_q.size_);
    swap(this_q.data_, other_q.data_);
}

template <typename T>
Queue<T>::Queue(size_t size) : size_(size) {}

template <typename T>
Queue<T>::Queue(const Queue<T>& other)
    : size_(other.size_) {
    Node<T>* tmp = other.data_.get_head();
    while (tmp != nullptr) {
        data_.push_front(tmp->get_data());
        tmp = tmp->next_;
    }
}

template <class T>
Queue<T>::Queue(Queue<T>&& other) noexcept {
    swap((*this), other);
}

template <typename T>
Queue<T>::~Queue() {
    size_ = 0;
    data_.~ListNode();
}

template <typename T>
Queue<T>& Queue<T>::operator=(const Queue<T>& other) noexcept {
    Queue tmp(other);
    swap((*this), tmp);
    return (*this);
}

template <typename T>
Queue<T>& Queue<T>::operator=(Queue<T>&& other) noexcept {
    swap(*this, other);
    return (*this);
}

template <typename T>
void Queue<T>::push(const T& elem) {
    if (isFull()) {
        throw std::logic_error("queue full");
    }
    data_.push_back(elem);
}

template <typename T>
T Queue<T>::pop() {
    if (isEmpty()) {
        throw std::logic_error("queue empty");
    }
    T res = data_.get_head()->get_data();
    data_.pop_front();
    return res;
}
