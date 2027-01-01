/*
Exercício 01 — Lista de Adjacência e Graus dos Vértices

Enunciado:
Dado o número de vértices n (numerados de 0 a n - 1) e uma lista de arestas
{u, v}, implemente duas funções:
- construir_lista_adjacencia(n, arestas, direcionado): retorna um
  std::vector<std::vector<int>> de tamanho n contendo os vizinhos de cada
  vértice. Se direcionado == true, adiciona apenas v em adj[u]; se
  direcionado == false, adiciona v em adj[u] e (quando u != v) u em adj[v].
- contar_graus(n, arestas): considerando o grafo não-direcionado, retorna um
  std::vector<int> de tamanho n com o grau de cada vértice (em um grafo
  não-direcionado, um auto-laço {u, u} contribui com +2 para o grau de u).

Exemplos:
    construir_lista_adjacencia(3, {{0, 1}, {1, 2}}, false) -> [[1], [0, 2], [1]]
    construir_lista_adjacencia(3, {{0, 1}, {1, 2}}, true)  -> [[1], [2], []]
    contar_graus(4, {{0, 1}, {1, 2}, {2, 2}})              -> [1, 2, 3, 0]

Restrições:
    0 <= n <= 100_000
    0 <= u, v < n para todas as arestas fornecidas.
    Se n <= 0, retorne vetor vazio.
    Modo fundamentos: sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(V + E) para ambas as funções.
    Espaço extra: O(V + E) para a lista de adjacência e O(V) para os graus.
*/

#include <cstddef>
#include <utility>
#include <vector>

std::vector<std::vector<int>> construir_lista_adjacencia(
    int n,
    const std::vector<std::pair<int, int>>& arestas,
    bool direcionado) {
    if (n <= 0) {
        return {};
    }
    std::vector<std::vector<int>> adj(static_cast<std::size_t>(n));
    for (const auto& [u, v] : arestas) {
        adj[static_cast<std::size_t>(u)].push_back(v);
        if (!direcionado && u != v) {
            adj[static_cast<std::size_t>(v)].push_back(u);
        }
    }
    return adj;
}

std::vector<int> contar_graus(int n, const std::vector<std::pair<int, int>>& arestas) {
    if (n <= 0) {
        return {};
    }
    std::vector<int> graus(static_cast<std::size_t>(n), 0);
    for (const auto& [u, v] : arestas) {
        ++graus[static_cast<std::size_t>(u)];
        ++graus[static_cast<std::size_t>(v)];
    }
    return graus;
}
