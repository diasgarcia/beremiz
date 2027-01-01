/*
Prática 01 — Resolvedor de Build System com Ordem Determinística

Enunciado:
Um sistema de build (como Bazel, Cargo ou CMake) recebe uma lista de alvos
nomeados e uma lista de pares {alvo, dependencia} indicando que alvo depende
de dependencia (logo dependencia precisa ser compilada antes de alvo).
Implemente a função ordenar_build(alvos, dependencias) que retorna uma ordem
de compilação determinística escolhendo sempre o alvo pronto de menor nome
alfabético (usando Kahn + min-heap). Se existir dependência circular, retorne
um vetor vazio.

Exemplos:
    alvos = {"app", "core", "net", "utils"}
    dependencias = {{"app", "net"}, {"app", "core"}, {"net", "utils"}, {"core", "utils"}}
    ordenar_build(alvos, dependencias) -> ["utils", "core", "net", "app"]

Restrições:
    Todos os nomes em dependencias pertencem a alvos; alvos contém nomes únicos.
    Se houver ciclo (inclusive auto-dependência), retorne vetor vazio.
    Modo vida_real: use std::unordered_map e std::priority_queue com
    std::greater<std::string>.

Complexidade esperada:
    Tempo: O((V + E) log V) devido à fila de prioridade determinística.
    Espaço extra: O(V + E) para lista de adjacência, graus e heap.
*/

#include <functional>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::vector<std::string> ordenar_build(
    const std::vector<std::string>& alvos,
    const std::vector<std::pair<std::string, std::string>>& dependencias) {
    std::unordered_map<std::string, std::vector<std::string>> adj;
    std::unordered_map<std::string, int> grau;

    for (const auto& alvo : alvos) {
        adj[alvo];
        grau[alvo] = 0;
    }

    for (const auto& [alvo, dep] : dependencias) {
        adj[dep].push_back(alvo);
        ++grau[alvo];
    }

    std::priority_queue<std::string, std::vector<std::string>, std::greater<std::string>>
        prontos;
    for (const auto& [nome, g] : grau) {
        if (g == 0) {
            prontos.push(nome);
        }
    }

    std::vector<std::string> ordem;
    ordem.reserve(alvos.size());
    while (!prontos.empty()) {
        std::string atual = prontos.top();
        prontos.pop();
        ordem.push_back(atual);
        for (const auto& dependente : adj[atual]) {
            if (--grau[dependente] == 0) {
                prontos.push(dependente);
            }
        }
    }

    return ordem.size() == alvos.size() ? ordem : std::vector<std::string>{};
}
