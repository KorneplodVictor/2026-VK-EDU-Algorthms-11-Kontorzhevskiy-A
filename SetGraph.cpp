#include "SetGraph.h"
#include <cassert>

SetGraph::SetGraph(int vertices_count) : count_(vertices_count) {
    assert(vertices_count > 0);
    sets_ = new std::unordered_set<int>[count_];
}

SetGraph::SetGraph(const IGraph& graph) : SetGraph(graph.VerticesCount()) {
    for (int i = 0; i < count_; ++i) {
        for (int next : graph.GetNextVertices(i)) {
            AddEdge(i, next);
        }
    }
}

SetGraph::~SetGraph() {
    delete[] sets_;
}

SetGraph::SetGraph(const SetGraph& other) : count_(other.count_) {
    sets_ = new std::unordered_set<int>[count_];
    for (int i = 0; i < count_; ++i) {
        sets_[i] = other.sets_[i];
    }
}

SetGraph& SetGraph::operator=(const SetGraph& other) {
    if (this == &other) return *this;
    delete[] sets_;
    count_ = other.count_;
    sets_ = new std::unordered_set<int>[count_];
    for (int i = 0; i < count_; ++i) {
        sets_[i] = other.sets_[i];
    }
    return *this;
}

void SetGraph::AddEdge(int from, int to) {
    assert(from >= 0 && from < count_);
    assert(to >= 0 && to < count_);
    sets_[from].insert(to);
}

int SetGraph::VerticesCount() const {
    return count_;
}

std::vector<int> SetGraph::GetNextVertices(int vertex) const {
    assert(vertex >= 0 && vertex < count_);
    return std::vector<int>(sets_[vertex].begin(), sets_[vertex].end());
}

std::vector<int> SetGraph::GetPrevVertices(int vertex) const {
    assert(vertex >= 0 && vertex < count_);
    std::vector<int> result;
    for (int i = 0; i < count_; ++i) {
        if (sets_[i].count(vertex)) {
            result.push_back(i);
        }
    }
    return result;
}