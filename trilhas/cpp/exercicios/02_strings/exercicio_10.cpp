/*
Exercício 10 — Reverse String (LeetCode 344)

Enunciado:
Escreva uma função que inverte uma string representada como um vetor de
caracteres std::vector<char>. Você deve fazer isso modificando o vetor de
entrada no próprio lugar (in-place) com O(1) de memória extra. Implemente a
função reverse_string(s). Se o vetor estiver vazio ou tiver apenas um
caractere, ele permanece inalterado.

Exemplos:
    reverse_string({})                               -> {}
    reverse_string({'a'})                            -> {'a'}
    reverse_string({'h', 'e', 'l', 'l', 'o'})        -> {'o', 'l', 'l', 'e', 'h'}
    reverse_string({'H', 'a', 'n', 'n', 'a', 'h'})   -> {'h', 'a', 'n', 'n', 'a', 'H'}
    reverse_string({'a', ' ', 'b', '!'})             -> {'!', 'b', ' ', 'a'}

Restrições:
    0 <= s.size() <= 100_000
    s[i] é um caractere ASCII imprimível.
    A inversão deve ocorrer in-place, usando O(1) de espaço extra (não aloque
    um vetor auxiliar do tamanho da entrada).
    Atenção ao underflow de std::size_t quando s for vazio.
    Modo fundamentos: use dois índices e troca manual em laço (for/while).
    Proibido std::reverse, std::accumulate, std::transform, std::copy_if,
    std::count_if, std::max_element, std::min_element, std::sort,
    std::stable_sort, std::unordered_map, std::unordered_set, std::map,
    std::set, <regex> e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — n / 2 trocas de extremidades.
    Espaço extra: O(1) — apenas dois índices e uma variável temporária.
*/

#include <cstddef>
#include <utility>
#include <vector>

void reverse_string(std::vector<char>& s) {
    std::size_t esq = 0;
    std::size_t dir = s.size();

    while (esq < dir) {
        std::swap(s[esq], s[dir - 1]);
        ++esq;
        --dir;
    }
}
