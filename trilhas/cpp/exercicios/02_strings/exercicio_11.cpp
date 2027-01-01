/*
Exercício 11 — Find the Index of the First Occurrence in a String (LeetCode 28)

Enunciado:
Dadas duas strings haystack e needle, devolva o índice (base 0) da primeira
ocorrência de needle em haystack, ou -1 se needle não fizer parte de haystack.
Se needle for uma string vazia, devolva 0. Implemente a função
str_str(haystack, needle) usando busca manual por índices, sem recorrer a
std::string::find ou std::search. Trate ambas as strings como somente leitura
(não modifique as entradas).

Exemplos:
    str_str("sadbutsad", "sad")      -> 0
    str_str("leetcode", "leeto")     -> -1
    str_str("hello", "ll")           -> 2
    str_str("aaaaa", "bba")          -> -1
    str_str("abc", "")               -> 0
    str_str("", "a")                 -> -1
    str_str("mississippi", "issip")  -> 4

Restrições:
    0 <= haystack.size(), needle.size() <= 20_000
    Atenção ao underflow de std::size_t quando needle.size() > haystack.size().
    Comparação exata (maiúsculas e minúsculas são distintas).
    Não modifique as strings recebidas.
    Modo fundamentos: use laços manuais (for/while). Proibido std::search,
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex> e
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * m) no pior caso, onde n = haystack.size() e m = needle.size().
    Espaço extra: O(1) — apenas índices de posição.
*/

#include <cstddef>
#include <string>

int str_str(const std::string& haystack, const std::string& needle) {
    if (needle.empty()) {
        return 0;
    }
    if (needle.size() > haystack.size()) {
        return -1;
    }

    const std::size_t limite = haystack.size() - needle.size();
    for (std::size_t i = 0; i <= limite; ++i) {
        std::size_t j = 0;
        while (j < needle.size() && haystack[i + j] == needle[j]) {
            ++j;
        }
        if (j == needle.size()) {
            return static_cast<int>(i);
        }
    }

    return -1;
}
