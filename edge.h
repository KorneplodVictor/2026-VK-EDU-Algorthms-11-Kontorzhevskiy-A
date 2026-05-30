#ifndef EDGE_H_
#define EDGE_H_

// Структура для представления ребра графа
struct Edge {
  int u;
  int v;
  long long weight;

  bool operator<(const Edge& other) const {
    return weight < other.weight;
  }
};

#endif  