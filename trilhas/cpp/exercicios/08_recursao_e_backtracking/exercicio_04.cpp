/*
Exercício 04 — Subconjuntos com Soma Alvo

Enunciado:
Dado um vetor de inteiros nums (que pode conter valores negativos, zeros e
duplicados) e um inteiro alvo, implemente contar_subconjuntos_com_soma(nums,
alvo) para retornar quantos subconjuntos (escolhas de índices distintos) têm
soma exatamente igual a alvo. Use uma árvore de decisão recursiva que, para
cada índice, explora os ramos de excluir e incluir o elemento atual. O
subconjunto vazio tem soma 0.

Exemplos:
    contar_subconjuntos_com_soma({}, 0)              -> 1
    contar_subconjuntos_com_soma({}, 5)              -> 0
    contar_subconjuntos_com_soma({1, 2, 3}, 3)       -> 2
    contar_subconjuntos_com_soma({2, 2, 2}, 4)       -> 3
    contar_subconjuntos_com_soma({-1, 1, 2}, 1)      -> 2

Restrições:
    0 <= nums.size() <= 20
    -1_000_000 <= nums[i], alvo <= 1_000_000
    Não modifique o vetor recebido.
    Modo fundamentos: proibido usar std::next_permutation, std::prev_permutation
    e bibliotecas externas.

Complexidade esperada:
    Tempo: O(2^n) — árvore binária de decisão.
    Espaço extra: O(n) — profundidade da pilha de recursão.
*/

#include <cstddef>
#include <vector>

int contar_recursivo(std::size_t indice,
                     int soma_atual,
                     const std::vector<int>& nums,
                     int alvo) {
    if (indice == nums.size()) {
        return soma_atual == alvo ? 1 : 0;
    }

    const int sem_atual = contar_recursivo(indice + 1, soma_atual, nums, alvo);
    const int com_atual =
        contar_recursivo(indice + 1, soma_atual + nums[indice], nums, alvo);
    return sem_atual + com_atual;
}

int contar_subconjuntos_com_soma(const std::vector<int>& nums, int alvo) {
    return contar_recursivo(0, 0, nums, alvo);
}
