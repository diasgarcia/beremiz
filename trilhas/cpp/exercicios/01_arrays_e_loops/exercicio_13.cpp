/*
Exercício 13 — Richest Customer Wealth (LeetCode 1672)

Enunciado:
Você recebe uma matriz accounts onde accounts[i][j] representa o saldo que o
i-ésimo cliente possui na j-ésima conta bancária. A riqueza de um cliente é a
soma dos saldos de todas as suas contas. Implemente a função
maximum_wealth(accounts), que devolve a maior riqueza entre todos os clientes.
Se não houver clientes (matriz vazia), devolva 0. Suporte também saldos
negativos ou nulos (não presuma que a maior riqueza é sempre não negativa).
Trate a matriz recebida como somente leitura (não modifique a entrada).

Exemplos:
    maximum_wealth({})                                       -> 0
    maximum_wealth({{1, 2, 3}, {3, 2, 1}})                   -> 6
    maximum_wealth({{1, 5}, {7, 3}, {3, 5}})                 -> 10
    maximum_wealth({{2, 8, 7}, {7, 1, 3}, {1, 9, 5}})        -> 17
    maximum_wealth({{-5, -2}, {-1, -3}, {-10, -1}})          -> -4

Restrições:
    0 <= accounts.size() <= 1_000
    0 <= accounts[i].size() <= 1_000
    -1'000'000'000 <= accounts[i][j] <= 1'000'000'000
    A riqueza total de um cliente cabe em long long.
    Não modifique a matriz recebida.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(L * C) — soma cada linha da matriz de L clientes e C contas.
    Espaço extra: O(1) — apenas acumuladores de linha e máximo.
*/

#include <limits>
#include <vector>

long long maximum_wealth(const std::vector<std::vector<long long>>& accounts) {
    if (accounts.empty()) {
        return 0;
    }

    long long maior_riqueza = std::numeric_limits<long long>::lowest();
    for (const std::vector<long long>& cliente : accounts) {
        long long soma_cliente = 0;
        for (long long saldo : cliente) {
            soma_cliente += saldo;
        }
        if (soma_cliente > maior_riqueza) {
            maior_riqueza = soma_cliente;
        }
    }

    return maior_riqueza;
}
