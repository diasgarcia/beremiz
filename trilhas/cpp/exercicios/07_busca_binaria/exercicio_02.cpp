/*
Exercício 02 — Binary Search (LeetCode 704)

Enunciado:
Dado um vetor de inteiros nums ordenado em ordem estritamente crescente e um
inteiro target, implemente buscar_binaria(nums, target) para localizar target
em nums. Se target existir, retorne seu índice; caso contrário, retorne -1.
Sua solução deve operar em tempo logarítmico O(log n).

Exemplos:
    buscar_binaria({-1, 0, 3, 5, 9, 12}, 9)     -> 4
    buscar_binaria({-1, 0, 3, 5, 9, 12}, 2)     -> -1
    buscar_binaria({5}, 5)                      -> 0
    buscar_binaria({}, 0)                       -> -1

Restrições:
    0 <= nums.size() <= 100_000
    -1_000_000_000 <= nums[i], target <= 1_000_000_000
    Todos os valores em nums são únicos e ordenados em ordem crescente.
    Não modifique o vetor recebido.
    Modo fundamentos: implemente a busca binária manualmente. Proibido usar
    std::binary_search, std::lower_bound, std::upper_bound e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(log n).
    Espaço extra: O(1).
*/

#include <vector>

int buscar_binaria(const std::vector<int>& nums, int target) {
    int esq = 0;
    int dir = static_cast<int>(nums.size()) - 1;

    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        if (nums[meio] == target) {
            return meio;
        }
        if (nums[meio] < target) {
            esq = meio + 1;
        } else {
            dir = meio - 1;
        }
    }

    return -1;
}
