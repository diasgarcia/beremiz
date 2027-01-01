/*
Exercício 05 — Subsets (LeetCode 78)

Enunciado:
Dado um vetor nums de inteiros distintos, implemente gerar_subconjuntos(nums)
para retornar todos os subconjuntos possíveis (o conjunto das partes). A
solução não deve conter subconjuntos duplicados e pode retorná-los em qualquer
ordem. Utilize backtracking com um vetor mutável passado por referência
(escolher -> explorar -> desfazer) e copie o estado ao atingir cada folha.

Exemplos:
    gerar_subconjuntos({})          -> {{}}
    gerar_subconjuntos({0})         -> {{}, {0}}
    gerar_subconjuntos({1, 2, 3})   -> {{}, {1}, {2}, {3}, {1, 2}, {1, 3}, {2, 3}, {1, 2, 3}}

Restrições:
    0 <= nums.size() <= 16
    Todos os elementos de nums são distintos.
    Não modifique o vetor recebido.
    Modo fundamentos: proibido usar std::next_permutation, std::prev_permutation
    e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * 2^n) — 2^n subconjuntos, cada cópia custando até O(n).
    Espaço extra: O(n) na pilha e estado temporário (excluindo a saída).
*/

#include <cstddef>
#include <vector>

void explorar_subconjuntos(std::size_t indice,
                           const std::vector<int>& nums,
                           std::vector<int>& atual,
                           std::vector<std::vector<int>>& resultados) {
    if (indice == nums.size()) {
        resultados.push_back(atual);
        return;
    }

    explorar_subconjuntos(indice + 1, nums, atual, resultados);

    atual.push_back(nums[indice]);
    explorar_subconjuntos(indice + 1, nums, atual, resultados);
    atual.pop_back();
}

std::vector<std::vector<int>> gerar_subconjuntos(const std::vector<int>& nums) {
    std::vector<std::vector<int>> resultados;
    std::vector<int> atual;
    atual.reserve(nums.size());
    explorar_subconjuntos(0, nums, atual, resultados);
    return resultados;
}
