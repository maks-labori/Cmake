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
