/*
Exercício 02 — Existência de Caminho e Componentes Conexos

Enunciado:
Dado um grafo não-direcionado com n vértices (0 a n - 1) e uma lista de arestas
{u, v}, implemente duas funções usando BFS com controle de visitados:
- existe_caminho(n, arestas, origem, destino): retorna true se existe algum
  caminho entre origem e destino (ou se origem == destino sendo válido), e
  false caso contrário.
- contar_componentes(n, arestas): retorna a quantidade de componentes conexos
  do grafo (vértices isolados contam como componentes individuais; para n <= 0,
  retorne 0).

Exemplos:
    existe_caminho(3, {{0, 1}, {1, 2}}, 0, 2)        -> true
    existe_caminho(4, {{0, 1}, {2, 3}}, 0, 3)        -> false
    contar_componentes(5, {{0, 1}, {1, 2}, {3, 4}})  -> 2
    contar_componentes(4, {})                        -> 4

Restrições:
    0 <= n <= 100_000
    O grafo pode conter ciclos, auto-laços e componentes desconexos.
    Modo fundamentos: sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(V + E) para ambas as funções.
    Espaço extra: O(V + E) para lista de adjacência, vetor visitado e fila.
*/

#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

std::vector<std::vector<int>> montar_adjacencia(
    int n, const std::vector<std::pair<int, int>>& arestas) {
    std::vector<std::vector<int>> adj(static_cast<std::size_t>(n));
    for (const auto& [u, v] : arestas) {
        adj[static_cast<std::size_t>(u)].push_back(v);
        adj[static_cast<std::size_t>(v)].push_back(u);
    }
    return adj;
}

void marcar_componente(int inicio,
                       const std::vector<std::vector<int>>& adj,
                       std::vector<bool>& visitado) {
    std::queue<int> fila;
    visitado[static_cast<std::size_t>(inicio)] = true;
    fila.push(inicio);

    while (!fila.empty()) {
        const int u = fila.front();
        fila.pop();
        for (int v : adj[static_cast<std::size_t>(u)]) {
            if (!visitado[static_cast<std::size_t>(v)]) {
                visitado[static_cast<std::size_t>(v)] = true;
                fila.push(v);
            }
        }
    }
}

bool existe_caminho(int n,
                    const std::vector<std::pair<int, int>>& arestas,
                    int origem,
                    int destino) {
    if (origem < 0 || origem >= n || destino < 0 || destino >= n) {
        return false;
    }
    if (origem == destino) {
        return true;
    }
    const auto adj = montar_adjacencia(n, arestas);
    std::vector<bool> visitado(static_cast<std::size_t>(n), false);
    marcar_componente(origem, adj, visitado);
    return visitado[static_cast<std::size_t>(destino)];
}

int contar_componentes(int n, const std::vector<std::pair<int, int>>& arestas) {
    if (n <= 0) {
        return 0;
    }
    const auto adj = montar_adjacencia(n, arestas);
    std::vector<bool> visitado(static_cast<std::size_t>(n), false);
    int total = 0;

    for (int i = 0; i < n; ++i) {
        if (!visitado[static_cast<std::size_t>(i)]) {
            marcar_componente(i, adj, visitado);
            ++total;
        }
    }
    return total;
}
