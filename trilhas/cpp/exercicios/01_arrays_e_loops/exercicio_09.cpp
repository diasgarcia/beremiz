/*
Exercício 09 — O Equilíbrio da Ponte de Isfahan

Enunciado:
Durante a restauração de uma antiga ponte de Isfahan, o mestre pedreiro
precisa escolher um dos blocos da fileira para servir de pilar central. Os
blocos estão dispostos lado a lado e cada um recebeu uma medida inteira de
carga (positiva, negativa ou zero), anotada numa lista na ordem da esquerda
para a direita. O bloco escolhido como pilar fica apoiado diretamente sobre a
coluna e, por isso, sua própria carga não é contada em nenhum dos lados: para
a ponte ficar em equilíbrio, a soma das cargas dos blocos estritamente à
esquerda do pilar deve ser igual à soma das cargas dos blocos estritamente à
direita. Implemente a função indice_de_equilibrio(cargas), que devolve o
índice (base 0) do primeiro bloco, da esquerda para a direita, que pode servir
de pilar em equilíbrio. Se nenhum bloco puder servir, devolva -1. Se a lista
estiver vazia, não há bloco e a resposta é -1; se houver um único bloco, ele é
o pilar e o índice 0 está em equilíbrio (0 de cada lado). Trate a lista
recebida como somente leitura (não modifique a entrada).

Exemplos:
    indice_de_equilibrio({})                                            -> -1
    indice_de_equilibrio({42})                                          -> 0
    indice_de_equilibrio({1, 7, 3, 6, 5, 6})                            -> 3
    indice_de_equilibrio({2, 1, -1})                                    -> 0
    indice_de_equilibrio({-2, 2, 5})                                    -> 2
    indice_de_equilibrio({1, 2, 3})                                     -> -1
    indice_de_equilibrio({1, 0, 0, 0, 1})                               -> 1
    indice_de_equilibrio({0, 0, 0})                                     -> 0
    indice_de_equilibrio({5, 5, 5})                                     -> 1
    indice_de_equilibrio({-4, -4, -4})                                  -> 1
    indice_de_equilibrio({3, -1, 2, -2, 1, 3})                          -> 2
    indice_de_equilibrio({1'500'000'000, 1'500'000'000, 3'000'000'000,
                          1'500'000'000, 1'500'000'000})                 -> 2
    indice_de_equilibrio({-1'000'000'000'000, -1'000'000'000'000,
                          -1'000'000'000'000})                           -> 1

Restrições:
    0 <= cargas.size() <= 100_000
    -1'000'000'000'000 <= cargas[i] <= 1'000'000'000'000
    Os valores e as somas parciais podem ultrapassar os limites de int de
    32 bits; por isso o vetor recebido é de long long e as somas devem ser
    acumuladas em long long.
    O índice é baseado em 0 (a primeira posição é 0).
    Se mais de um bloco estiver em equilíbrio, devolva o de menor índice.
    Lista vazia devolve -1; lista com um único elemento devolve 0.
    A lista não está ordenada e pode conter valores repetidos, negativos e
    zeros.
    Não modifique o vetor recebido.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::partial_sum, std::accumulate, std::transform, std::copy_if,
    std::count_if, std::max_element, std::min_element, std::sort,
    std::stable_sort, std::unordered_map, std::unordered_set, std::map,
    std::set, <regex>, std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — usar soma acumulada (prefix sum) em vez de recalcular as
    somas de cada lado a cada posição, onde n = cargas.size().
    Espaço extra: O(1) — apenas acumuladores; não é preciso armazenar um
    vetor auxiliar de somas parciais.
*/

#include <vector>

int indice_de_equilibrio(const std::vector<long long>& cargas) {
    long long soma_total = 0;
    for (long long carga : cargas) {
        soma_total += carga;
    }

    long long soma_esquerda = 0;
    for (std::size_t i = 0; i < cargas.size(); ++i) {
        long long soma_direita = soma_total - soma_esquerda - cargas[i];
        if (soma_esquerda == soma_direita) {
            return static_cast<int>(i);
        }
        soma_esquerda += cargas[i];
    }

    return -1;
}
