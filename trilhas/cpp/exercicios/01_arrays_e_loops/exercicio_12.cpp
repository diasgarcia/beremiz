/*
Exercício 12 — Running Sum of 1d Array (LeetCode 1480)

Enunciado:
Dado um vetor de inteiros nums, definimos a soma acumulada (running sum) de
nums como resultado[i] = nums[0] + nums[1] + ... + nums[i] para cada posição
válida i. Implemente a função running_sum(nums), que constrói e devolve um
novo vetor com as somas acumuladas de nums, sem modificar o vetor original.
Para um vetor vazio, devolva um vetor vazio.

Exemplos:
    running_sum({})                 -> {}
    running_sum({5})                -> {5}
    running_sum({1, 2, 3, 4})       -> {1, 3, 6, 10}
    running_sum({1, 1, 1, 1, 1})    -> {1, 2, 3, 4, 5}
    running_sum({3, 1, 2, 10, 1})   -> {3, 4, 6, 16, 17}
    running_sum({-2, 5, -3, 0})     -> {-2, 3, 0, 0}

Restrições:
    0 <= nums.size() <= 100_000
    -1'000'000'000 <= nums[i] <= 1'000'000'000
    As somas acumuladas podem ultrapassar os limites de int de 32 bits;
    utilize long long no vetor de retorno.
    Não modifique o vetor recebido.
    Modo fundamentos: use laço manual (for/while). Proibido std::partial_sum,
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada por nums.
    Espaço extra: O(n) — vetor de saída com o mesmo tamanho de nums.
*/

#include <vector>

std::vector<long long> running_sum(const std::vector<long long>& nums) {
    std::vector<long long> resultado;
    resultado.reserve(nums.size());

    long long acumulado = 0;
    for (long long valor : nums) {
        acumulado += valor;
        resultado.push_back(acumulado);
    }

    return resultado;
}
