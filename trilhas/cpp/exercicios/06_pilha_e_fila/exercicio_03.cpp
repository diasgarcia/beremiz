/*
Exercício 03 — Valid Parentheses (LeetCode 20)

Enunciado:
Dada uma string expressao contendo apenas os caracteres '(', ')', '{', '}',
'[' e ']', implemente a função parenteses_validos(expressao), que devolve true
se e somente se a sequência for válida:
1. Toda abertura deve ser fechada pelo mesmo tipo de delimitador.
2. As aberturas devem ser fechadas na ordem correta (LIFO).
3. Todo fechamento deve corresponder a uma abertura pendente e não pode sobrar
   nenhuma abertura sem fechar ao final.
Uma string vazia é considerada válida (devolve true).

Exemplos:
    parenteses_validos("()")       -> true
    parenteses_validos("()[]{}")   -> true
    parenteses_validos("{[()]}")   -> true
    parenteses_validos("(]")       -> false
    parenteses_validos("([)]")     -> false
    parenteses_validos(")")        -> false
    parenteses_validos("(((")      -> false
    parenteses_validos("")         -> true

Restrições:
    0 <= expressao.size() <= 100_000
    expressao contém apenas '(', ')', '{', '}', '[' e ']'.
    Não modifique a string recebida.
    Modo fundamentos: use pilha LIFO em O(n), verificando pilha vazia antes de
    consultar o topo e checando se a pilha terminou vazia.

Complexidade esperada:
    Tempo: O(n), onde n = expressao.size().
    Espaço extra: O(n).
*/

#include <string>
#include <vector>

namespace {

char fechamento_esperado(char abertura) {
    switch (abertura) {
        case '(': return ')';
        case '[': return ']';
        case '{': return '}';
        default: return '\0';
    }
}

}  // namespace

bool parenteses_validos(const std::string& expressao) {
    std::vector<char> esperados;
    esperados.reserve(expressao.size());

    for (char c : expressao) {
        const char fechamento = fechamento_esperado(c);
        if (fechamento != '\0') {
            esperados.push_back(fechamento);
        } else {
            if (esperados.empty() || esperados.back() != c) {
                return false;
            }
            esperados.pop_back();
        }
    }

    return esperados.empty();
}
