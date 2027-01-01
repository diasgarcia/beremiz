/*
Exercício 03 — O Espelho de Damasco

Enunciado:
Nas inscrições simétricas de Damasco, um texto é considerado um palíndromo
exato quando sua leitura da esquerda para a direita produz exatamente os mesmos
caracteres que sua leitura da direita para a esquerda, levando em conta
maiúsculas, minúsculas, espaços e pontuação. Implemente a função
eh_palindromo_exato(texto), que devolve true se texto for um palíndromo exato
e false caso contrário. Uma string vazia ou com apenas um caractere é sempre
palíndromo. Resolva comparando as extremidades sem alocar uma string invertida.
Trate texto como somente leitura (não modifique a entrada).

Exemplos:
    eh_palindromo_exato("")          -> true
    eh_palindromo_exato("a")         -> true
    eh_palindromo_exato("arara")     -> true
    eh_palindromo_exato("abba")      -> true
    eh_palindromo_exato("Abba")      -> false
    eh_palindromo_exato("abc")       -> false
    eh_palindromo_exato("   ")       -> true
    eh_palindromo_exato("a b a")     -> true
    eh_palindromo_exato("a  ba")     -> false

Restrições:
    0 <= texto.size() <= 100_000
    Comparação exata caractere a caractere (case-sensitive).
    Atenção ao underflow de std::size_t quando texto for vazio.
    Não modifique a string recebida.
    Modo fundamentos: use dois índices em laço manual (for/while). Proibido
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex> e
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — no máximo n / 2 comparações entre as extremidades.
    Espaço extra: O(1) — apenas dois índices de posição.
*/

#include <cstddef>
#include <string>

bool eh_palindromo_exato(const std::string& texto) {
    std::size_t esq = 0;
    std::size_t dir = texto.size();

    while (esq < dir) {
        if (texto[esq] != texto[dir - 1]) {
            return false;
        }
        ++esq;
        --dir;
    }

    return true;
}
