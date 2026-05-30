#ifndef SET_GRAPH_H
#define SET_GRAPH_H

#include "IGraph.h"
#include <unordered_set>

class SetGraph : public IGraph {
 public:
    explicit SetGraph(int vertices_count);
    explicit SetGraph(const IGraph& graph);
    ~SetGraph() override;

    SetGraph(const SetGraph& other);
    SetGraph& operator=(const SetGraph& other);

    void AddEdge(int from, int to) override;
    int VerticesCount() const override;
    std::vector<int> GetNextVertices(int vertex) const override;
    std::vector<int> GetPrevVertices(int vertex) const override;

 private:
    int count_;
    std::unordered_set<int>* sets_;
};

#endif