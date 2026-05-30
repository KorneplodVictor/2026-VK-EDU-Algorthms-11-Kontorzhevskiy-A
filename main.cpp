/*
Условие задачи из контеста:
Найдите вес минимального остовного дерева во взвешенном неориентированном графе.
Для построения MST используйте алгоритм Крускала.

Входные данные:
В первой строке заданы два целых числа N (количество вершин) и M (количество ребер).
В последующих M строках заданы ребра в формате: u v w, 
где u и v — номера вершин (1-индексация), а w — целые веса ребер.

Выходные данные:
Выведите одно число — целое число, вес минимального остовного дерева.
*/

#include "edge.h"
#include "kruskal_solver.h"
#include <iostream>

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int num_vertices = 0;
  int num_edges = 0;
  
  if (!(std::cin >> num_vertices >> num_edges)) {
    return 0;
  }

  Edge* edges = new Edge[num_edges];

  for (int i = 0; i < num_edges; ++i) {
    int u = 0;
    int v = 0;
    long long w = 0;
    std::cin >> u >> v >> w;
    
    edges[i] = {u - 1, v - 1, w};
  }

  KruskalSolver solver(num_vertices, num_edges, edges);
  long long result = solver.Solve();

  std::cout << result << "\n";

  delete[] edges;

  return 0;
}