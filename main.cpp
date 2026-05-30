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
#include "ListGraph.h"
#include "MatrixGraph.h"
#include "SetGraph.h"
#include "ArcGraph.h"

// Функция для обхода графа в ширину 
void BFS(const IGraph& graph, int start_vertex, std::function<void(int)> callback) {
    std::vector<bool> visited(graph.VerticesCount(), false);
    std::queue<int> q;

    q.push(start_vertex);
    visited[start_vertex] = true;

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        callback(v);

        for (int next : graph.GetNextVertices(v)) {
            if (!visited[next]) {
                visited[next] = true;
                q.push(next);
            }
        }
    }
}

void TestGraph(const IGraph& graph, const std::string& name) {
    std::cout << "Testing " << name << ": ";
    BFS(graph, 0, [](int v) {
        std::cout << v << " ";
    });
    std::cout << std::endl;
}

int main() {
    int v_count = 4;
    ListGraph list_g(v_count);
    list_g.AddEdge(0, 1);
    list_g.AddEdge(0, 2);
    list_g.AddEdge(1, 3);
    list_g.AddEdge(2, 3);
    list_g.AddEdge(3, 0);

    // Копирование через конструкторы IGraph&
    MatrixGraph matrix_g(list_g);
    SetGraph set_g(matrix_g);
    ArcGraph arc_g(set_g);

    TestGraph(list_g, "ListGraph");
    TestGraph(matrix_g, "MatrixGraph");
    TestGraph(set_g, "SetGraph");
    TestGraph(arc_g, "ArcGraph");

    return 0;
}
