/*
Exercício 14 — Max Consecutive Ones (LeetCode 485)

Enunciado:
Dado um vetor binário nums contendo apenas os inteiros 0 e 1, devolva a maior
quantidade de dígitos 1 consecutivos presentes no vetor. Implemente a função
find_max_consecutive_ones(nums). Se o vetor estiver vazio ou não contiver
nenhum 1, devolva 0. Trate o vetor recebido como somente leitura (não
modifique a entrada).

Exemplos:
    find_max_consecutive_ones({})                     -> 0
    find_max_consecutive_ones({0})                    -> 0
    find_max_consecutive_ones({1})                    -> 1
    find_max_consecutive_ones({1, 1, 0, 1, 1, 1})     -> 3
    find_max_consecutive_ones({1, 0, 1, 1, 0, 1})     -> 2
    find_max_consecutive_ones({1, 1, 1, 1})           -> 4

Restrições:
    0 <= nums.size() <= 100_000
    nums[i] é 0 ou 1.
    Não modifique o vetor recebido.
    Modo fundamentos: use laço manual (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada por nums.
    Espaço extra: O(1) — apenas os contadores atual e máximo.
*/

#include <vector>

int find_max_consecutive_ones(const std::vector<int>& nums) {
    int maior = 0;
    int atual = 0;

    for (int valor : nums) {
        if (valor == 1) {
            ++atual;
            if (atual > maior) {
                maior = atual;
            }
        } else {
            atual = 0;
        }
    }

    return maior;
}
