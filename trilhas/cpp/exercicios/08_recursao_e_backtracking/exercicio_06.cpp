/*
Exercício 06 — Combinações de K Elementos

Enunciado:
Dados dois inteiros n e k, implemente gerar_combinacoes(n, k) para retornar
todas as combinações possíveis de k números distintos escolhidos do intervalo
[1, n]. Cada combinação deve estar em ordem crescente, sem duplicatas. Use
backtracking com índice inicial e poda (interrompendo o laço quando não houver
elementos suficientes restantes para completar k itens). Se k < 0 ou k > n,
retorne um vetor vazio; se k == 0, retorne {{}}.

Exemplos:
    gerar_combinacoes(4, 2)   -> {{1, 2}, {1, 3}, {1, 4}, {2, 3}, {2, 4}, {3, 4}}
    gerar_combinacoes(1, 1)   -> {{1}}
    gerar_combinacoes(3, 0)   -> {{}}
    gerar_combinacoes(2, 5)   -> {}

Restrições:
    0 <= n <= 20
    0 <= k <= 20
    Modo fundamentos: proibido usar std::next_permutation, std::prev_permutation
    e bibliotecas externas.

Complexidade esperada:
    Tempo: O(k * C(n, k)) — apenas combinações válidas são construídas graças à poda.
    Espaço extra: O(k) na pilha e estado temporário (excluindo a saída).
*/

#include <cstddef>
#include <vector>

void explorar_combinacoes(int inicio,
                          int n,
                          int k,
                          std::vector<int>& atual,
                          std::vector<std::vector<int>>& resultados) {
    if (static_cast<int>(atual.size()) == k) {
        resultados.push_back(atual);
        return;
    }

    const int faltam = k - static_cast<int>(atual.size());
    const int limite = n - faltam + 1;
    for (int i = inicio; i <= limite; ++i) {
        atual.push_back(i);
        explorar_combinacoes(i + 1, n, k, atual, resultados);
        atual.pop_back();
    }
}

std::vector<std::vector<int>> gerar_combinacoes(int n, int k) {
    if (k < 0 || k > n) {
        return {};
    }

    std::vector<std::vector<int>> resultados;
    std::vector<int> atual;
    atual.reserve(static_cast<std::size_t>(k));
    explorar_combinacoes(1, n, k, atual, resultados);
    return resultados;
}
