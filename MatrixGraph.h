#ifndef MATRIX_GRAPH_H
#define MATRIX_GRAPH_H

#include "IGraph.h"

class MatrixGraph : public IGraph {
 public:
    explicit MatrixGraph(int vertices_count);
    explicit MatrixGraph(const IGraph& graph);
    ~MatrixGraph() override;

    MatrixGraph(const MatrixGraph& other);
    MatrixGraph& operator=(const MatrixGraph& other);

    void AddEdge(int from, int to) override;
    int VerticesCount() const override;
    std::vector<int> GetNextVertices(int vertex) const override;
    std::vector<int> GetPrevVertices(int vertex) const override;

 private:
    int count_;
    bool** matrix_;
};

#endif