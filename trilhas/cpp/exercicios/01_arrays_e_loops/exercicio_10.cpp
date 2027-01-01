/*
Exercício 10 — Os Pares de Al-Kwarizmi

Enunciado:
Nos mercados de Bagdá, um mercador dispõe de uma fileira de moedas numeradas,
cada uma gravada com um valor inteiro (positivo, negativo ou zero). Ele quer
descobrir quantos pares distintos de posições (i, j), com i < j, têm valores
cuja soma é exatamente igual a uma meta inteira chamada alvo. Dois pares são
considerados distintos sempre que diferem em pelo menos uma posição, mesmo
que os valores gravados nas moedas sejam repetidos. Implemente a função
contar_pares_com_soma(valores, alvo), que devolve a quantidade de pares
(i, j) com 0 <= i < j < valores.size() tais que valores[i] + valores[j] == alvo.
Trate o vetor recebido como somente leitura (não modifique a entrada).

Exemplos:
    contar_pares_com_soma({}, 10)                       -> 0
    contar_pares_com_soma({5}, 10)                      -> 0
    contar_pares_com_soma({2, 7, 11, 15}, 9)            -> 1
    contar_pares_com_soma({1, 5, 7, -1, 5}, 6)          -> 3
    contar_pares_com_soma({3, 3, 3, 3}, 6)              -> 6
    contar_pares_com_soma({0, 0, 0}, 0)                 -> 3
    contar_pares_com_soma({-4, -1, -3, -2}, -5)         -> 2
    contar_pares_com_soma({1, 2, 3, 4}, 10)             -> 0

Restrições:
    0 <= valores.size() <= 5_000
    -1'000'000'000'000 <= valores[i], alvo <= 1'000'000'000'000
    A soma de dois elementos e o total de pares cabem em long long.
    Apenas pares com índices estritamente crescentes (i < j) contam; um
    elemento nunca faz par consigo mesmo.
    Não modifique o vetor recebido.
    Modo fundamentos: use laços aninhados manuais (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n^2) — percurso de todos os pares (i, j) com i < j.
    Espaço extra: O(1) — apenas o contador de pares e índices dos laços.
*/

#include <cstddef>
#include <vector>

long long contar_pares_com_soma(const std::vector<long long>& valores, long long alvo) {
    const std::size_t n = valores.size();
    long long total_pares = 0;

    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i + 1; j < n; ++j) {
            if (valores[i] + valores[j] == alvo) {
                ++total_pares;
            }
        }
    }

    return total_pares;
}
