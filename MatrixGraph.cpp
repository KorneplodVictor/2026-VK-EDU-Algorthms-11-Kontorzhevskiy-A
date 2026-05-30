#include "MatrixGraph.h"
#include <cassert>

MatrixGraph::MatrixGraph(int vertices_count) : count_(vertices_count) {
    assert(vertices_count > 0);
    matrix_ = new bool*[count_];
    for (int i = 0; i < count_; ++i) {
        matrix_[i] = new bool[count_](); 
    }
}

MatrixGraph::MatrixGraph(const IGraph& graph) : MatrixGraph(graph.VerticesCount()) {
    for (int i = 0; i < count_; ++i) {
        for (int next : graph.GetNextVertices(i)) {
            AddEdge(i, next);
        }
    }
}

MatrixGraph::~MatrixGraph() {
    for (int i = 0; i < count_; ++i) {
        delete[] matrix_[i];
    }
    delete[] matrix_;
}

MatrixGraph::MatrixGraph(const MatrixGraph& other) : count_(other.count_) {
    matrix_ = new bool*[count_];
    for (int i = 0; i < count_; ++i) {
        matrix_[i] = new bool[count_];
        for (int j = 0; j < count_; ++j) {
            matrix_[i][j] = other.matrix_[i][j];
        }
    }
}

MatrixGraph& MatrixGraph::operator=(const MatrixGraph& other) {
    if (this == &other) return *this;
    for (int i = 0; i < count_; ++i) delete[] matrix_[i];
    delete[] matrix_;

    count_ = other.count_;
    matrix_ = new bool*[count_];
    for (int i = 0; i < count_; ++i) {
        matrix_[i] = new bool[count_];
        for (int j = 0; j < count_; ++j) {
            matrix_[i][j] = other.matrix_[i][j];
        }
    }
    return *this;
}

void MatrixGraph::AddEdge(int from, int to) {
    assert(from >= 0 && from < count_);
    assert(to >= 0 && to < count_);
    matrix_[from][to] = true;
}

int MatrixGraph::VerticesCount() const {
    return count_;
}

std::vector<int> MatrixGraph::GetNextVertices(int vertex) const {
    assert(vertex >= 0 && vertex < count_);
    std::vector<int> result;
    for (int i = 0; i < count_; ++i) {
        if (matrix_[vertex][i]) result.push_back(i);
    }
    return result;
}

std::vector<int> MatrixGraph::GetPrevVertices(int vertex) const {
    assert(vertex >= 0 && vertex < count_);
    std::vector<int> result;
    for (int i = 0; i < count_; ++i) {
        if (matrix_[i][vertex]) result.push_back(i);
    }
    return result;
}