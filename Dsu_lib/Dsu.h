// Copyright 2026 Maksim

#pragma once

#include <iostream>
class DSU {
    size_t* parent_;
    size_t size_;
    size_t* rank_;
    size_t find_recursive(size_t index) noexcept {
        size_t index_parent = parent_[index];
        if (index_parent == index) {
            return index;
        }
        size_t res = find_recursive(index_parent);
        parent_[index] = res;
        return res;
    }

 public:
    explicit DSU(size_t size);
    ~DSU();
    void join(size_t set1, size_t set2);
    size_t find(size_t elem);
    inline size_t size() { return size_; }
};

DSU::DSU(size_t size) {
    parent_ = new size_t[size];
    rank_ = new size_t[size];
    for (int i = 0; i < size; ++i) {
        parent_[i] = i;
        rank_[i] = 0;
    }
    size_ = size;
}

DSU::~DSU() {
    delete[] parent_;
    delete[] rank_;
    size_ = 0;
}
void DSU::join(size_t elem1, size_t elem2) {
    size_t left_parent = find(elem1) - 1;
    size_t right_parent = find(elem2) - 1;
    if (rank_[right_parent] > rank_[left_parent]) {
        parent_[left_parent] = right_parent;
        rank_[right_parent]++;
    } else {
        parent_[right_parent] = left_parent;
        rank_[left_parent]++;

    }
}
size_t DSU::find(size_t elem) {
    if (elem > size_ || elem == 0) {
        throw std::logic_error("uncorrect elem");
    }
    return find_recursive(elem - 1) + 1;
}
