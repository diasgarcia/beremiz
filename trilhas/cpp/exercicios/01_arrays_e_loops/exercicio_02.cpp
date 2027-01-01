/*
Exercício 02 — O Painel da Estação Solar

Enunciado:
A estação solar registra numa lista as leituras inteiras de energia de cada
sensor ao longo do dia (podem ser positivas, negativas ou zero). O painel
central recebe ainda um limite de alerta e precisa, em uma única passada pela
lista, de dois números sobre as leituras que ficaram estritamente acima desse
limite: a quantidade de leituras e a soma delas. Implemente a função
contar_e_somar_acima_de(leituras, limite), que devolve um
std::pair<int, long long> no formato {quantidade, soma}. Leitura igual ao
limite NÃO conta. Trate a lista recebida como somente leitura (não modifique
a entrada). Se a lista estiver vazia ou nenhuma leitura superar o limite,
devolva {0, 0}.

Exemplos:
    contar_e_somar_acima_de({}, 10)                -> {0, 0}
    contar_e_somar_acima_de({12}, 10)              -> {1, 12}
    contar_e_somar_acima_de({-5, -2, -8, -1}, -4)  -> {2, -3}
    contar_e_somar_acima_de({1, 2, 3}, 3)          -> {0, 0}
    contar_e_somar_acima_de({4, 5, 6}, 3)          -> {3, 15}

Restrições:
    0 <= leituras.size() <= 100_000
    -1_500_000_000 <= leituras[i] <= 1_500_000_000
    -2_000_000_000 <= limite <= 2_000_000_000
    A soma das leituras acima do limite cabe em long long (pode passar de int).
    Somente leituras estritamente maiores que limite contam (leitura igual ao
    limite não conta).
    Não modifique o vetor recebido.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada pelo vetor.
    Espaço extra: O(1) — apenas o contador e o acumulador.
*/

#include <utility>
#include <vector>

std::pair<int, long long> contar_e_somar_acima_de(const std::vector<int>& leituras, int limite) {
    int quantidade = 0;
    long long soma = 0;

    for (int leitura : leituras) {
        if (leitura > limite) {
            ++quantidade;
            soma += leitura;
        }
    }

    return {quantidade, soma};
}
