/*
Условие задачи:
Дан базовый интерфейс для представления ориентированного графа IGraph.
Необходимо написать несколько реализаций интерфейса:
ListGraph (списки смежности), MatrixGraph (матрица смежности), 
SetGraph (массив хэш-таблиц), ArcGraph (массив ребер).
Также необходимо реализовать конструктор, принимающий const IGraph&, который
копирует граф.
*/

#include <iostream>
#include <vector>
#include <queue>
#include <functional>
#include <cassert>
#include "ListGraph.h"
#include "MatrixGraph.h"
#include "SetGraph.h"
#include "ArcGraph.h"

// Функция для обхода графа в ширину (BFS)
std::vector<int> GetBFS(const IGraph& graph) {
    std::vector<int> result;
    int v_count = graph.VerticesCount();
    std::vector<bool> visited(v_count, false);

    for (int i = 0; i < v_count; ++i) {
        if (!visited[i]) {
            std::queue<int> q;
            q.push(i);
            visited[i] = true;

            while (!q.empty()) {
                int v = q.front();
                q.pop();
                result.push_back(v);

                for (int next : graph.GetNextVertices(v)) {
                    if (!visited[next]) {
                        visited[next] = true;
                        q.push(next);
                    }
                }
            }
        }
    }
    return result;
}

int main() {
    int vertices_count = 0;
    int edges_count = 0;

    if (!(std::cin >> vertices_count >> edges_count)) {
        return 0;
    }

    assert(vertices_count > 0);

    ListGraph list_graph(vertices_count);
    for (int i = 0; i < edges_count; ++i) {
        int from = 0, to = 0;
        std::cin >> from >> to;
        list_graph.AddEdge(from, to);
    }


    MatrixGraph matrix_graph(list_graph);
    SetGraph set_graph(matrix_graph);
    ArcGraph arc_graph(set_graph);

    auto print_bfs = [](const std::string& name, const std::vector<int>& nodes) {
        std::cout << name << " BFS: ";
        for (int v : nodes) {
            std::cout << v << " ";
        }
        std::cout << std::endl;
    };

    print_bfs("ListGraph  ", GetBFS(list_graph));
    print_bfs("MatrixGraph", GetBFS(matrix_graph));
    print_bfs("SetGraph   ", GetBFS(set_graph));
    print_bfs("ArcGraph   ", GetBFS(arc_graph));

    return 0;
}