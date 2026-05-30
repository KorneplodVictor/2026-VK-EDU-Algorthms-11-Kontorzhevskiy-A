#include "dsu.h"
#include <cassert>

Dsu::Dsu(int size) : size_(size) {
  assert(size_ > 0);
  parent_ = new int[size_];
  rank_ = new int[size_];
  for (int i = 0; i < size_; ++i) {
    parent_[i] = i;
    rank_[i] = 0;
  }
}

Dsu::~Dsu() {
  delete[] parent_;
  delete[] rank_;
}

Dsu::Dsu(const Dsu& other) : size_(other.size_) {
  parent_ = new int[size_];
  rank_ = new int[size_];
  for (int i = 0; i < size_; ++i) {
    parent_[i] = other.parent_[i];
    rank_[i] = other.rank_[i];
  }
}

Dsu& Dsu::operator=(const Dsu& other) {
  if (this == &other) {
    return *this;
  }
  delete[] parent_;
  delete[] rank_;

  size_ = other.size_;
  parent_ = new int[size_];
  rank_ = new int[size_];
  for (int i = 0; i < size_; ++i) {
    parent_[i] = other.parent_[i];
    rank_[i] = other.rank_[i];
  }
  return *this;
}

int Dsu::Find(int i) {
  assert(i >= 0 && i < size_);
  if (parent_[i] == i) {
    return i;
  }
  return parent_[i] = Find(parent_[i]);
}

void Dsu::Union(int i, int j) {
  int root_i = Find(i);
  int root_j = Find(j);
  if (root_i != root_j) {
    if (rank_[root_i] < rank_[root_j]) {
      parent_[root_i] = root_j;
    } else if (rank_[root_i] > rank_[root_j]) {
      parent_[root_j] = root_i;
    } else {
      parent_[root_j] = root_i;
      rank_[root_i]++;
    }
  }
}