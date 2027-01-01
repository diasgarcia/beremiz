/*
Exercício 06 — Deduplicação em Fluxo Ordenado

Enunciado:
Dado um vetor de inteiros nums já ordenado em ordem não decrescente, remova
os elementos duplicados in-place de modo que cada elemento distinto apareça
apenas uma vez, preservando a ordem relativa crescente. Implemente a função
remover_duplicados_ordenado(nums), que compacta os k elementos únicos nas k
primeiras posições de nums e devolve k. Os elementos além da posição k - 1 não
importam. Não aloque nenhum vetor auxiliar nem use HashSet.

Exemplos:
    nums = {1, 1, 2}                         -> retorna 2, prefixo {1, 2}
    nums = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4}    -> retorna 5, prefixo {0, 1, 2, 3, 4}
    nums = {}                                -> retorna 0, prefixo {}
    nums = {7}                               -> retorna 1, prefixo {7}
    nums = {5, 5, 5, 5}                      -> retorna 1, prefixo {5}

Restrições:
    0 <= nums.size() <= 100_000
    nums está garantidamente ordenado em ordem não decrescente.
    Operação in-place com O(1) de espaço extra (ponteiro lento escrita e rápido
    leitura).
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = nums.size().
    Espaço extra: O(1) in-place.
*/

#include <vector>

int remover_duplicados_ordenado(std::vector<int>& nums) {
    if (nums.empty()) {
        return 0;
    }

    std::size_t escrita = 1;
    for (std::size_t leitura = 1; leitura < nums.size(); ++leitura) {
        if (nums[leitura] != nums[escrita - 1]) {
            nums[escrita] = nums[leitura];
            ++escrita;
        }
    }

    return static_cast<int>(escrita);
}
