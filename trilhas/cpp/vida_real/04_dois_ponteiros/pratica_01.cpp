/*
Prática 01 — Fusão Estável de Logs Ordenados por Timestamp (Vida Real)

Enunciado:
Um agregador de observabilidade recebe dois feeds de eventos de log (feed_a e
feed_b), ambos já ordenados em ordem não decrescente de timestamp_ms.
Implemente a função mesclar_logs_ordenados(feed_a, feed_b), que combina os dois
fluxos em um único vetor ordenado por timestamp_ms mantendo estabilidade: em
caso de empate de timestamp_ms, os eventos de feed_a devem aparecer antes dos
eventos de feed_b, preservando a ordem relativa interna de cada feed. Receba as
entradas via std::span<const EventoLog> (C++20) para evitar cópias.

Exemplos:
    feed_a = {{100, "api", "req"}, {200, "api", "resp"}}
    feed_b = {{100, "db", "query"}, {150, "db", "commit"}}
    Resultado:
      {100, "api", "req"}, {100, "db", "query"},
      {150, "db", "commit"}, {200, "api", "resp"}

Restrições:
    0 <= feed_a.size(), feed_b.size() <= 100_000
    Ambos os feeds já estão ordenados por timestamp_ms.
    Modo vida_real: use std::span e std::merge da STL C++20.

Complexidade esperada:
    Tempo: O(n + m), onde n = feed_a.size() e m = feed_b.size().
    Espaço extra: O(n + m) apenas para o vetor de saída.
*/

#include <algorithm>
#include <iterator>
#include <span>
#include <string>
#include <vector>

struct EventoLog {
    long long timestamp_ms;
    std::string origem;
    std::string mensagem;

    bool operator==(const EventoLog&) const = default;
};

std::vector<EventoLog> mesclar_logs_ordenados(std::span<const EventoLog> feed_a,
                                              std::span<const EventoLog> feed_b) {
    std::vector<EventoLog> combinado;
    combinado.reserve(feed_a.size() + feed_b.size());

    std::merge(feed_a.begin(), feed_a.end(),
               feed_b.begin(), feed_b.end(),
               std::back_inserter(combinado),
               [](const EventoLog& x, const EventoLog& y) {
                   return x.timestamp_ms < y.timestamp_ms;
               });

    return combinado;
}
