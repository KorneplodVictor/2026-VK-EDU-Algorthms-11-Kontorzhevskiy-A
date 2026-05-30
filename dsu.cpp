#include "dsu.h"
#include <algorithm> 
#include <cassert>

Dsu::Dsu(int size) : size_(size) {
  assert(size_ > 0);
  parent_ = new int[size_];
  rank_ = new int[size_];
  for (int i = 0; i < size_; ++i) {
    parent_[i] = i;
    rank_[i] = 1;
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

int Dsu::Find(int u) {
  assert(u >= 0 && u < size_);
  int root = u;
  while (parent_[root] != root) {
    root = parent_[root];
  }
  
  int curr = u;
  while (curr != root) {
    int next_node = parent_[curr];
    parent_[curr] = root;
    curr = next_node;
  }
  return root;
}

void Dsu::Union(int u, int v) {
  u = Find(u);
  v = Find(v);
  if (u != v) {
    if (rank_[u] < rank_[v]) {
      std::swap(u, v);
    }
    parent_[v] = u;
    rank_[u] += rank_[v];
  }
}