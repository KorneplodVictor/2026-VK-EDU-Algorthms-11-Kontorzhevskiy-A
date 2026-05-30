#include "ListGraph.h"
#include <cassert>
#include <algorithm>

ListGraph::ListGraph(int vertices_count) : count_(vertices_count) {
    assert(vertices_count > 0);
    adjacency_lists_ = new std::vector<int>[count_];
    prev_adjacency_lists_ = new std::vector<int>[count_];
}

ListGraph::ListGraph(const IGraph& graph) : count_(graph.VerticesCount()) {
    adjacency_lists_ = new std::vector<int>[count_];
    prev_adjacency_lists_ = new std::vector<int>[count_];
    for (int i = 0; i < count_; ++i) {
        for (int next : graph.GetNextVertices(i)) {
            AddEdge(i, next);
        }
    }
}

ListGraph::~ListGraph() {
    delete[] adjacency_lists_;
    delete[] prev_adjacency_lists_;
}

ListGraph::ListGraph(const ListGraph& other) : count_(other.count_) {
    adjacency_lists_ = new std::vector<int>[count_];
    prev_adjacency_lists_ = new std::vector<int>[count_];
    for (int i = 0; i < count_; ++i) {
        adjacency_lists_[i] = other.adjacency_lists_[i];
        prev_adjacency_lists_[i] = other.prev_adjacency_lists_[i];
    }
}

ListGraph& ListGraph::operator=(const ListGraph& other) {
    if (this == &other) return *this;
    delete[] adjacency_lists_;
    delete[] prev_adjacency_lists_;
    count_ = other.count_;
    adjacency_lists_ = new std::vector<int>[count_];
    prev_adjacency_lists_ = new std::vector<int>[count_];
    for (int i = 0; i < count_; ++i) {
        adjacency_lists_[i] = other.adjacency_lists_[i];
        prev_adjacency_lists_[i] = other.prev_adjacency_lists_[i];
    }
    return *this;
}

void ListGraph::AddEdge(int from, int to) {
    assert(from >= 0 && from < count_);
    assert(to >= 0 && to < count_);
    adjacency_lists_[from].push_back(to);
    prev_adjacency_lists_[to].push_back(from);
}

int ListGraph::VerticesCount() const {
    return count_;
}

std::vector<int> ListGraph::GetNextVertices(int vertex) const {
    assert(vertex >= 0 && vertex < count_);
    return adjacency_lists_[vertex];
}

std::vector<int> ListGraph::GetPrevVertices(int vertex) const {
    assert(vertex >= 0 && vertex < count_);
    return prev_adjacency_lists_[vertex];
}