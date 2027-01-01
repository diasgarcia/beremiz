/*
Prática 03 — Agendador de Jobs por Prioridade com Desempate FIFO

Enunciado:
Um worker de processamento recebe um lote de jobs, cada um com identificador
textual id e nível inteiro prioridade (quanto maior o número, mais urgente).
Os jobs entram na fila na ordem em que aparecem no vetor recebido.
Implemente a função ordenar_execucao_jobs(jobs), que simula o consumo completo
da fila de prioridade e devolve um std::vector<std::string> com os ids na
ordem exata em que devem ser executados:
1. Jobs com maior prioridade executam primeiro.
2. Em caso de empate de prioridade, executa primeiro o job que chegou antes
   no vetor (desempate FIFO determinístico).
Se a lista de jobs estiver vazia, devolva um vetor vazio.

Exemplos:
    jobs = {{"email", 1}, {"pagamento", 5}, {"relatorio", 1}, {"alerta", 5}}
    ordenar_execucao_jobs(jobs) -> {"pagamento", "alerta", "email", "relatorio"}

Restrições:
    0 <= jobs.size() <= 100_000
    -1'000'000 <= prioridade <= 1'000'000
    Não modifique o vetor de entrada.
    Modo vida_real: use std::priority_queue com comparador customizado e
    índice de chegada para garantir desempate FIFO em O(n log n).

Complexidade esperada:
    Tempo: O(n log n), onde n = jobs.size().
    Espaço extra: O(n).
*/

#include <cstddef>
#include <queue>
#include <string>
#include <vector>

struct JobEntrada {
    std::string id;
    int prioridade;
};

namespace {

struct ItemFila {
    std::string id;
    int prioridade;
    std::size_t ordem_chegada;
};

struct ComparadorJob {
    bool operator()(const ItemFila& a, const ItemFila& b) const {
        if (a.prioridade != b.prioridade) {
            return a.prioridade < b.prioridade;
        }
        return a.ordem_chegada > b.ordem_chegada;
    }
};

}  // namespace

std::vector<std::string> ordenar_execucao_jobs(
    const std::vector<JobEntrada>& jobs) {
    std::priority_queue<ItemFila, std::vector<ItemFila>, ComparadorJob> fila;

    for (std::size_t i = 0; i < jobs.size(); ++i) {
        fila.push(ItemFila{jobs[i].id, jobs[i].prioridade, i});
    }

    std::vector<std::string> ordem_execucao;
    ordem_execucao.reserve(jobs.size());

    while (!fila.empty()) {
        ordem_execucao.push_back(fila.top().id);
        fila.pop();
    }

    return ordem_execucao;
}
