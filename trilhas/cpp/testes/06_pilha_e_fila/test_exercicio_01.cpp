#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/06_pilha_e_fila/exercicio_01.cpp"

namespace {

void verificar(const std::string& caso, const std::string& digitado,
               const std::string& esperado) {
    const std::string obtido = aplicar_backspaces(digitado);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/06_pilha_e_fila/exercicio_01.cpp",
        5,
        {"aplicar_backspaces"},
        "fundamentos"
    );

    verificar("entrada vazia", "", "");
    verificar("apenas um backspace em pilha vazia", "#", "");
    verificar("varios backspaces em pilha vazia", "#####", "");
    verificar("sem nenhum backspace", "beremiz", "beremiz");
    verificar("backspace simples no meio", "ab#c", "ac");
    verificar("apaga tudo", "ab##", "");
    verificar("excesso de backspaces antes de novo texto", "a##c", "c");
    verificar("backspaces no inicio e no fim", "##abc##", "a");
    verificar("alternando letras e backspaces", "a#b#c#d", "d");
    verificar("sequencia longa mantendo prefixo", "algoritmo###tmos", "algoritmos");

    std::string pequeno(4000, 'a');
    std::string grande(40000, 'a');
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = (i % 3 == 2) ? '#' : 'x';
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = (i % 3 == 2) ? '#' : 'x';
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return aplicar_backspaces(pequeno).size();
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return aplicar_backspaces(grande).size();
    });

    beremiz::finalizar();
    return 0;
}
