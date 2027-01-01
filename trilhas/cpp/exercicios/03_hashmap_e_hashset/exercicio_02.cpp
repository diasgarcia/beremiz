/*
Exercício 02 — Boss LeetCode 217: Contains Duplicate

Enunciado:
Dado um vetor de inteiros nums, determine se existe algum valor que apareça
pelo menos duas vezes no vetor. Implemente a função contem_duplicado(nums),
que devolve true caso haja ao menos um elemento repetido e false caso todos os
elementos sejam distintos (ou o vetor esteja vazio). Não modifique o vetor
recebido.

Exemplos:
    contem_duplicado({1, 2, 3, 1})                      -> true
    contem_duplicado({1, 2, 3, 4})                      -> false
    contem_duplicado({1, 1, 1, 3, 3, 4, 3, 2, 4, 2})    -> true
    contem_duplicado({})                                -> false
    contem_duplicado({42})                              -> false
    contem_duplicado({-10, 0, 5, -10})                  -> true

Restrições:
    0 <= nums.size() <= 100_000
    -1'000'000'000 <= nums[i] <= 1'000'000'000
    Não modifique o vetor recebido.
    Modo fundamentos: use std::unordered_set em passagem única, retornando
    assim que detectar o primeiro duplicado. Não use std::sort nem bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n) médio, onde n = nums.size().
    Espaço extra: O(n) no pior caso (quando todos os elementos são distintos).
*/

#include <unordered_set>
#include <vector>

bool contem_duplicado(const std::vector<int>& nums) {
    std::unordered_set<int> vistos;
    vistos.reserve(nums.size());

    for (int valor : nums) {
        if (!vistos.insert(valor).second) {
            return true;
        }
    }

    return false;
}
