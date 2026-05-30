#include "kruskal_solver.h"
#include "dsu.h"
#include <algorithm>
#include <cassert>

KruskalSolver::KruskalSolver(int num_vertices, int num_edges, Edge* edges)
    : num_vertices_(num_vertices), num_edges_(num_edges), edges_(edges) {
  assert(num_vertices_ > 0);
  assert(num_edges_ >= 0);
  assert(edges_ != nullptr || num_edges_ == 0); 
}

long long KruskalSolver::Solve() {
  std::sort(edges_, edges_ + num_edges_);

  Dsu dsu(num_vertices_);
  long long mst_weight = 0;
  int edges_count = 0;

  for (int i = 0; i < num_edges_; ++i) {
    int u = edges_[i].u;
    int v = edges_[i].v;

    if (dsu.Find(u) != dsu.Find(v)) {
      dsu.Union(u, v);
      mst_weight += edges_[i].weight;
      edges_count++;
      
      if (edges_count == num_vertices_ - 1) {
        break;
      }
    }
  }

  return mst_weight;
}