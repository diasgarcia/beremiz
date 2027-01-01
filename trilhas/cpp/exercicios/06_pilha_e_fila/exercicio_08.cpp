/*
Exercício 08 — Daily Temperatures (LeetCode 739)

Enunciado:
Dado um vetor de inteiros temperaturas representando as temperaturas diárias,
implemente a função temperaturas_diarias(temperaturas), que devolve um vetor
espera do mesmo tamanho onde espera[i] é o número de dias que você precisa
aguardar após o dia i para ter uma temperatura estritamente mais alta. Se não
houver nenhum dia futuro mais quente, espera[i] deve ser 0.

Exemplos:
    temperaturas_diarias({73, 74, 75, 71, 69, 72, 76, 73})
        -> {1, 1, 4, 2, 1, 1, 0, 0}
    temperaturas_diarias({30, 40, 50, 60}) -> {1, 1, 1, 0}
    temperaturas_diarias({30, 60, 90})     -> {1, 1, 0}
    temperaturas_diarias({90, 80, 70})     -> {0, 0, 0}
    temperaturas_diarias({})               -> {}

Restrições:
    0 <= temperaturas.size() <= 100_000
    -50 <= temperaturas[i] <= 150
    Não modifique o vetor de entrada.
    Modo fundamentos: use pilha monotônica decrescente de índices em O(n), sem
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) amortizado, onde n = temperaturas.size().
    Espaço extra: O(n).
*/

#include <cstddef>
#include <vector>

std::vector<int> temperaturas_diarias(const std::vector<int>& temperaturas) {
    const std::size_t n = temperaturas.size();
    std::vector<int> espera(n, 0);
    std::vector<std::size_t> pilha;
    pilha.reserve(n);

    for (std::size_t i = 0; i < n; ++i) {
        while (!pilha.empty() && temperaturas[i] > temperaturas[pilha.back()]) {
            const std::size_t dia_anterior = pilha.back();
            pilha.pop_back();
            espera[dia_anterior] = static_cast<int>(i - dia_anterior);
        }
        pilha.push_back(i);
    }

    return espera;
}
