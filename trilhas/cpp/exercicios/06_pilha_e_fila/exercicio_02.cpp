/*
Exercício 02 — Remover Duplicatas Adjacentes em Cascata

Enunciado:
Dada uma string texto, uma remoção de duplicata consiste em escolher duas
letras adjacentes e iguais e removê-las. Essa operação é repetida até que não
existam mais pares adjacentes iguais (remoções podem aproximar novas letras
iguais em cascata). Implemente a função remover_duplicatas_adjacentes(texto),
que devolve a string final após todas as remoções possíveis.

Exemplos:
    remover_duplicatas_adjacentes("abbaca")  -> "ca"
    remover_duplicatas_adjacentes("azxxzy")  -> "ay"
    remover_duplicatas_adjacentes("abba")    -> ""
    remover_duplicatas_adjacentes("aaa")     -> "a"
    remover_duplicatas_adjacentes("abcdef")  -> "abcdef"
    remover_duplicatas_adjacentes("")        -> ""

Restrições:
    0 <= texto.size() <= 100_000
    Não modifique a string recebida.
    Modo fundamentos: use pilha LIFO em uma única passada O(n), sem bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n), onde n = texto.size().
    Espaço extra: O(n) para a pilha de saída.
*/

#include <string>

std::string remover_duplicatas_adjacentes(const std::string& texto) {
    std::string pilha;
    pilha.reserve(texto.size());

    for (char c : texto) {
        if (!pilha.empty() && pilha.back() == c) {
            pilha.pop_back();
        } else {
            pilha.push_back(c);
        }
    }

    return pilha;
}
