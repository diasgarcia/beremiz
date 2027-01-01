/*
Exercício 03 — O Termômetro da Expedição Polar

Enunciado:
A estação da expedição polar registra numa lista as leituras de temperatura
(em milésimos de grau Celsius) feitas por sua sonda ao longo do inverno. As
leituras podem ser positivas, negativas ou zero — e, no auge do inverno, é
comum que todas sejam negativas. Implemente a função
menor_e_maior(leituras), que devolve um std::pair<long long, long long> no
formato {menor, maior} com a menor e a maior leitura da lista. Trate a lista
recebida como somente leitura (não modifique a entrada). Se a lista estiver
vazia, devolva {0, 0} — a convenção da estação para "nenhuma leitura".

Exemplos:
    menor_e_maior({})                            -> {0, 0}
    menor_e_maior({-7})                          -> {-7, -7}
    menor_e_maior({-12, -30, -4, -18})           -> {-30, -4}
    menor_e_maior({3, -5, 8, -5})                -> {-5, 8}
    menor_e_maior({0, 0, 0})                     -> {0, 0}
    menor_e_maior({-3000000000, 1000000000000})  -> {-3000000000, 1000000000000}

Restrições:
    0 <= leituras.size() <= 100_000
    -1'000'000'000'000 <= leituras[i] <= 1'000'000'000'000
    As leituras podem ultrapassar os limites de int de 32 bits; por isso o
    vetor recebido é de long long.
    O par devolvido é {menor, maior}, nessa ordem.
    Se a lista estiver vazia, devolva {0, 0}.
    Não modifique o vetor recebido.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada pelo vetor.
    Espaço extra: O(1) — apenas as variáveis do menor e do maior.
*/

#include <utility>
#include <vector>

std::pair<long long, long long> menor_e_maior(const std::vector<long long>& leituras) {
    if (leituras.empty()) {
        return {0, 0};
    }

    long long menor = leituras[0];
    long long maior = leituras[0];

    for (long long leitura : leituras) {
        if (leitura < menor) {
            menor = leitura;
        } else if (leitura > maior) {
            maior = leitura;
        }
    }

    return {menor, maior};
}
