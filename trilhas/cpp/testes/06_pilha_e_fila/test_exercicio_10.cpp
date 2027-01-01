#include <cstddef>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/06_pilha_e_fila/exercicio_10.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/06_pilha_e_fila/exercicio_10.cpp",
        5,
        {"enfileirar", "desenfileirar", "frente", "vazia", "transferir_se_necessario"},
        "fundamentos"
    );

    {
        FilaComDuasPilhas fila;
        beremiz::resultado("fila inicia vazia", true, fila.vazia());
        beremiz::resultado("frente em fila vazia devolve 0", 0, fila.frente());
        beremiz::resultado("desenfileirar em fila vazia devolve 0", 0, fila.desenfileirar());
        beremiz::resultado("tamanho inicial zero", static_cast<std::size_t>(0), fila.tamanho());
    }

    {
        FilaComDuasPilhas fila;
        fila.enfileirar(10);
        fila.enfileirar(20);
        fila.enfileirar(30);
        beremiz::resultado("frente preserva ordem fifo", 10, fila.frente());
        beremiz::resultado("primeiro desenfileirado", 10, fila.desenfileirar());
        beremiz::resultado("segundo desenfileirado", 20, fila.desenfileirar());
        beremiz::resultado("terceiro desenfileirado", 30, fila.desenfileirar());
        beremiz::resultado("fila vazia apos esgotar", true, fila.vazia());
    }

    {
        FilaComDuasPilhas fila;
        fila.enfileirar(1);
        fila.enfileirar(2);
        const int primeiro = fila.desenfileirar();
        fila.enfileirar(3);
        fila.enfileirar(4);
        std::vector<int> saida = {primeiro};
        while (!fila.vazia()) {
            saida.push_back(fila.desenfileirar());
        }
        beremiz::resultado("operacoes intercaladas preservam ordem fifo",
                           std::vector<int>{1, 2, 3, 4}, saida);
    }

    {
        FilaComDuasPilhas fila;
        fila.enfileirar(-5);
        fila.enfileirar(0);
        fila.desenfileirar();
        fila.desenfileirar();
        fila.enfileirar(99);
        beremiz::resultado("reutilizacao apos esvaziar completamente", 99, fila.frente());
        beremiz::resultado("tamanho apos reutilizacao", static_cast<std::size_t>(1), fila.tamanho());
    }

    beremiz::escala("n=4000 operacoes", 4000, []() {
        FilaComDuasPilhas fila;
        long long soma = 0;
        for (int i = 0; i < 4000; ++i) {
            fila.enfileirar(i);
            if (i % 2 == 1) {
                soma += fila.desenfileirar();
            }
        }
        while (!fila.vazia()) {
            soma += fila.desenfileirar();
        }
        return soma;
    });
    beremiz::escala("n=40000 operacoes", 40000, []() {
        FilaComDuasPilhas fila;
        long long soma = 0;
        for (int i = 0; i < 40000; ++i) {
            fila.enfileirar(i);
            if (i % 2 == 1) {
                soma += fila.desenfileirar();
            }
        }
        while (!fila.vazia()) {
            soma += fila.desenfileirar();
        }
        return soma;
    });

    beremiz::finalizar();
    return 0;
}
