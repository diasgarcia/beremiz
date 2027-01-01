/*
Prática 02 — Rate Limiter de Janela Deslizante por Usuário

Enunciado:
Um gateway de API aplica limite de requisições por usuário usando uma janela
deslizante de tempo. Cada requisição chega com o identificador do usuário e o
timestamp em milissegundos (em ordem cronológica não decrescente).
Uma nova requisição do usuário no instante t deve ser aceita se, e somente se,
o usuário tiver estritamente menos de limite requisições já aceitas no
intervalo fechado [t - janela_ms + 1, t] (isto é, com diferença estritamente
menor que janela_ms). Requisições rejeitadas não ocupam cota na janela.
Implemente a função filtrar_requisicoes_permitidas(requisicoes, janela_ms,
limite), que devolve um std::vector<bool> com o resultado (true = aceita,
false = bloqueada) de cada requisição na mesma ordem de chegada. Se limite == 0
ou janela_ms <= 0, todas as requisições são bloqueadas (ou se limite == 0,
nenhuma passa; para janela_ms <= 0 com limite > 0, nenhuma anterior permanece na
janela e todas passam).

Exemplos:
    requisicoes = {{"ana", 100}, {"ana", 200}, {"ana", 300}, {"ana", 1100}}
    janela_ms = 1000, limite = 2 -> {true, true, false, true}

Restrições:
    0 <= requisicoes.size() <= 100_000
    Timestamps chegam em ordem não decrescente (t[i] <= t[i + 1]).
    Não modifique o vetor de entrada.
    Modo vida_real: use std::unordered_map e std::deque para manter a janela
    deslizante por usuário em O(1) amortizado por requisição.

Complexidade esperada:
    Tempo: O(n) amortizado, onde n = requisicoes.size().
    Espaço extra: O(min(n, usuarios * limite)).
*/

#include <cstddef>
#include <deque>
#include <string>
#include <unordered_map>
#include <vector>

struct RequisicaoApi {
    std::string usuario;
    long long timestamp_ms;
};

std::vector<bool> filtrar_requisicoes_permitidas(
    const std::vector<RequisicaoApi>& requisicoes, long long janela_ms,
    std::size_t limite) {
    std::vector<bool> decisoes;
    decisoes.reserve(requisicoes.size());

    if (limite == 0) {
        decisoes.assign(requisicoes.size(), false);
        return decisoes;
    }

    std::unordered_map<std::string, std::deque<long long>> historico_por_usuario;

    for (const auto& req : requisicoes) {
        auto& fila = historico_por_usuario[req.usuario];
        while (!fila.empty() && req.timestamp_ms - fila.front() >= janela_ms) {
            fila.pop_front();
        }

        if (fila.size() < limite) {
            fila.push_back(req.timestamp_ms);
            decisoes.push_back(true);
        } else {
            decisoes.push_back(false);
        }
    }

    return decisoes;
}
