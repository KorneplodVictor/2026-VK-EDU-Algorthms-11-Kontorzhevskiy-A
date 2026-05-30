#include "tsp_solver.h"
#include "dsu.h"
#include <algorithm>
#include <cassert>

TspSolver::TspSolver(const Point* points, int num_points)
    : points_(points), num_points_(num_points) {
  assert(num_points_ >= 2);

  distance_matrix_ = new double*[num_points_];
  for (int i = 0; i < num_points_; ++i) {
    distance_matrix_[i] = new double[num_points_];
    for (int j = 0; j < num_points_; ++j) {
      if (i == j) {
        distance_matrix_[i][j] = 0.0;
      } else {
        distance_matrix_[i][j] = GetDistance(points_[i], points_[j]);
      }
    }
  }
}

TspSolver::~TspSolver() {
  for (int i = 0; i < num_points_; ++i) {
    delete[] distance_matrix_[i];
  }
  delete[] distance_matrix_;
}

double TspSolver::SolveExact() {
  int* path = new int[num_points_];
  for (int i = 0; i < num_points_; ++i) {
    path[i] = i;
  }

  double min_cost = -1.0;

  do {
    double current_cost = 0.0;
    for (int i = 0; i < num_points_ - 1; ++i) {
      current_cost += distance_matrix_[path[i]][path[i + 1]];
    }
    current_cost += distance_matrix_[path[num_points_ - 1]][path[0]];

    if (min_cost < 0.0 || current_cost < min_cost) {
      min_cost = current_cost;
    }
  } while (std::next_permutation(path + 1, path + num_points_));

  delete[] path;
  return min_cost;
}

void TspSolver::DfsPreOrder(int current, int parent, int** mst_adj,
                            int* mst_deg, int* path, int& path_idx) {
  path[path_idx++] = current;
  for (int i = 0; i < mst_deg[current]; ++i) {
    int neighbor = mst_adj[current][i];
    if (neighbor != parent) {
      DfsPreOrder(neighbor, current, mst_adj, mst_deg, path, path_idx);
    }
  }
}

double TspSolver::SolveApproximateKruskal() {
  int num_edges = (num_points_ * (num_points_ - 1)) / 2;
  Edge* edges = new Edge[num_edges];
  
  int edge_idx = 0;
  for (int i = 0; i < num_points_; ++i) {
    for (int j = i + 1; j < num_points_; ++j) {
      edges[edge_idx++] = {i, j, distance_matrix_[i][j]};
    }
  }

  std::sort(edges, edges + num_edges);

  Dsu dsu(num_points_);
  
  int** mst_adj = new int*[num_points_];
  int* mst_deg = new int[num_points_];
  for (int i = 0; i < num_points_; ++i) {
    mst_adj[i] = new int[num_points_]; 
    mst_deg[i] = 0;
  }

  // Алгоритм Крускала
  for (int i = 0; i < num_edges; ++i) {
    int u = edges[i].u;
    int v = edges[i].v;
    if (dsu.Find(u) != dsu.Find(v)) {
      dsu.Union(u, v);
      mst_adj[u][mst_deg[u]++] = v;
      mst_adj[v][mst_deg[v]++] = u;
    }
  }

  int* tsp_path = new int[num_points_];
  int path_idx = 0;
  DfsPreOrder(0, -1, mst_adj, mst_deg, tsp_path, path_idx);

  assert(path_idx == num_points_);

  double approx_cost = 0.0;
  for (int i = 0; i < num_points_ - 1; ++i) {
    approx_cost += distance_matrix_[tsp_path[i]][tsp_path[i + 1]];
  }
  approx_cost += distance_matrix_[tsp_path[num_points_ - 1]][tsp_path[0]];

  // Очистка памяти
  delete[] edges;
  delete[] tsp_path;
  for (int i = 0; i < num_points_; ++i) {
    delete[] mst_adj[i];
  }
  delete[] mst_adj;
  delete[] mst_deg;

  return approx_cost;
}