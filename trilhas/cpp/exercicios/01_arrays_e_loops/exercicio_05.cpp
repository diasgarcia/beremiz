/*
Exercício 05 — O Catálogo da Biblioteca de Bagdá

Enunciado:
O bibliotecário de Bagdá registrou numa lista os códigos de catálogo das obras
expostas na estante principal, na ordem em que os volumes estão dispostos (os
códigos podem ser positivos, negativos ou zero). Um mesmo código pode
aparecer várias vezes, pois há exemplares repetidos da mesma obra. Um escriba
consulta um código e deseja saber onde a obra começa e onde termina na
estante: a posição da primeira ocorrência e a posição da última ocorrência do
código na lista (índices baseados em 0). Implemente a função
primeira_e_ultima_posicao(codigos, alvo), que devolve um std::pair<int, int>
no formato {primeira, ultima}. Se o alvo não aparecer na lista — inclusive
quando a lista estiver vazia —, devolva {-1, -1}, a sentinela combinada com o
escriba. A lista não está ordenada. Trate a lista recebida como somente
leitura (não modifique a entrada).

Exemplos:
    primeira_e_ultima_posicao({}, 7)                                      -> {-1, -1}
    primeira_e_ultima_posicao({42}, 42)                                   -> {0, 0}
    primeira_e_ultima_posicao({42}, 7)                                    -> {-1, -1}
    primeira_e_ultima_posicao({9, 3, 5, 1, 8}, 9)                         -> {0, 0}
    primeira_e_ultima_posicao({9, 3, 5, 1, 8}, 5)                         -> {2, 2}
    primeira_e_ultima_posicao({9, 3, 5, 1, 8}, 8)                         -> {4, 4}
    primeira_e_ultima_posicao({9, 3, 5, 1, 8}, 4)                         -> {-1, -1}
    primeira_e_ultima_posicao({6, 2, 6, 2, 6}, 6)                         -> {0, 4}
    primeira_e_ultima_posicao({6, 2, 6, 2, 6}, 2)                         -> {1, 3}
    primeira_e_ultima_posicao({-5, -2, -8, -1, -2}, -2)                   -> {1, 4}
    primeira_e_ultima_posicao({0, 0, 0}, 0)                               -> {0, 2}
    primeira_e_ultima_posicao({7, 7, 7, 7}, 8)                            -> {-1, -1}
    primeira_e_ultima_posicao({-3000000000, 1000000000000, -3000000000}, -3000000000) -> {0, 2}

Restrições:
    0 <= codigos.size() <= 100_000
    -1'000'000'000'000 <= codigos[i] <= 1'000'000'000'000
    -1'000'000'000'000 <= alvo <= 1'000'000'000'000
    Os códigos podem ultrapassar os limites de int de 32 bits; por isso o
    vetor recebido e o alvo são long long.
    As posições são índices baseados em 0 (0 é o primeiro elemento).
    O par devolvido é {primeira, ultima}, nessa ordem; quando o alvo não
    aparece (inclusive na lista vazia), devolva {-1, -1}.
    A lista não está ordenada e pode conter códigos repetidos.
    Não modifique o vetor recebido.
    Modo fundamentos: use laços manuais (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex>,
    std::binary_search, std::lower_bound, std::upper_bound,
    std::next_permutation, std::prev_permutation e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — tempo linear na quantidade de códigos; uma única passada
    pela lista já é suficiente (não varra a lista inteira uma vez para cada
    ocorrência do alvo).
    Espaço extra: O(1) — apenas as variáveis das posições primeira e última.
*/

#include <utility>
#include <vector>

std::pair<int, int> primeira_e_ultima_posicao(const std::vector<long long>& codigos, long long alvo) {
    int primeira = -1;
    int ultima = -1;

    for (std::size_t i = 0; i < codigos.size(); ++i) {
        if (codigos[i] == alvo) {
            int posicao = static_cast<int>(i);
            if (primeira == -1) {
                primeira = posicao;
            }
            ultima = posicao;
        }
    }

    return {primeira, ultima};
}
