/*
Exercício 01 — O Espelho do Palácio

Enunciado:
Uma inscrição gravada em um arco de pedra é considerada um palíndromo
alfanumérico se, ignorando todos os caracteres que não são letras ASCII nem
dígitos e tratando maiúsculas e minúsculas como equivalentes, ela puder ser
lida da mesma forma da esquerda para a direita e da direita para a esquerda.
Implemente a função eh_palindromo_alfanumerico(texto), devolvendo true em caso
positivo e false caso contrário. Strings vazias ou sem caracteres
alfanuméricos são consideradas palíndromos (devolvem true). Não modifique a
string recebida e não crie uma cópia filtrada da string.

Exemplos:
    eh_palindromo_alfanumerico("A man, a plan, a canal: Panama") -> true
    eh_palindromo_alfanumerico("race a car")                     -> false
    eh_palindromo_alfanumerico(" ")                              -> true
    eh_palindromo_alfanumerico("")                               -> true
    eh_palindromo_alfanumerico("0P")                             -> false
    eh_palindromo_alfanumerico("12a21")                          -> true

Restrições:
    0 <= texto.size() <= 100_000
    Considere apenas caracteres ASCII alfanuméricos ('a'..'z', 'A'..'Z',
    '0'..'9').
    Use dois ponteiros convergentes das extremidades (esq e dir) com O(1) de
    espaço extra, evitando underflow de std::size_t ao decrementar dir.
    Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = texto.size().
    Espaço extra: O(1).
*/

#include <string>

bool eh_alfanumerico(char c) {
    const bool minuscula = (c >= 'a' && c <= 'z');
    const bool maiuscula = (c >= 'A' && c <= 'Z');
    const bool digito = (c >= '0' && c <= '9');
    return minuscula || maiuscula || digito;
}

char para_minuscula(char c) {
    if (c >= 'A' && c <= 'Z') {
        return static_cast<char>(c - 'A' + 'a');
    }
    return c;
}

bool eh_palindromo_alfanumerico(const std::string& texto) {
    int esq = 0;
    int dir = static_cast<int>(texto.size()) - 1;

    while (esq < dir) {
        while (esq < dir && !eh_alfanumerico(texto[static_cast<std::size_t>(esq)])) {
            ++esq;
        }
        while (esq < dir && !eh_alfanumerico(texto[static_cast<std::size_t>(dir)])) {
            --dir;
        }
        if (para_minuscula(texto[static_cast<std::size_t>(esq)]) !=
            para_minuscula(texto[static_cast<std::size_t>(dir)])) {
            return false;
        }
        ++esq;
        --dir;
    }

    return true;
}
