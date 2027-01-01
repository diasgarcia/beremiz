/*
Exercício 03 — Interseção das Caravanas

Enunciado:
Duas caravanas mantêm listas de códigos de cidades visitadas ao longo do ano.
Implemente a função intersecao_unica(primeira, segunda), que devolve um vetor
contendo os códigos presentes em ambas as listas, sem repetições. Para que o
resultado seja determinístico sem precisar ordenar, os códigos devem aparecer
na ordem da primeira aparição em segunda. Não modifique os vetores recebidos.

Exemplos:
    intersecao_unica({1, 2, 2, 1}, {2, 2})               -> {2}
    intersecao_unica({4, 9, 5}, {9, 4, 9, 8, 4})         -> {9, 4}
    intersecao_unica({}, {1, 2, 3})                      -> {}
    intersecao_unica({1, 2, 3}, {4, 5, 6})               -> {}
    intersecao_unica({-3, 0, 5, 0}, {0, -3, 0, 9})       -> {0, -3}

Restrições:
    0 <= primeira.size() <= 100_000
    0 <= segunda.size() <= 100_000
    Os códigos podem ser positivos, negativos ou zero, e ambas as listas podem
    conter duplicados.
    Cada valor comum deve aparecer uma única vez na saída, na ordem da sua
    primeira aparição em segunda.
    Não modifique os vetores recebidos.
    Modo fundamentos: use std::unordered_set. Não use std::sort nem bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n + m) médio, onde n = primeira.size() e m = segunda.size().
    Espaço extra: O(n) para armazenar os elementos da primeira coleção.
*/

#include <unordered_set>
#include <vector>

std::vector<int> intersecao_unica(const std::vector<int>& primeira,
                                  const std::vector<int>& segunda) {
    std::vector<int> comuns;
    if (primeira.empty() || segunda.empty()) {
        return comuns;
    }

    std::unordered_set<int> disponiveis;
    disponiveis.reserve(primeira.size());
    for (int valor : primeira) {
        disponiveis.insert(valor);
    }

    for (int valor : segunda) {
        if (disponiveis.erase(valor) > 0) {
            comuns.push_back(valor);
        }
    }

    return comuns;
}
