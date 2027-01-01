/*
Prática 02 — Roteador de Menor Latência entre Microserviços (Dijkstra)

Enunciado:
Em uma malha de microserviços, cada rota direcionada conecta um serviço origem
a um destino com uma latência não negativa em milissegundos. Implemente a
função menor_latencia(rotas, origem, destino) usando o algoritmo de Dijkstra
com min-heap (std::priority_queue) para retornar a menor latência acumulada em
ms de origem até destino. Se origem == destino, retorne 0. Se não houver
caminho até destino, retorne -1.

Exemplos:
    rotas = {
        {"gw", "auth", 5}, {"auth", "db", 20},
        {"gw", "cache", 2}, {"cache", "db", 4}
    }
    menor_latencia(rotas, "gw", "db")   -> 6  (gw -> cache -> db)
    menor_latencia(rotas, "db", "gw")   -> -1 (rotas direcionadas)

Restrições:
    Latências são inteiros >= 0; use long long para acumular distâncias.
    Modo vida_real: use std::unordered_map e std::priority_queue (min-heap com
    std::greater) aplicando descarte preguiçoso de entradas obsoletas.

Complexidade esperada:
    Tempo: O((V + E) log V) usando min-heap binário.
    Espaço extra: O(V + E) para o grafo, mapa de distâncias e fila de
    prioridade.
*/

#include <functional>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct RotaServico {
    std::string origem;
    std::string destino;
    long long latencia_ms;
};

long long menor_latencia(const std::vector<RotaServico>& rotas,
                         const std::string& origem,
                         const std::string& destino) {
    if (origem == destino) {
        return 0;
    }

    std::unordered_map<std::string, std::vector<std::pair<std::string, long long>>> adj;
    for (const auto& r : rotas) {
        adj[r.origem].emplace_back(r.destino, r.latencia_ms);
    }

    using Estado = std::pair<long long, std::string>;
    std::priority_queue<Estado, std::vector<Estado>, std::greater<Estado>> fila;
    std::unordered_map<std::string, long long> dist;

    dist[origem] = 0;
    fila.emplace(0, origem);

    while (!fila.empty()) {
        const auto [custo, atual] = fila.top();
        fila.pop();
        if (custo > dist[atual]) {
            continue;
        }
        if (atual == destino) {
            return custo;
        }
        const auto it = adj.find(atual);
        if (it == adj.end()) {
            continue;
        }
        for (const auto& [prox, peso] : it->second) {
            const long long novo_custo = custo + peso;
            const auto d_it = dist.find(prox);
            if (d_it == dist.end() || novo_custo < d_it->second) {
                dist[prox] = novo_custo;
                fila.emplace(novo_custo, prox);
            }
        }
    }

    return -1;
}
