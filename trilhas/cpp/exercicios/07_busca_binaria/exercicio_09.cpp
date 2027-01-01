/*
Exercício 09 — Search in Rotated Sorted Array (LeetCode 33)

Enunciado:
Dado um vetor nums de inteiros distintos originalmente ordenado em ordem
crescente e possivelmente rotacionado em um pivô desconhecido, e um inteiro
target, implemente buscar_em_rotacionado(nums, target) para retornar o índice
de target em nums, ou -1 se target não estiver presente. Sua solução deve
executar em tempo O(log n).

Exemplos:
    buscar_em_rotacionado({4, 5, 6, 7, 0, 1, 2}, 0)  -> 4
    buscar_em_rotacionado({4, 5, 6, 7, 0, 1, 2}, 3)  -> -1
    buscar_em_rotacionado({1}, 0)                    -> -1
    buscar_em_rotacionado({3, 1}, 1)                 -> 1

Restrições:
    0 <= nums.size() <= 200_000
    -1_000_000_000 <= nums[i], target <= 1_000_000_000
    Todos os elementos em nums são distintos.
    Não modifique o vetor recebido.
    Modo fundamentos: implemente a busca binária manualmente. Proibido usar
    std::binary_search, std::lower_bound, std::upper_bound e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(log n).
    Espaço extra: O(1).
*/

#include <vector>

bool esta_no_intervalo(int valor, int inicio, int fim) {
    return valor >= inicio && valor <= fim;
}

int buscar_em_rotacionado(const std::vector<int>& nums, int target) {
    int esq = 0;
    int dir = static_cast<int>(nums.size()) - 1;

    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        if (nums[meio] == target) {
            return meio;
        }

        if (nums[esq] <= nums[meio]) {
            if (esta_no_intervalo(target, nums[esq], nums[meio])) {
                dir = meio - 1;
            } else {
                esq = meio + 1;
            }
        } else {
            if (esta_no_intervalo(target, nums[meio], nums[dir])) {
                esq = meio + 1;
            } else {
                dir = meio - 1;
            }
        }
    }

    return -1;
}
