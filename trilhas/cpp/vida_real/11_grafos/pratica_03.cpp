/*
Prática 03 — Análise de Raio de Impacto em Cascata

Enunciado:
Em uma arquitetura de microserviços, temos uma lista de dependências no formato
{servico, depende_de}, indicando que servico falha se depende_de ficar fora do
ar. Dado um conjunto de serviços que caíram simultaneamente (falhas), implemente
a função servicos_impactados(dependencias, falhas) que retorna um
std::map<std::string, int> mapeando cada serviço afetado (ordenado por nome) à
sua distância mínima em saltos até uma falha inicial (0 para os próprios
serviços em falhas, 1 para dependentes diretos, 2 para indiretos, etc.).

Exemplos:
    dependencias = {
        {"api", "auth"}, {"checkout", "api"}, {"web", "checkout"}, {"docs", "cdn"}
    }
    falhas = {"auth"}
    servicos_impactados(dependencias, falhas) ->
        {"api": 1, "auth": 0, "checkout": 2, "web": 3}

Restrições:
    Pode haver ciclos de dependência e múltiplas falhas iniciais simultâneas.
    Entradas duplicadas em falhas devem ser tratadas com segurança.
    Modo vida_real: construa o grafo reverso em std::unordered_map, execute BFS
    multi-origem com std::queue e devolva std::map ordenado.

Complexidade esperada:
    Tempo: O((V + E) + K log K), onde K é a quantidade de serviços impactados.
    Espaço extra: O(V + E) para o grafo reverso, fila e mapa de resultado.
*/

#include <map>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::map<std::string, int> servicos_impactados(
    const std::vector<std::pair<std::string, std::string>>& dependencias,
    const std::vector<std::string>& falhas) {
    std::unordered_map<std::string, std::vector<std::string>> reverso;
    for (const auto& [servico, depende_de] : dependencias) {
        reverso[depende_de].push_back(servico);
    }

    std::map<std::string, int> impacto;
    std::queue<std::string> fila;

    for (const auto& f : falhas) {
        if (impacto.find(f) == impacto.end()) {
            impacto[f] = 0;
            fila.push(f);
        }
    }

    while (!fila.empty()) {
        const std::string atual = fila.front();
        fila.pop();
        const int dist_atual = impacto[atual];

        const auto it = reverso.find(atual);
        if (it == reverso.end()) {
            continue;
        }
        for (const auto& dependente : it->second) {
            if (impacto.find(dependente) == impacto.end()) {
                impacto[dependente] = dist_atual + 1;
                fila.push(dependente);
            }
        }
    }

    return impacto;
}
