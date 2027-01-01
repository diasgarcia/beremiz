/*
Exercício 02 — Quadrados em Ordem Crescente

Enunciado:
Dado um vetor de inteiros nums já ordenado em ordem não decrescente (podendo
conter negativos, zeros e positivos), implemente a função
quadrados_ordenados(nums), que devolve um novo vetor contendo o quadrado de
cada elemento em ordem não decrescente (em long long). Resolva em tempo linear
O(n) usando dois ponteiros opostos nas extremidades e preenchendo o resultado
de trás para frente, sem ordenar o vetor resultante. Não modifique o vetor
recebido.

Exemplos:
    quadrados_ordenados({-4, -1, 0, 3, 10})    -> {0, 1, 9, 16, 100}
    quadrados_ordenados({-7, -3, 2, 3, 11})    -> {4, 9, 9, 49, 121}
    quadrados_ordenados({})                    -> {}
    quadrados_ordenados({-5})                  -> {25}
    quadrados_ordenados({-5, -3, -1})          -> {1, 9, 25}

Restrições:
    0 <= nums.size() <= 100_000
    -1'000'000 <= nums[i] <= 1'000'000
    Os quadrados podem exceder int de 32 bits se valores forem grandes; use
    long long para calcular e armazenar cada quadrado.
    Não modifique o vetor recebido.
    Não use std::sort nem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = nums.size().
    Espaço extra: O(n) apenas para o vetor de saída.
*/

#include <vector>

std::vector<long long> quadrados_ordenados(const std::vector<int>& nums) {
    const int n = static_cast<int>(nums.size());
    std::vector<long long> resultado(nums.size());

    int esq = 0;
    int dir = n - 1;
    int pos = n - 1;

    while (esq <= dir) {
        const long long val_esq = static_cast<long long>(nums[static_cast<std::size_t>(esq)]);
        const long long val_dir = static_cast<long long>(nums[static_cast<std::size_t>(dir)]);
        const long long quad_esq = val_esq * val_esq;
        const long long quad_dir = val_dir * val_dir;

        if (quad_esq >= quad_dir) {
            resultado[static_cast<std::size_t>(pos)] = quad_esq;
            ++esq;
        } else {
            resultado[static_cast<std::size_t>(pos)] = quad_dir;
            --dir;
        }
        --pos;
    }

    return resultado;
}
