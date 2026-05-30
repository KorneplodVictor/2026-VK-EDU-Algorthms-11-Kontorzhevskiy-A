#ifndef ARC_GRAPH_H
#define ARC_GRAPH_H

#include "IGraph.h"
#include <utility>

class ArcGraph : public IGraph {
 public:
    explicit ArcGraph(int vertices_count);
    explicit ArcGraph(const IGraph& graph);
    ~ArcGraph() override;

    ArcGraph(const ArcGraph& other);
    ArcGraph& operator=(const ArcGraph& other);

    void AddEdge(int from, int to) override;
    int VerticesCount() const override;
    std::vector<int> GetNextVertices(int vertex) const override;
    std::vector<int> GetPrevVertices(int vertex) const override;

 private:
    struct Edge {
        int from;
        int to;
    };
    int vertices_count_;
    std::vector<Edge>* edges_;
};

#endif