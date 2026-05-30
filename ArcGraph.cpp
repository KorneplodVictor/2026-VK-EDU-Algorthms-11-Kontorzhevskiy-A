#include "ArcGraph.h"
#include <cassert>

ArcGraph::ArcGraph(int vertices_count) : vertices_count_(vertices_count) {
    assert(vertices_count > 0);
    edges_ = new std::vector<Edge>();
}

ArcGraph::ArcGraph(const IGraph& graph) : ArcGraph(graph.VerticesCount()) {
    for (int i = 0; i < vertices_count_; ++i) {
        for (int next : graph.GetNextVertices(i)) {
            AddEdge(i, next);
        }
    }
}

ArcGraph::~ArcGraph() {
    delete edges_;
}

ArcGraph::ArcGraph(const ArcGraph& other) 
    : vertices_count_(other.vertices_count_) {
    edges_ = new std::vector<Edge>(*other.edges_);
}

ArcGraph& ArcGraph::operator=(const ArcGraph& other) {
    if (this == &other) return *this;
    delete edges_;
    vertices_count_ = other.vertices_count_;
    edges_ = new std::vector<Edge>(*other.edges_);
    return *this;
}

void ArcGraph::AddEdge(int from, int to) {
    assert(from >= 0 && from < vertices_count_);
    assert(to >= 0 && to < vertices_count_);
    edges_->push_back({from, to});
}

int ArcGraph::VerticesCount() const {
    return vertices_count_;
}

std::vector<int> ArcGraph::GetNextVertices(int vertex) const {
    assert(vertex >= 0 && vertex < vertices_count_);
    std::vector<int> result;
    for (const auto& edge : *edges_) {
        if (edge.from == vertex) {
            result.push_back(edge.to);
        }
    }
    return result;
}

std::vector<int> ArcGraph::GetPrevVertices(int vertex) const {
    assert(vertex >= 0 && vertex < vertices_count_);
    std::vector<int> result;
    for (const auto& edge : *edges_) {
        if (edge.to == vertex) {
            result.push_back(edge.from);
        }
    }
    return result;
}