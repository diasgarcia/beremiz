/*
Exercício 08 — O Relógio Deslocado

Enunciado:
Um vetor originalmente ordenado em ordem estritamente crescente sofreu uma
rotação cíclica para a direita entre 0 e n - 1 vezes (por exemplo,
{0, 1, 2, 4, 5, 6, 7} pode virar {4, 5, 6, 7, 0, 1, 2}). Implemente a função
encontrar_minimo_rotacionado(nums) para retornar o menor valor presente no
vetor em tempo O(log n). Considere que todos os elementos são distintos e que
para vetor vazio a função retorna 0.

Exemplos:
    encontrar_minimo_rotacionado({3, 4, 5, 1, 2})        -> 1
    encontrar_minimo_rotacionado({4, 5, 6, 7, 0, 1, 2})  -> 0
    encontrar_minimo_rotacionado({11, 13, 15, 17})       -> 11
    encontrar_minimo_rotacionado({9})                    -> 9

Restrições:
    0 <= nums.size() <= 200_000
    -1_000_000_000 <= nums[i] <= 1_000_000_000
    Todos os elementos em nums são únicos.
    Não modifique o vetor recebido.
    Modo fundamentos: implemente a busca binária manualmente. Proibido usar
    std::binary_search, std::lower_bound, std::upper_bound e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(log n).
    Espaço extra: O(1).
*/

#include <vector>

int encontrar_minimo_rotacionado(const std::vector<int>& nums) {
    if (nums.empty()) {
        return 0;
    }

    int esq = 0;
    int dir = static_cast<int>(nums.size()) - 1;

    while (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        if (nums[meio] > nums[dir]) {
            esq = meio + 1;
        } else {
            dir = meio;
        }
    }

    return nums[esq];
}
