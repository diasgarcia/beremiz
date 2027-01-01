/*
Exercício 06 — Min Stack (LeetCode 155)

Enunciado:
Projete uma classe MinStack que suporte as operações usuais de pilha e ainda
devolva o menor elemento presente na pilha, todas em tempo constante O(1):
- push(valor): empilha o inteiro valor no topo da pilha.
- pop(): remove o elemento do topo (se a pilha estiver vazia, não faz nada).
- top(): devolve o elemento do topo (ou 0 se a pilha estiver vazia).
- get_min(): devolve o menor elemento atualmente na pilha (ou 0 se vazia).
- empty(): devolve true se a pilha não contém elementos.

Exemplos:
    MinStack pilha;
    pilha.push(-2);
    pilha.push(0);
    pilha.push(-3);
    pilha.get_min() -> -3
    pilha.pop();
    pilha.top()     -> 0
    pilha.get_min() -> -2

Restrições:
    Até 100_000 operações por instância.
    -2'147'483'648 <= valor <= 2'147'483'647
    Valores duplicados podem aparecer inclusive no mínimo atual.
    Operações pop(), top() e get_min() em pilha vazia não devem causar erro.
    Modo fundamentos: use pilha auxiliar sincronizada para manter o mínimo em
    O(1), sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(1) para push, pop, top, get_min e empty.
    Espaço extra: O(n), onde n é a quantidade de elementos empilhados.
*/

#include <vector>

class MinStack {
public:
    void push(int valor) {
        valores_.push_back(valor);
        if (minimos_.empty() || valor <= minimos_.back()) {
            minimos_.push_back(valor);
        }
    }

    void pop() {
        if (valores_.empty()) {
            return;
        }
        if (valores_.back() == minimos_.back()) {
            minimos_.pop_back();
        }
        valores_.pop_back();
    }

    int top() const {
        if (valores_.empty()) {
            return 0;
        }
        return valores_.back();
    }

    int get_min() const {
        if (minimos_.empty()) {
            return 0;
        }
        return minimos_.back();
    }

    bool empty() const {
        return valores_.empty();
    }

private:
    std::vector<int> valores_;
    std::vector<int> minimos_;
};
