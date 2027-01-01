/*
Exercício 09 — Verificação de Grafo Bipartido

Enunciado:
Dado um grafo não-direcionado com n vértices (0 a n - 1) e uma lista de arestas
{u, v}, implemente a função e_bipartido(n, arestas) que retorna true se for
possível colorir todos os vértices usando apenas duas cores (0 e 1) de forma
que nenhuma aresta conecte dois vértices da mesma cor. Um grafo é bipartido se,
e somente se, não contém ciclos de comprimento ímpar (inclusive auto-laços).

Exemplos:
    e_bipartido(4, {{0, 1}, {1, 2}, {2, 3}, {3, 0}}) -> true  (ciclo par)
    e_bipartido(3, {{0, 1}, {1, 2}, {2, 0}})         -> false (triângulo)
    e_bipartido(3, {})                               -> true

Restrições:
    0 <= n <= 100_000
    O grafo pode ser desconexo ou conter auto-laços.
    Modo fundamentos: use BFS de coloração em 2 cores percorrendo todos os
    componentes conexos; sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(V + E) — cada vértice e aresta é visitado uma vez.
    Espaço extra: O(V + E) para lista de adjacência, vetor de cores e fila.
*/

#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

bool colorir_componente(int inicio,
                        const std::vector<std::vector<int>>& adj,
                        std::vector<int>& cor) {
    std::queue<int> fila;
    cor[static_cast<std::size_t>(inicio)] = 0;
    fila.push(inicio);

    while (!fila.empty()) {
        const int u = fila.front();
        fila.pop();
        const int cor_vizinho = 1 - cor[static_cast<std::size_t>(u)];

        for (int v : adj[static_cast<std::size_t>(u)]) {
            const auto vu = static_cast<std::size_t>(v);
            if (cor[vu] == -1) {
                cor[vu] = cor_vizinho;
                fila.push(v);
            } else if (cor[vu] != cor_vizinho) {
                return false;
            }
        }
    }
    return true;
}

bool e_bipartido(int n, const std::vector<std::pair<int, int>>& arestas) {
    if (n <= 0) {
        return true;
    }

    const auto total = static_cast<std::size_t>(n);
    std::vector<std::vector<int>> adj(total);
    for (const auto& [u, v] : arestas) {
        adj[static_cast<std::size_t>(u)].push_back(v);
        adj[static_cast<std::size_t>(v)].push_back(u);
    }

    std::vector<int> cor(total, -1);
    for (int i = 0; i < n; ++i) {
        if (cor[static_cast<std::size_t>(i)] == -1 &&
            !colorir_componente(i, adj, cor)) {
            return false;
        }
    }
    return true;
}
