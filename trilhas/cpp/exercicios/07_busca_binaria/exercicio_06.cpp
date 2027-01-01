/*
Exercício 06 — Find First and Last Position of Element in Sorted Array (LeetCode 34)

Enunciado:
Dado um vetor nums ordenado em ordem não decrescente e um inteiro target,
encontre a posição inicial e a posição final de target em nums. Se target não
for encontrado, retorne {-1, -1}. Implemente buscar_limite_esquerdo(nums,
target), buscar_limite_direito(nums, target) e intervalo_ocorrencias(nums,
target) executando em tempo O(log n).

Exemplos:
    intervalo_ocorrencias({5, 7, 7, 8, 8, 10}, 8)   -> {3, 4}
    intervalo_ocorrencias({5, 7, 7, 8, 8, 10}, 6)   -> {-1, -1}
    intervalo_ocorrencias({}, 0)                    -> {-1, -1}
    intervalo_ocorrencias({2, 2, 2, 2}, 2)          -> {0, 3}

Restrições:
    0 <= nums.size() <= 100_000
    -1_000_000_000 <= nums[i], target <= 1_000_000_000
    O vetor está em ordem não decrescente.
    Não modifique o vetor recebido.
    Modo fundamentos: implemente a busca binária manualmente. Proibido usar
    std::binary_search, std::lower_bound, std::upper_bound e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(log n).
    Espaço extra: O(1).
*/

#include <vector>

int buscar_limite_esquerdo(const std::vector<int>& nums, int target) {
    int esq = 0;
    int dir = static_cast<int>(nums.size());

    while (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        if (nums[meio] < target) {
            esq = meio + 1;
        } else {
            dir = meio;
        }
    }

    return esq;
}

int buscar_limite_direito(const std::vector<int>& nums, int target) {
    int esq = 0;
    int dir = static_cast<int>(nums.size());

    while (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        if (nums[meio] <= target) {
            esq = meio + 1;
        } else {
            dir = meio;
        }
    }

    return esq;
}

std::vector<int> intervalo_ocorrencias(const std::vector<int>& nums, int target) {
    const int n = static_cast<int>(nums.size());
    const int inicio = buscar_limite_esquerdo(nums, target);
    if (inicio == n || nums[inicio] != target) {
        return {-1, -1};
    }

    const int fim = buscar_limite_direito(nums, target) - 1;
    return {inicio, fim};
}
