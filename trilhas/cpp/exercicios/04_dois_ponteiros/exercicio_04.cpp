/*
Exercício 04 — Boss LeetCode 283: Move Zeroes

Enunciado:
Dado um vetor de inteiros nums, mova todos os elementos iguais a 0 para o final
do vetor, preservando a ordem relativa dos elementos diferentes de zero. A
operação deve ser feita in-place diretamente sobre nums, sem criar uma cópia do
vetor. Implemente a função mover_zeros(nums).

Exemplos:
    nums = {0, 1, 0, 3, 12}    -> {1, 3, 12, 0, 0}
    nums = {0}                 -> {0}
    nums = {}                  -> {}
    nums = {1, 2, 3}           -> {1, 2, 3}
    nums = {0, 0, 0}           -> {0, 0, 0}
    nums = {-1, 0, -2, 0, 3}   -> {-1, -2, 3, 0, 0}

Restrições:
    0 <= nums.size() <= 100_000
    A transformação deve ocorrer in-place em nums, com O(1) de espaço extra.
    A ordem relativa dos elementos não nulos deve ser preservada.
    Modo fundamentos: use ponteiro lento (escrita) e ponteiro rápido (leitura).
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = nums.size().
    Espaço extra: O(1) in-place.
*/

#include <utility>
#include <vector>

void mover_zeros(std::vector<int>& nums) {
    std::size_t escrita = 0;

    for (std::size_t leitura = 0; leitura < nums.size(); ++leitura) {
        if (nums[leitura] != 0) {
            if (leitura != escrita) {
                std::swap(nums[escrita], nums[leitura]);
            }
            ++escrita;
        }
    }
}
