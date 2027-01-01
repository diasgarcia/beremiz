/*
Exercício 05 — O Contador de Versos

Enunciado:
Um poeta persa anota seus versos em rolos de texto onde as palavras podem
estar separadas por um ou mais caracteres de espaço em branco (' ', '\t',
'\n'), inclusive com espaços extras no início e no fim da linha. Uma palavra
é definida como qualquer sequência maximal de caracteres que não sejam espaço
em branco. Implemente a função contar_palavras(texto), que devolve a
quantidade de palavras em texto usando uma máquina de estados (dentro ou fora
de uma palavra). Para uma string vazia ou composta apenas por espaços, devolva
0. Trate texto como somente leitura (não modifique a entrada).

Exemplos:
    contar_palavras("")                          -> 0
    contar_palavras("     ")                     -> 0
    contar_palavras("Bagda")                     -> 1
    contar_palavras("  ola   mundo  ")           -> 2
    contar_palavras("um\tdois\ntres")            -> 3
    contar_palavras("a, b! c?")                  -> 3
    contar_palavras("\t \n  ")                   -> 0

Restrições:
    0 <= texto.size() <= 100_000
    Considere como separadores apenas ' ', '\t' e '\n'.
    Qualquer outro caractere (incluindo pontuação e dígitos) faz parte de uma
    palavra.
    Não modifique a string recebida.
    Modo fundamentos: use máquina de estados em laço manual (for/while).
    Proibido std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex> e
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada por texto.
    Espaço extra: O(1) — apenas contador e estado booleano.
*/

#include <string>

namespace {

bool eh_espaco_branco(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

}  // namespace

int contar_palavras(const std::string& texto) {
    int total = 0;
    bool dentro_palavra = false;

    for (char c : texto) {
        if (eh_espaco_branco(c)) {
            dentro_palavra = false;
        } else if (!dentro_palavra) {
            ++total;
            dentro_palavra = true;
        }
    }

    return total;
}
