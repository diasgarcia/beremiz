/*
Exercício 05 — Evaluate Reverse Polish Notation (LeetCode 150)

Enunciado:
Dada uma lista de strings tokens representando uma expressão aritmética válida
em Notação Polonesa Reversa (pós-fixa), implemente a função
avaliar_rpn(tokens), que devolve o resultado inteiro (long long) da expressão.
Os operadores válidos são "+", "-", "*" e "/".
A divisão entre dois inteiros trunca em direção a zero (comportamento padrão
do operador '/' em C++). Se o vetor de tokens estiver vazio, devolva 0.

Exemplos:
    avaliar_rpn({"2", "1", "+", "3", "*"})                                -> 9
    avaliar_rpn({"4", "13", "5", "/", "+"})                               -> 6
    avaliar_rpn({"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17",
                 "+", "5", "+"})                                          -> 22
    avaliar_rpn({"-7", "2", "/"})                                         -> -3
    avaliar_rpn({"42"})                                                   -> 42
    avaliar_rpn({})                                                       -> 0

Restrições:
    0 <= tokens.size() <= 100_000
    A expressão fornecida é válida e não realiza divisão por zero.
    Os valores intermediários cabem em long long (64 bits com sinal).
    Não modifique o vetor de entrada.
    Modo fundamentos: use pilha de operandos em O(n), preservando a ordem
    esquerda/direita nos operadores '-' e '/', sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = tokens.size().
    Espaço extra: O(n).
*/

#include <string>
#include <vector>

namespace {

bool eh_operador(const std::string& token) {
    return token.size() == 1 &&
           (token[0] == '+' || token[0] == '-' ||
            token[0] == '*' || token[0] == '/');
}

long long aplicar_operacao(char op, long long esquerda, long long direita) {
    switch (op) {
        case '+': return esquerda + direita;
        case '-': return esquerda - direita;
        case '*': return esquerda * direita;
        default: return esquerda / direita;
    }
}

}  // namespace

long long avaliar_rpn(const std::vector<std::string>& tokens) {
    if (tokens.empty()) {
        return 0;
    }

    std::vector<long long> pilha;
    pilha.reserve(tokens.size());

    for (const std::string& token : tokens) {
        if (eh_operador(token)) {
            const long long direita = pilha.back();
            pilha.pop_back();
            const long long esquerda = pilha.back();
            pilha.pop_back();
            pilha.push_back(aplicar_operacao(token[0], esquerda, direita));
        } else {
            pilha.push_back(std::stoll(token));
        }
    }

    return pilha.empty() ? 0 : pilha.back();
}
