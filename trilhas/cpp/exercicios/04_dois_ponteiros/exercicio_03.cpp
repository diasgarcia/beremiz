/*
Exercício 03 — Compactação do Manuscrito

Enunciado:
Dado um vetor de inteiros nums e um inteiro valor, remova in-place todas as
ocorrências de valor preservando a ordem relativa dos elementos mantidos.
Implemente a função remover_ocorrencias_in_place(nums, valor), que compacta
todos os elementos diferentes de valor nas k primeiras posições de nums (na
ordem original) e devolve k. Os elementos além da posição k - 1 não importam.
Não aloque nenhum vetor auxiliar.

Exemplos:
    nums = {3, 2, 2, 3}, valor = 3           -> retorna 2, prefixo {2, 2}
    nums = {0, 1, 2, 2, 3, 0, 4, 2}, valor=2 -> retorna 5, prefixo {0, 1, 3, 0, 4}
    nums = {}, valor = 1                     -> retorna 0, prefixo {}
    nums = {5, 5, 5}, valor = 5              -> retorna 0, prefixo {}
    nums = {1, 2, 3}, valor = 9              -> retorna 3, prefixo {1, 2, 3}

Restrições:
    0 <= nums.size() <= 100_000
    A ordem relativa dos elementos mantidos deve ser preservada.
    Use dois ponteiros (escrita lento e leitura rápido) em O(1) de espaço extra.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = nums.size().
    Espaço extra: O(1) in-place.
*/

#include <vector>

int remover_ocorrencias_in_place(std::vector<int>& nums, int valor) {
    std::size_t escrita = 0;

    for (std::size_t leitura = 0; leitura < nums.size(); ++leitura) {
        if (nums[leitura] != valor) {
            nums[escrita] = nums[leitura];
            ++escrita;
        }
    }

    return static_cast<int>(escrita);
}
