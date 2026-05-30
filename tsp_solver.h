#ifndef TSP_SOLVER_H_
#define TSP_SOLVER_H_

#include "point.h"

// Класс для решения задачи коммивояжера
class TspSolver {
 public:
  TspSolver(const Point* points, int num_points);
  ~TspSolver();

  TspSolver(const TspSolver&) = delete;
  TspSolver& operator=(const TspSolver&) = delete;

  double SolveExact();

  // Приближенное решение через алгоритм Крускала и обход MST
  double SolveApproximateKruskal();

 private:
  struct Edge {
    int u;
    int v;
    double weight;
    
    bool operator<(const Edge& other) const {
      return weight < other.weight;
    }
  };

  const Point* points_;
  int num_points_;
  double** distance_matrix_;

  // Рекурсивный обход дерева в глубину
  void DfsPreOrder(int current, int parent, int** mst_adj, int* mst_deg,
                   int* path, int& path_idx);
};

#endif  