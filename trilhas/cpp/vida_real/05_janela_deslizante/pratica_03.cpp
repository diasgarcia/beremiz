/*
Prática 03 — Pico de Erros em Stream de Eventos com Timestamp

Enunciado:
Um serviço de observabilidade recebe um stream cronológico de eventos de log,
cada um contendo timestamp_ms e um indicador booleano eh_erro.
Implemente a função maior_pico_de_erros(eventos, janela_ms), que devolve a
maior quantidade de eventos com eh_erro == true ocorrida dentro de qualquer
janela temporal fechada [t - janela_ms, t] (isto é, com diferença <= janela_ms).
Se não houver eventos de erro ou janela_ms < 0, devolva 0.

Exemplos:
    eventos = {{100, true}, {200, false}, {250, true}, {300, true}, {900, true}}
    janela_ms = 200 -> 3  (erros em 100, 250 e 300)
    janela_ms = 0   -> 1  (cada instante tem no máximo 1 erro)

Restrições:
    0 <= eventos.size() <= 100_000
    Timestamps estão ordenados em ordem não decrescente.
    Não modifique o vetor de entrada.
    Modo vida_real: use std::deque<long long> para manter em streaming apenas
    os timestamps de erro ativos na janela.

Complexidade esperada:
    Tempo: O(n), onde n = eventos.size().
    Espaço extra: O(k), onde k é o pico máximo de erros simultâneos na janela.
*/

#include <algorithm>
#include <cstddef>
#include <deque>
#include <vector>

struct EventoLog {
    long long timestamp_ms;
    bool eh_erro;
};

int maior_pico_de_erros(const std::vector<EventoLog>& eventos,
                        long long janela_ms) {
    if (janela_ms < 0) {
        return 0;
    }

    std::deque<long long> janela_erros;
    std::size_t pico = 0;

    for (const auto& evento : eventos) {
        if (!evento.eh_erro) {
            continue;
        }
        janela_erros.push_back(evento.timestamp_ms);
        while (!janela_erros.empty() &&
               evento.timestamp_ms - janela_erros.front() > janela_ms) {
            janela_erros.pop_front();
        }
        pico = std::max(pico, janela_erros.size());
    }

    return static_cast<int>(pico);
}
