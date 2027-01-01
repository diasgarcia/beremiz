/*
Exercício 07 — Próximo Elemento Maior à Direita

Enunciado:
Dado um vetor de inteiros não negativos valores, implemente a função
proximo_maior_a_direita(valores), que devolve um vetor resultado do mesmo
tamanho onde resultado[i] é o primeiro elemento estritamente maior que
valores[i] localizado à direita do índice i. Se não houver nenhum elemento
maior à direita, resultado[i] deve ser -1.

Exemplos:
    proximo_maior_a_direita({2, 1, 2, 4, 3})   -> {4, 2, 4, -1, -1}
    proximo_maior_a_direita({1, 2, 3, 4})      -> {2, 3, 4, -1}
    proximo_maior_a_direita({4, 3, 2, 1})      -> {-1, -1, -1, -1}
    proximo_maior_a_direita({5, 5, 5})         -> {-1, -1, -1}
    proximo_maior_a_direita({7})               -> {-1}
    proximo_maior_a_direita({})                -> {}

Restrições:
    0 <= valores.size() <= 100_000
    0 <= valores[i] <= 1'000'000'000
    Não modifique o vetor de entrada.
    Modo fundamentos: use pilha monotônica de índices em O(n), sem bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n) amortizado, onde n = valores.size().
    Espaço extra: O(n).
*/

#include <cstddef>
#include <vector>

std::vector<int> proximo_maior_a_direita(const std::vector<int>& valores) {
    const std::size_t n = valores.size();
    std::vector<int> resultado(n, -1);
    std::vector<std::size_t> pendentes;
    pendentes.reserve(n);

    for (std::size_t i = 0; i < n; ++i) {
        while (!pendentes.empty() && valores[i] > valores[pendentes.back()]) {
            resultado[pendentes.back()] = valores[i];
            pendentes.pop_back();
        }
        pendentes.push_back(i);
    }

    return resultado;
}
