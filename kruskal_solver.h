#ifndef KRUSKAL_SOLVER_H_
#define KRUSKAL_SOLVER_H_

#include "edge.h"

// Класс для нахождения минимального остовного дерева алгоритмом Крускала
class KruskalSolver {
 public:
  KruskalSolver(int num_vertices, int num_edges, Edge* edges);
  ~KruskalSolver() = default;

  KruskalSolver(const KruskalSolver&) = delete;
  KruskalSolver& operator=(const KruskalSolver&) = delete;

  long long Solve();

 private:
  int num_vertices_;
  int num_edges_;
  Edge* edges_;
};

#endif  