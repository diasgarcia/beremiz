/*
Prática 03 — Janela de Eventos em Log Ordenado por Timestamp

Enunciado:
Um sistema de observabilidade grava eventos em memória como pares
{timestamp_ms, codigo_evento}, sempre ordenados de forma não decrescente por
timestamp_ms (múltiplos eventos podem ter o mesmo timestamp). Implemente
filtrar_eventos_por_janela(logs, inicio, fim) para retornar, na ordem original,
todos os códigos de eventos cujo timestamp pertença ao intervalo fechado
[inicio, fim]. Se inicio > fim ou nenhum evento estiver na janela, retorne um
vetor vazio.

Exemplos:
    filtrar_eventos_por_janela({{100, 1}, {200, 2}, {200, 3}, {500, 4}}, 200, 400) -> {2, 3}
    filtrar_eventos_por_janela({{100, 1}, {200, 2}}, 300, 400)                     -> {}
    filtrar_eventos_por_janela({{100, 1}, {200, 2}}, 200, 100)                     -> {}

Restrições:
    0 <= logs.size() <= 300_000
    0 <= timestamp_ms, inicio, fim <= 10^15
    O vetor logs está ordenado em ordem não decrescente por timestamp_ms.
    Não modifique o vetor recebido.
    Modo vida_real: use std::ranges::lower_bound e std::ranges::upper_bound
    com projeção para delimitar a janela em O(log n).

Complexidade esperada:
    Tempo: O(log n + k), onde k é a quantidade de eventos retornados.
    Espaço extra: O(k) para o vetor de saída.
*/

#include <algorithm>
#include <iterator>
#include <utility>
#include <vector>

std::vector<int> filtrar_eventos_por_janela(
    const std::vector<std::pair<long long, int>>& logs,
    long long inicio,
    long long fim
) {
    if (logs.empty() || inicio > fim) {
        return {};
    }

    auto it_ini = std::ranges::lower_bound(
        logs,
        inicio,
        {},
        &std::pair<long long, int>::first
    );
    auto it_fim = std::ranges::upper_bound(
        logs,
        fim,
        {},
        &std::pair<long long, int>::first
    );

    std::vector<int> codigos;
    codigos.reserve(static_cast<std::size_t>(std::distance(it_ini, it_fim)));
    for (auto it = it_ini; it != it_fim; ++it) {
        codigos.push_back(it->second);
    }

    return codigos;
}
