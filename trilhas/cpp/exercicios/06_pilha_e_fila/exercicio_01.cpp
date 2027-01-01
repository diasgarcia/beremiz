/*
Exercício 01 — Simulador de Tecla Backspace

Enunciado:
Dada uma string digitado representando uma sequência de teclas pressionadas,
onde o caractere '#' representa a tecla Backspace (apagar o último caractere
inserido, se houver algum), implemente a função aplicar_backspaces(digitado),
que devolve o texto resultante após processar todas as teclas. Pressionar '#'
quando o texto atual está vazio não gera erro e simplesmente mantém o texto
vazio.

Exemplos:
    aplicar_backspaces("ab#c")     -> "ac"
    aplicar_backspaces("ab##")     -> ""
    aplicar_backspaces("a##c")     -> "c"
    aplicar_backspaces("###")      -> ""
    aplicar_backspaces("beremiz")  -> "beremiz"
    aplicar_backspaces("")         -> ""

Restrições:
    0 <= digitado.size() <= 100_000
    Não modifique a string recebida.
    Modo fundamentos: use política LIFO de pilha (verificando pilha vazia antes
    de remover o topo) em O(n), sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = digitado.size().
    Espaço extra: O(n) para construir o texto resultante.
*/

#include <string>

std::string aplicar_backspaces(const std::string& digitado) {
    std::string pilha;
    pilha.reserve(digitado.size());

    for (char c : digitado) {
        if (c == '#') {
            if (!pilha.empty()) {
                pilha.pop_back();
            }
        } else {
            pilha.push_back(c);
        }
    }

    return pilha;
}
