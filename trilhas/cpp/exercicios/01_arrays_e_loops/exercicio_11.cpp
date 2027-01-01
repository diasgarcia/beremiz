/*
Exercício 11 — O Tabuleiro de Samarcanda

Enunciado:
No observatório de Samarcanda, os astrônomos registram medições inteiras em
um tabuleiro quadrado de N linhas por N colunas. Para calibrar o astrolábio,
eles precisam somar todos os valores localizados na diagonal principal
(posições onde linha == coluna) e na diagonal secundária (posições onde
linha + coluna == N - 1). Quando N é ímpar, a célula central pertence às duas
diagonais, mas seu valor deve ser contado apenas uma única vez. Implemente a
função soma_diagonais_matriz(matriz), que devolve essa soma como long long.
Se a matriz estiver vazia, devolva 0. Trate a matriz recebida como somente
leitura (não modifique a entrada).

Exemplos:
    soma_diagonais_matriz({})                                    -> 0
    soma_diagonais_matriz({{7}})                                 -> 7
    soma_diagonais_matriz({{1, 2}, {3, 4}})                      -> 10
    soma_diagonais_matriz({{1, 2, 3}, {4, 5, 6}, {7, 8, 9}})     -> 25
    soma_diagonais_matriz({{-1, -2, -3}, {-4, -5, -6}, {-7, -8, -9}}) -> -25

Restrições:
    0 <= N <= 2_000 (matriz quadrada N x N)
    -1'000'000'000'000 <= matriz[i][j] <= 1'000'000'000'000
    A soma resultante cabe em long long.
    Em matrizes de ordem ímpar, o elemento central matriz[N / 2][N / 2] deve
    ser contabilizado uma única vez.
    Não modifique a matriz recebida.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — percurso direto pelas duas diagonais em um único laço, onde
    n = matriz.size().
    Espaço extra: O(1) — apenas o acumulador.
*/

#include <cstddef>
#include <vector>

long long soma_diagonais_matriz(const std::vector<std::vector<long long>>& matriz) {
    const std::size_t n = matriz.size();
    long long soma = 0;

    for (std::size_t i = 0; i < n; ++i) {
        soma += matriz[i][i];
        const std::size_t col_secundaria = n - 1 - i;
        if (col_secundaria != i) {
            soma += matriz[i][col_secundaria];
        }
    }

    return soma;
}
