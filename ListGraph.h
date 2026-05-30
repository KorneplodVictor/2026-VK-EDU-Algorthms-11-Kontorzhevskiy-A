#ifndef LIST_GRAPH_H
#define LIST_GRAPH_H

#include "IGraph.h"
#include <vector>

class ListGraph : public IGraph {
 public:
    explicit ListGraph(int vertices_count);
    explicit ListGraph(const IGraph& graph);

    ~ListGraph() override;

    ListGraph(const ListGraph& other);
    ListGraph& operator=(const ListGraph& other);

    void AddEdge(int from, int to) override;
    int VerticesCount() const override;
    std::vector<int> GetNextVertices(int vertex) const override;
    std::vector<int> GetPrevVertices(int vertex) const override;

 private:
    int count_;
    // Массивы списков для прямого и обратного обхода
    std::vector<int>* adjacency_lists_;
    std::vector<int>* prev_adjacency_lists_;
};

#endif