/*
Exercício 04 — Search Insert Position (LeetCode 35)

Enunciado:
Dado um vetor ordenado nums de inteiros distintos e um valor target, implemente
posicao_de_insercao(nums, target) para retornar o índice se target for
encontrado. Caso contrário, retorne o índice onde target deveria ser inserido
para manter o vetor ordenado. Sua solução deve executar em O(log n).

Exemplos:
    posicao_de_insercao({1, 3, 5, 6}, 5)    -> 2
    posicao_de_insercao({1, 3, 5, 6}, 2)    -> 1
    posicao_de_insercao({1, 3, 5, 6}, 7)    -> 4
    posicao_de_insercao({1, 3, 5, 6}, 0)    -> 0
    posicao_de_insercao({}, 42)             -> 0

Restrições:
    0 <= nums.size() <= 100_000
    -1_000_000_000 <= nums[i], target <= 1_000_000_000
    Todos os elementos em nums são distintos e ordenados em ordem crescente.
    Não modifique o vetor recebido.
    Modo fundamentos: implemente a busca binária manualmente. Proibido usar
    std::binary_search, std::lower_bound, std::upper_bound e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(log n).
    Espaço extra: O(1).
*/

#include <vector>

int posicao_de_insercao(const std::vector<int>& nums, int target) {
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
