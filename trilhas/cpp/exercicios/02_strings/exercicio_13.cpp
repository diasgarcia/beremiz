/*
Exercício 13 — Valid Palindrome (LeetCode 125)

Enunciado:
Uma frase é um palíndromo válido se, após converter todas as letras maiúsculas
em minúsculas e remover todos os caracteres não alfanuméricos, ela puder ser
lida da mesma forma da esquerda para a direita e da direita para a esquerda.
Caracteres alfanuméricos incluem letras ASCII ('a'..'z', 'A'..'Z') e dígitos
('0'..'9'). Implemente a função is_palindrome(s), que devolve true se s for um
palíndromo válido e false caso contrário, em espaço extra O(1) usando dois
ponteiros sem construir uma cópia filtrada. Uma string vazia ou contendo
apenas espaços/pontuação é considerada palíndromo (true). Trate s como somente
leitura (não modifique a entrada).

Exemplos:
    is_palindrome("")                                 -> true
    is_palindrome(" ")                                -> true
    is_palindrome("A man, a plan, a canal: Panama")   -> true
    is_palindrome("race a car")                       -> false
    is_palindrome("0P")                               -> false
    is_palindrome("1a2b2a1")                          -> true
    is_palindrome(".,!?")                             -> true

Restrições:
    0 <= s.size() <= 200_000
    s consiste apenas de caracteres ASCII imprimíveis.
    Dígitos ('0'..'9') fazem parte dos caracteres alfanuméricos.
    Atenção ao underflow de std::size_t nos ponteiros.
    Não modifique a string recebida.
    Modo fundamentos: use dois índices e laço manual (for/while). Proibido
    <regex>, std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n) — cada caractere é visitado no máximo uma vez.
    Espaço extra: O(1) — apenas dois índices de posição.
*/

#include <cstddef>
#include <string>

namespace {

bool eh_alfanumerico(char c) {
    const bool minuscula = (c >= 'a' && c <= 'z');
    const bool maiuscula = (c >= 'A' && c <= 'Z');
    const bool digito = (c >= '0' && c <= '9');
    return minuscula || maiuscula || digito;
}

char para_minusculo(char c) {
    if (c >= 'A' && c <= 'Z') {
        return static_cast<char>(c - 'A' + 'a');
    }
    return c;
}

}  // namespace

bool is_palindrome(const std::string& s) {
    std::size_t esq = 0;
    std::size_t dir = s.size();

    while (esq < dir) {
        if (!eh_alfanumerico(s[esq])) {
            ++esq;
        } else if (!eh_alfanumerico(s[dir - 1])) {
            --dir;
        } else {
            if (para_minusculo(s[esq]) != para_minusculo(s[dir - 1])) {
                return false;
            }
            ++esq;
            --dir;
        }
    }

    return true;
}
