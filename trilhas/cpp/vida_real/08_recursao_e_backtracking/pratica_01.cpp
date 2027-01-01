/*
Prática 01 — Roteamento de Entregas com std::next_permutation

Enunciado:
Uma central de logística precisa encontrar a menor rota fechada saindo do
depósito (índice 0), visitando exatamente uma vez todos os pontos de entrega
(índices 1 até n - 1) e retornando ao depósito 0. A matriz distancias[i][j]
informa o custo de deslocamento do ponto i até o ponto j. Implemente
calcular_custo_rota(distancias, paradas) e menor_rota_entregas(distancias)
usando std::next_permutation para testar todas as ordens possíveis de parada.
Se houver 0 ou 1 ponto no total, retorne 0.

Exemplos:
    distancias = {{0, 10, 15}, {10, 0, 20}, {15, 20, 0}}
    menor_rota_entregas(distancias) -> 45

Restrições:
    0 <= n <= 9 (matriz quadrada n x n)
    0 <= distancias[i][j] <= 100_000
    Não modifique a matriz recebida.
    Modo vida_real: use std::next_permutation e utilitários da <algorithm> /
    <numeric> da biblioteca padrão C++20.

Complexidade esperada:
    Tempo: O(n * (n - 1)!) — enumeração exata com std::next_permutation.
    Espaço extra: O(n) — vetor de paradas permutado in-place.
*/

#include <algorithm>
#include <cstddef>
#include <limits>
#include <numeric>
#include <vector>

int calcular_custo_rota(const std::vector<std::vector<int>>& distancias,
                        const std::vector<int>& paradas) {
    int custo = 0;
    int atual = 0;
    for (int proxima : paradas) {
        custo += distancias[static_cast<std::size_t>(atual)]
                           [static_cast<std::size_t>(proxima)];
        atual = proxima;
    }
    custo += distancias[static_cast<std::size_t>(atual)][0];
    return custo;
}

int menor_rota_entregas(const std::vector<std::vector<int>>& distancias) {
    if (distancias.size() <= 1) {
        return 0;
    }

    std::vector<int> paradas(distancias.size() - 1);
    std::iota(paradas.begin(), paradas.end(), 1);

    int melhor = std::numeric_limits<int>::max();
    do {
        const int custo = calcular_custo_rota(distancias, paradas);
        if (custo < melhor) {
            melhor = custo;
        }
    } while (std::next_permutation(paradas.begin(), paradas.end()));

    return melhor;
}
