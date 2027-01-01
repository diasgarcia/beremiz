/*
Exercício 04 — Menor Caminho em Grafo Não-Ponderado

Enunciado:
Dado um grafo não-direcionado com n vértices (0 a n - 1), uma lista de arestas
{u, v}, um vértice origem e um vértice destino, implemente a função
menor_distancia_bfs(n, arestas, origem, destino) que retorna o menor número de
arestas entre origem e destino usando BFS. Se origem == destino (e dentro dos
limites), retorne 0. Se destino for inalcançável ou os índices forem inválidos,
retorne -1.

Exemplos:
    menor_distancia_bfs(4, {{0, 1}, {1, 2}, {2, 3}, {0, 3}}, 0, 3) -> 1
    menor_distancia_bfs(4, {{0, 1}, {1, 2}}, 0, 3)                 -> -1
    menor_distancia_bfs(3, {}, 1, 1)                               -> 0

Restrições:
    0 <= n <= 100_000
    O grafo pode ter ciclos, auto-laços e componentes desconexos.
    Modo fundamentos: use BFS com vetor de distâncias; sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(V + E) — cada vértice e aresta é explorado no máximo uma vez.
    Espaço extra: O(V + E) para lista de adjacência, distâncias e fila.
*/

#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

std::vector<std::vector<int>> construir_grafo_nao_direcionado(
    int n, const std::vector<std::pair<int, int>>& arestas) {
    std::vector<std::vector<int>> adj(static_cast<std::size_t>(n));
    for (const auto& [u, v] : arestas) {
        adj[static_cast<std::size_t>(u)].push_back(v);
        adj[static_cast<std::size_t>(v)].push_back(u);
    }
    return adj;
}

int menor_distancia_bfs(int n,
                        const std::vector<std::pair<int, int>>& arestas,
                        int origem,
                        int destino) {
    if (origem < 0 || origem >= n || destino < 0 || destino >= n) {
        return -1;
    }
    if (origem == destino) {
        return 0;
    }

    const auto adj = construir_grafo_nao_direcionado(n, arestas);
    std::vector<int> dist(static_cast<std::size_t>(n), -1);
    std::queue<int> fila;
    dist[static_cast<std::size_t>(origem)] = 0;
    fila.push(origem);

    while (!fila.empty()) {
        const int u = fila.front();
        fila.pop();
        for (int v : adj[static_cast<std::size_t>(u)]) {
            if (dist[static_cast<std::size_t>(v)] == -1) {
                dist[static_cast<std::size_t>(v)] = dist[static_cast<std::size_t>(u)] + 1;
                if (v == destino) {
                    return dist[static_cast<std::size_t>(v)];
                }
                fila.push(v);
            }
        }
    }
    return -1;
}
