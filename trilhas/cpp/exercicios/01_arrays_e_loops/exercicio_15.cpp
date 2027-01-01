/*
Exercício 15 — Find Pivot Index (LeetCode 724)

Enunciado:
Dado um vetor de inteiros nums, calcule o índice pivô desse vetor. O índice
pivô é o índice i onde a soma de todos os números estritamente à esquerda de
i é igual à soma de todos os números estritamente à direita de i. Se o índice
estiver na borda esquerda (i == 0), a soma à esquerda é 0; o mesmo vale para
a borda direita (i == nums.size() - 1). Implemente a função pivot_index(nums),
que devolve o menor índice pivô existente, ou -1 caso nenhum índice atenda à
condição. Se o vetor estiver vazio, devolva -1. Trate o vetor recebido como
somente leitura (não modifique a entrada).

Exemplos:
    pivot_index({})                    -> -1
    pivot_index({7})                   -> 0
    pivot_index({1, 7, 3, 6, 5, 6})    -> 3
    pivot_index({1, 2, 3})             -> -1
    pivot_index({2, 1, -1})            -> 0
    pivot_index({-1, -1, 0, 1, 1, 0})  -> 5

Restrições:
    0 <= nums.size() <= 100_000
    -1'000'000'000 <= nums[i] <= 1'000'000'000
    Acumule as somas em long long para evitar estouro de int de 32 bits.
    Se houver mais de um índice pivô válido, devolva o menor (mais à esquerda).
    Não modifique o vetor recebido.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::partial_sum, std::accumulate, std::transform, std::copy_if,
    std::count_if, std::max_element, std::min_element, std::sort,
    std::stable_sort, std::unordered_map, std::unordered_set, std::map,
    std::set, <regex>, std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma passada para a soma total e outra para encontrar o pivô.
    Espaço extra: O(1) — apenas acumuladores long long.
*/

#include <cstddef>
#include <vector>

int pivot_index(const std::vector<int>& nums) {
    long long soma_total = 0;
    for (int valor : nums) {
        soma_total += valor;
    }

    long long soma_esquerda = 0;
    for (std::size_t i = 0; i < nums.size(); ++i) {
        const long long soma_direita = soma_total - soma_esquerda - nums[i];
        if (soma_esquerda == soma_direita) {
            return static_cast<int>(i);
        }
        soma_esquerda += nums[i];
    }

    return -1;
}
