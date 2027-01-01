/*
Exercício 07 — O Observatório de Maraghê

Enunciado:
Todas as noites, o astrônomo de Maraghê anota numa lista o código inteiro de
brilho observado para uma mesma estrela, na ordem cronológica das noites (os
códigos podem ser positivos, negativos ou zero, e um mesmo código pode
aparecer em várias noites). Quando o código de uma noite é diferente do código
da noite anterior, o astrônomo diz que houve uma "mudança de registro" entre
essas duas noites vizinhas: o par de noites consecutivas (anterior, atual)
conta uma mudança se os dois códigos forem diferentes, e não conta se forem
iguais. Implemente a função contar_mudancas(registros), que devolve quantas
mudanças de registro ocorreram ao longo de toda a lista. Se a lista tiver menos
de duas noites (vazia ou com um único elemento), não existe par de vizinhos e a
resposta é 0. Trate a lista recebida como somente leitura (não modifique a
entrada).

Exemplos:
    contar_mudancas({})                                             -> 0
    contar_mudancas({42})                                           -> 0
    contar_mudancas({7, 7})                                         -> 0
    contar_mudancas({7, -7})                                        -> 1
    contar_mudancas({7, 7, 7, 7})                                   -> 0
    contar_mudancas({1, 2, 3, 4, 5})                                -> 4
    contar_mudancas({4, 4, 9, 4, 4})                                -> 2
    contar_mudancas({1, 2, 1, 2, 1, 2})                             -> 5
    contar_mudancas({-5, -2, -8, -1, -1})                           -> 3
    contar_mudancas({0, 0, 0, 0})                                   -> 0
    contar_mudancas({0, 1, 0, -1, 0})                               -> 4
    contar_mudancas({2000000000000, -2000000000000, 2000000000000}) -> 2

Restrições:
    0 <= registros.size() <= 100_000
    -1'000'000'000'000 <= registros[i] <= 1'000'000'000'000
    Os códigos podem ultrapassar os limites de int de 32 bits; por isso o
    vetor recebido é de long long.
    Uma mudança corresponde a um par de posições vizinhas (i - 1, i), com
    1 <= i < registros.size(), cujos valores diferem; lista vazia ou com um
    único elemento devolve 0.
    A lista não está ordenada e pode conter códigos repetidos.
    Não modifique o vetor recebido.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::adjacent_find, std::accumulate, std::transform, std::copy_if,
    std::count_if, std::max_element, std::min_element, std::sort,
    std::stable_sort, std::unordered_map, std::unordered_set, std::map,
    std::set, <regex>, std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista, comparando cada registro ao
    seu vizinho anterior, onde n = registros.size().
    Espaço extra: O(1) — apenas o contador de mudanças.
*/

#include <vector>

int contar_mudancas(const std::vector<long long>& registros) {
    int mudancas = 0;

    for (std::size_t i = 1; i < registros.size(); ++i) {
        if (registros[i] != registros[i - 1]) {
            ++mudancas;
        }
    }

    return mudancas;
}
