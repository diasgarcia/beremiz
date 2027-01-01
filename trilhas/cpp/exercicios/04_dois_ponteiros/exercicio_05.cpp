/*
Exercício 05 — Fusão de Dois Pergaminhos Ordenados

Enunciado:
Dois escribas mantêm listas de datas já ordenadas em ordem não decrescente.
Implemente a função mesclar_ordenados(a, b), que combina todos os elementos de
a e b em um único vetor ordenado em ordem não decrescente, preservando
repetições. Resolva em tempo linear O(n + m) com dois ponteiros percorrendo a e
b simultaneamente, sem chamar algoritmos de ordenação. Não modifique os vetores
recebidos.

Exemplos:
    mesclar_ordenados({1, 3, 5}, {2, 4, 6})        -> {1, 2, 3, 4, 5, 6}
    mesclar_ordenados({}, {1, 2})                  -> {1, 2}
    mesclar_ordenados({1, 2, 2}, {2, 3})           -> {1, 2, 2, 2, 3}
    mesclar_ordenados({-5, -1}, {-3, 0, 4})        -> {-5, -3, -1, 0, 4}
    mesclar_ordenados({}, {})                      -> {}

Restrições:
    0 <= a.size(), b.size() <= 100_000
    Tanto a quanto b estão garantidamente ordenados em ordem não decrescente.
    Não modifique os vetores recebidos.
    Modo fundamentos: use dois ponteiros manuais percorrendo a e b. Não use
    std::sort, std::merge nem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n + m), onde n = a.size() e m = b.size().
    Espaço extra: O(n + m) apenas para o vetor de saída.
*/

#include <vector>

std::vector<int> mesclar_ordenados(const std::vector<int>& a,
                                   const std::vector<int>& b) {
    std::vector<int> resultado;
    resultado.reserve(a.size() + b.size());

    std::size_t i = 0;
    std::size_t j = 0;

    while (i < a.size() && j < b.size()) {
        if (a[i] <= b[j]) {
            resultado.push_back(a[i]);
            ++i;
        } else {
            resultado.push_back(b[j]);
            ++j;
        }
    }

    while (i < a.size()) {
        resultado.push_back(a[i]);
        ++i;
    }

    while (j < b.size()) {
        resultado.push_back(b[j]);
        ++j;
    }

    return resultado;
}
