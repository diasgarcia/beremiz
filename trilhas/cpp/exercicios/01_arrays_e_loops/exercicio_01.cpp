/*
Exercício 01 — O Inventário do Alquimista

Enunciado:
O alquimista registra numa lista os valores inteiros das essências de cada
frasco do seu inventário (podem ser positivos, negativos ou zero). Ao fim do
dia, ele precisa de dois números calculados em uma única passada pela lista:
a soma de todas as essências e o produto delas. Implemente a função
somar_e_multiplicar(valores), que devolve um std::pair<long long, long long>
no formato {soma, produto}. Trate a lista recebida como somente leitura (não
modifique a entrada). Para a lista vazia, valem os elementos neutros: soma 0
e produto 1.

Exemplos:
    somar_e_multiplicar({})         -> {0, 1}
    somar_e_multiplicar({7})        -> {7, 7}
    somar_e_multiplicar({2, 3, 4})  -> {9, 24}
    somar_e_multiplicar({-2, -3})   -> {-5, 6}

Restrições:
    0 <= valores.size() <= 100_000
    -1_500_000_000 <= valores[i] <= 1_500_000_000
    O produto total de cada entrada cabe em long long.
    Não modifique o vetor recebido.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.
    A lista vazia deve retornar {0, 1}, os elementos neutros de cada operação.

Complexidade esperada:
    Tempo: O(n) — uma única passada pelo vetor.
    Espaço extra: O(1) — apenas as variáveis acumuladoras.
*/

#include <utility>
#include <vector>

std::pair<long long, long long> somar_e_multiplicar(const std::vector<int>& valores) {
    long long soma = 0;
    long long produto = 1;

    for (int valor : valores) {
        soma += valor;
        produto *= valor;
    }

    return {soma, produto};
}
