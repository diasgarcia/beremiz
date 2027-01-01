/*
Exercício 08 — Permutações Únicas com Duplicados

Enunciado:
Dado um vetor nums que pode conter elementos repetidos, implemente
gerar_permutacoes_unicas(nums) para retornar todas as permutações distintas em
ordem lexicográfica, sem gerar nem devolver permutações repetidas. Ordene uma
cópia da entrada (sem modificar nums) e pode ramos redundantes no mesmo nível
sempre que um elemento for igual ao anterior e o anterior ainda não tiver sido
usado no caminho atual. Para vetor vazio, retorne {{}}.

Exemplos:
    gerar_permutacoes_unicas({})           -> {{}}
    gerar_permutacoes_unicas({1, 1, 2})    -> {{1, 1, 2}, {1, 2, 1}, {2, 1, 1}}
    gerar_permutacoes_unicas({5, 5, 5})    -> {{5, 5, 5}}
    gerar_permutacoes_unicas({2, 1})       -> {{1, 2}, {2, 1}}

Restrições:
    0 <= nums.size() <= 9
    Pode haver elementos repetidos e negativos.
    Não modifique o vetor recebido.
    Modo fundamentos: implemente manualmente com backtracking e poda. Proibido
    usar std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * P), onde P é o número de permutações distintas (no pior caso n!).
    Espaço extra: O(n) na cópia ordenada, visitados e pilha (excluindo saída).
*/

#include <algorithm>
#include <cstddef>
#include <vector>

bool eh_duplicado_no_nivel(std::size_t i,
                           const std::vector<int>& ordenados,
                           const std::vector<bool>& usados) {
    return i > 0 && ordenados[i] == ordenados[i - 1] && !usados[i - 1];
}

void explorar_permutacoes_unicas(const std::vector<int>& ordenados,
                                 std::vector<bool>& usados,
                                 std::vector<int>& atual,
                                 std::vector<std::vector<int>>& resultados) {
    if (atual.size() == ordenados.size()) {
        resultados.push_back(atual);
        return;
    }

    for (std::size_t i = 0; i < ordenados.size(); ++i) {
        if (usados[i] || eh_duplicado_no_nivel(i, ordenados, usados)) {
            continue;
        }
        usados[i] = true;
        atual.push_back(ordenados[i]);
        explorar_permutacoes_unicas(ordenados, usados, atual, resultados);
        atual.pop_back();
        usados[i] = false;
    }
}

std::vector<std::vector<int>> gerar_permutacoes_unicas(const std::vector<int>& nums) {
    std::vector<int> ordenados = nums;
    std::sort(ordenados.begin(), ordenados.end());

    std::vector<std::vector<int>> resultados;
    std::vector<bool> usados(ordenados.size(), false);
    std::vector<int> atual;
    atual.reserve(ordenados.size());
    explorar_permutacoes_unicas(ordenados, usados, atual, resultados);
    return resultados;
}
