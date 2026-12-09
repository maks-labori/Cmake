// Copyright 2026 Maksim
#pragma once

#include <iostream>
#include <utility>
template <typename T>
struct Node {
  T data_;
  Node<T>* next_;
  explicit Node(Node<T>* next = nullptr, const T& val = T())
      : data_(val), next_(next) {}
  Node(const Node<T>& other) = default;
  Node(Node<T>&& other) = default;
  T get_data() const noexcept { return data_; }
  Node<T>* get_next() const noexcept { return next_; }
};

template <typename T>
class ListNode {
 private:
  Node<T>* head_;
  Node<T>* tail_;
  size_t size_;

 public:
  ListNode() : head_(nullptr), tail_(nullptr), size_(0) {}
  ListNode(const ListNode<T>& other);
  ListNode(ListNode<T>&& other);
  ListNode<T> operator=(const ListNode<T>& other);
  ListNode<T>& operator=(ListNode<T>& other);

  template <typename type>
  friend void swap(ListNode<type>& first, ListNode<type>& second);

  ~ListNode() {
    Node<T>* tmp = head_;
    while (head_) {
      tmp = head_->next_;
      delete head_;
      head_ = tmp;
    }
  }
  inline size_t size() const noexcept { return size_; }
  Node<T>* get_head() const noexcept { return head_; }
  Node<T>* get_tail() const noexcept { return tail_; }
  void push_front(const T& value) noexcept;
  void push_back(const T& value) noexcept;
  Node<T>* insert_ind(const T& value, size_t index);
  Node<T>* insert(Node<T>* elem, const T& value);
  T pop_front();
  T pop_back();
  T erase(size_t index);
  Node<T>* find(const T& elem) const noexcept;
  inline bool isEmpty() const noexcept { return size_ == 0; }

  template <typename Type, typename NodeType>
  class Iterator {
   private:
    NodeType* current_;

   public:
    explicit Iterator(NodeType* current = nullptr) : current_(current) {}
    Iterator(const Iterator& other) : current_(other.current_) {}
    Iterator<Type, NodeType>& operator++() {
      current_ = current_->next_;
      return (*this);
    }
    Iterator<Type, NodeType> operator++(int) {
      Iterator<Type, NodeType> tmp = (*this);
      ++(*this);
      return tmp;
    }
    Type& operator*() { return (current_->data_); }
    NodeType* operator->() { return current_; }
    Iterator<Type, NodeType>& operator=(const Iterator<Type, NodeType>& it) {
      current_ = it.current_;
      return (*this);
    }
    Iterator<Type, NodeType>& operator+=(size_t offset) {
      for (size_t i = 0; i < offset; ++i) {
        current_ = current_->next_;
      }
      return (*this);
    }

    Iterator<Type, NodeType> operator+(size_t offset) {
      Iterator<Type, NodeType> tmp(current_);
      tmp += offset;
      return tmp;
    }

    bool operator==(const Iterator<Type, NodeType>& it) const noexcept {
      return (current_ == it.current_);
    }
    bool operator!=(const Iterator<Type, NodeType>& it) const noexcept {
      return !((*this) == it);
    }
  };

  typedef Iterator<T, Node<T>> iterator;
  typedef Iterator<const T, const Node<T>> const_iterator;

  const_iterator cbegin() const noexcept { return const_iterator(head_); }
  const_iterator cend() const noexcept { return const_iterator(tail_->next_); }
  iterator begin() noexcept { return iterator(head_); }
  iterator end() noexcept { return iterator(tail_->next_); }
  const_iterator begin()const noexcept { return const_iterator(head_); }
  const_iterator end()const noexcept { return const_iterator(tail_->next_); }
};

template <typename T>
ListNode<T>::ListNode(const ListNode<T>& other):size_(other.size_),head_(nullptr),tail_(nullptr) {
    size_ = other.size_;
    if (!other.head_) { return; }
    tail_= new Node<T>(nullptr,other.head_->data_);
    head_ = tail_;
    Node<T>* tmp = other.head_->next_;
    while (tmp) {
        tail_->next_ = new Node<T>(nullptr, tmp->data_);
        tail_ = tail_->next_;
        tmp = tmp->next_;
    }
}


template <typename T>
void ListNode<T>::push_front(const T& value) noexcept {
  Node<T>* tmp = new Node<T>(head_, value);
  head_ = tmp;
  if (isEmpty()) {
    tail_ = tmp;
  }
  size_++;
}

template <typename T>
void ListNode<T>::push_back(const T& value) noexcept {
  Node<T>* tmp = new Node<T>(nullptr, value);
  if (isEmpty()) {
    head_ = tmp;
  } else {
    tail_->next_ = tmp;
  }
  tail_ = tmp;
  size_++;
}

template <typename T>
Node<T>* ListNode<T>::insert_ind(const T& value, size_t index) {
  if (index > size_) {
    throw std::out_of_range("out of range");
  } else if (index == 0) {
    push_front(value);
    return head_;
  } else if (index == size_) {
    push_back(value);
    return tail_;
  } else {
    Node<T>* current = head_;
    for (size_t i = 0; i < index - 1; ++i) {
      current = current->next_;
    }
    Node<T>* tmp = new Node<T>(current->next_, value);
    current->next_ = tmp;
    size_++;
    return tmp;
  }
}

template <typename T>
Node<T>* ListNode<T>::insert(Node<T>* elem, const T& value) {
  if (!elem) { throw std::logic_error("elem nullptr"); }
  Node<T>* tmp = new Node<T>(elem->next_, value);
  if (!elem->next_) {
    tail_ = tmp;
  }
  elem->next_ = tmp;
  size_++;
  return tmp;
}

template <typename T>
T ListNode<T>::pop_front() {
  if (isEmpty()) {
    throw std::logic_error("empty");
  }
  Node<T>* tmp = head_->next_;
  if (tmp == nullptr) {
    tail_ = nullptr;
  }
  T res = head_->data_;
  delete head_;
  head_ = tmp;
  size_--;
  return res;
}

template <typename T>
T ListNode<T>::pop_back() {
  if (isEmpty()) {
    throw std::logic_error("empty");
  }
  if (size_ == 1) {
    return pop_front();
  }
  Node<T>* current = head_;
  for (size_t i = 0; i < size_ - 2; ++i) {
    current = current->next_;
  }
  current->next_ = nullptr;
  T res = tail_->data_;
  delete tail_;
  tail_ = current;
  size_--;
  return res;
}

template <typename T>
T ListNode<T>::erase(size_t index) {
  if (isEmpty()) {
    throw std::logic_error("empty");
  }
  if (index > size_ - 1) {
    throw std::out_of_range("out of range");
  }
  if (index == 0) {
    return (pop_front());
  }
  if (index == size_ - 1) {
    return (pop_back());
  }
  Node<T>* current = head_;
  for (size_t i = 0; i < index - 1; ++i) {
    current = current->next_;
  }
  Node<T>* tmp = current->next_;
  T res = tmp->data_;
  current->next_ = tmp->next_;
  delete tmp;
  size_--;
  return res;
}

template <typename T>
Node<T>* ListNode<T>::find(const T& elem) const noexcept {
  if (isEmpty()) {
    return nullptr;
  }
  Node<T>* current = head_;
  while (current->next_) {
    if (elem == current->data_) {
      return current;
    }
    current = current->next_;
  }
  return (elem == current->data_) ? current : nullptr;
}

template <typename T>
ListNode<T>::ListNode(ListNode<T>&& other):head_(nullptr),tail_(nullptr) {
    swap((*this), other);
}

template <typename type>
void swap(ListNode<type>& first, ListNode<type>& second) {
    std::swap(first.size_, second.size_);
    std::swap(first.head_, second.head_);
    std::swap(first.tail_, second.tail_);
}

template <typename T>
ListNode<T> ListNode<T>::operator=(const ListNode<T>& other) {
    if (this != &other) {
        ListNode<T> tmp(other);
        swap((*this), tmp);
    }
    return *this;
}

template <typename T>
ListNode<T>& ListNode<T>::operator=(ListNode<T>& other) {
    if (this != &other) {
        ListNode tmp(std::move(other));
        swap((*this), tmp);
    }
    return *this;
}