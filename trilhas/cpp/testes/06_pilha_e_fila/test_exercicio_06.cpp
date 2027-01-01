#include <limits>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/06_pilha_e_fila/exercicio_06.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/06_pilha_e_fila/exercicio_06.cpp",
        5,
        {"push", "pop", "top", "get_min"},
        "fundamentos"
    );

    {
        MinStack pilha;
        beremiz::resultado("pilha inicia vazia", true, pilha.empty());
        pilha.pop();
        beremiz::resultado("pop em pilha vazia nao falha e mantem vazia",
                           true, pilha.empty());
        beremiz::resultado("top em pilha vazia devolve 0", 0, pilha.top());
        beremiz::resultado("get_min em pilha vazia devolve 0", 0, pilha.get_min());
    }

    {
        MinStack pilha;
        pilha.push(-2);
        pilha.push(0);
        pilha.push(-3);
        beremiz::resultado("exemplo classico minimo inicial", -3, pilha.get_min());
        pilha.pop();
        beremiz::resultado("exemplo classico topo apos pop", 0, pilha.top());
        beremiz::resultado("exemplo classico minimo restaurado", -2, pilha.get_min());
    }

    {
        MinStack pilha;
        pilha.push(2);
        pilha.push(5);
        pilha.push(2);
        pilha.push(1);
        pilha.pop();
        beremiz::resultado("duplicados no minimo apos remover menor", 2, pilha.get_min());
        pilha.pop();
        beremiz::resultado("duplicados no minimo preserva segundo 2", 2, pilha.get_min());
    }

    {
        MinStack pilha;
        pilha.push(1);
        pilha.push(2);
        pilha.push(3);
        pilha.push(4);
        pilha.pop();
        beremiz::resultado("sequencia estritamente crescente mantem minimo 1",
                           1, pilha.get_min());
    }

    {
        MinStack pilha;
        pilha.push(10);
        pilha.push(7);
        pilha.push(3);
        pilha.pop();
        beremiz::resultado("sequencia decrescente restaura minimo intermediario",
                           7, pilha.get_min());
        pilha.pop();
        beremiz::resultado("sequencia decrescente restaura primeiro elemento",
                           10, pilha.get_min());
    }

    {
        MinStack pilha;
        const int menor = std::numeric_limits<int>::min();
        const int maior = std::numeric_limits<int>::max();
        pilha.push(maior);
        pilha.push(menor);
        beremiz::resultado("extremos int min e max", menor, pilha.get_min());
        pilha.pop();
        beremiz::resultado("restaura int max apos pop de int min", maior, pilha.get_min());
        pilha.pop();
        pilha.push(42);
        beremiz::resultado("reutilizacao apos esvaziar completamente", 42, pilha.get_min());
    }

    beremiz::escala("n=4000 operacoes", 4000, []() {
        MinStack pilha;
        long long acc = 0;
        for (int i = 0; i < 4000; ++i) {
            pilha.push(4000 - i);
            acc += pilha.get_min();
        }
        for (int i = 0; i < 4000; ++i) {
            pilha.pop();
        }
        return acc;
    });
    beremiz::escala("n=40000 operacoes", 40000, []() {
        MinStack pilha;
        long long acc = 0;
        for (int i = 0; i < 40000; ++i) {
            pilha.push(40000 - i);
            acc += pilha.get_min();
        }
        for (int i = 0; i < 40000; ++i) {
            pilha.pop();
        }
        return acc;
    });

    beremiz::finalizar();
    return 0;
}
