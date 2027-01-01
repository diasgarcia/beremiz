/*
Exercício 07 — Permutations (LeetCode 46)

Enunciado:
Dado um vetor nums de inteiros distintos, implemente gerar_permutacoes(nums)
para retornar todas as permutações possíveis em qualquer ordem. Utilize
backtracking com um vetor booleano de visitados (usados) e um estado atual
passado por referência, restaurando ambos no retorno da recursão. Para vetor
vazio, retorne {{}}.

Exemplos:
    gerar_permutacoes({})         -> {{}}
    gerar_permutacoes({1})        -> {{1}}
    gerar_permutacoes({0, 1})     -> {{0, 1}, {1, 0}}
    gerar_permutacoes({1, 2, 3})  -> {{1, 2, 3}, {1, 3, 2}, {2, 1, 3}, {2, 3, 1}, {3, 1, 2}, {3, 2, 1}}

Restrições:
    0 <= nums.size() <= 9
    Todos os elementos de nums são distintos.
    Não modifique o vetor recebido.
    Modo fundamentos: implemente manualmente com backtracking. Proibido usar
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * n!) — n! permutações com cópia de tamanho n em cada folha.
    Espaço extra: O(n) na pilha, vetor de usados e estado atual (excluindo saída).
*/

#include <cstddef>
#include <vector>

void explorar_permutacoes(const std::vector<int>& nums,
                          std::vector<bool>& usados,
                          std::vector<int>& atual,
                          std::vector<std::vector<int>>& resultados) {
    if (atual.size() == nums.size()) {
        resultados.push_back(atual);
        return;
    }

    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (usados[i]) {
            continue;
        }
        usados[i] = true;
        atual.push_back(nums[i]);
        explorar_permutacoes(nums, usados, atual, resultados);
        atual.pop_back();
        usados[i] = false;
    }
}

std::vector<std::vector<int>> gerar_permutacoes(const std::vector<int>& nums) {
    std::vector<std::vector<int>> resultados;
    std::vector<bool> usados(nums.size(), false);
    std::vector<int> atual;
    atual.reserve(nums.size());
    explorar_permutacoes(nums, usados, atual, resultados);
    return resultados;
}
