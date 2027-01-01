/*
Prática 01 — Tabela Progressiva de Frete por Faixa de Peso

Enunciado:
Uma transportadora mantém uma tabela de frete ordenada pelo peso máximo de cada
faixa no formato {peso_maximo_gramas, tarifa_centavos}. Dado o peso de uma
encomenda em gramas, implemente calcular_tarifa_frete(tabela, peso_gramas) para
encontrar a primeira faixa cujo peso máximo seja maior ou igual a peso_gramas e
retornar sua tarifa em centavos. Para peso menor ou igual a zero, retorne 0. Se
a tabela estiver vazia ou o peso ultrapassar todas as faixas disponíveis,
retorne -1.

Exemplos:
    calcular_tarifa_frete({{500, 1200}, {2000, 1850}, {5000, 2900}}, 300)   -> 1200
    calcular_tarifa_frete({{500, 1200}, {2000, 1850}, {5000, 2900}}, 500)   -> 1200
    calcular_tarifa_frete({{500, 1200}, {2000, 1850}, {5000, 2900}}, 1200)  -> 1850
    calcular_tarifa_frete({{500, 1200}, {2000, 1850}, {5000, 2900}}, 6000)  -> -1

Restrições:
    0 <= tabela.size() <= 100_000
    A tabela está ordenada em ordem estritamente crescente por peso_maximo_gramas.
    Não modifique o vetor recebido.
    Modo vida_real: use os algoritmos de busca binária da biblioteca padrão
    C++20, como std::ranges::lower_bound com projeção ou std::lower_bound.

Complexidade esperada:
    Tempo: O(log n).
    Espaço extra: O(1).
*/

#include <algorithm>
#include <utility>
#include <vector>

int calcular_tarifa_frete(const std::vector<std::pair<int, int>>& tabela,
                          int peso_gramas) {
    if (peso_gramas <= 0) {
        return 0;
    }

    auto it = std::ranges::lower_bound(
        tabela,
        peso_gramas,
        {},
        &std::pair<int, int>::first
    );

    if (it == tabela.end()) {
        return -1;
    }

    return it->second;
}
