/*
Exercício 07 — Ordenação Topológica de Tarefas (Algoritmo de Kahn)

Enunciado:
Dado um grafo direcionado com n tarefas (numeradas de 0 a n - 1) e uma lista de
dependências {a, b} indicando que a tarefa a deve ser executada antes da tarefa
b (aresta a -> b), implemente a função ordenacao_topologica(n, dependencias)
usando o algoritmo de Kahn (grau de entrada + fila). Retorne um
std::vector<int> contendo uma ordenação topológica válida com todos os n
vértices, ou um vetor vazio caso o grafo possua algum ciclo (ou n <= 0).

Exemplos:
    ordenacao_topologica(4, {{0, 1}, {0, 2}, {1, 3}, {2, 3}}) -> [0, 1, 2, 3]
    ordenacao_topologica(2, {{0, 1}, {1, 0}})                 -> [] (ciclo)
    ordenacao_topologica(3, {})                               -> [0, 1, 2]

Restrições:
    0 <= n <= 100_000
    0 <= a, b < n
    Se houver ciclo (inclusive auto-laço {a, a}), retorne vetor vazio.
    Modo fundamentos: use lista de adjacência, vetor de grau de entrada e
    std::queue; sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(V + E) — cada vértice e aresta é processado uma vez.
    Espaço extra: O(V + E) para lista de adjacência, grau de entrada e fila.
*/

#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

std::vector<int> ordenacao_topologica(
    int n, const std::vector<std::pair<int, int>>& dependencias) {
    if (n <= 0) {
        return {};
    }

    const auto total = static_cast<std::size_t>(n);
    std::vector<std::vector<int>> adj(total);
    std::vector<int> grau_entrada(total, 0);

    for (const auto& [antes, depois] : dependencias) {
        adj[static_cast<std::size_t>(antes)].push_back(depois);
        ++grau_entrada[static_cast<std::size_t>(depois)];
    }

    std::queue<int> fila;
    for (int i = 0; i < n; ++i) {
        if (grau_entrada[static_cast<std::size_t>(i)] == 0) {
            fila.push(i);
        }
    }

    std::vector<int> ordem;
    ordem.reserve(total);
    while (!fila.empty()) {
        const int u = fila.front();
        fila.pop();
        ordem.push_back(u);
        for (int v : adj[static_cast<std::size_t>(u)]) {
            if (--grau_entrada[static_cast<std::size_t>(v)] == 0) {
                fila.push(v);
            }
        }
    }

    return ordem.size() == total ? ordem : std::vector<int>{};
}
