#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/06_pilha_e_fila/exercicio_07.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<int>& valores,
               const std::vector<int>& esperado) {
    const std::vector<int> obtido = proximo_maior_a_direita(valores);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/06_pilha_e_fila/exercicio_07.cpp",
        5,
        {"proximo_maior_a_direita"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, {});
    verificar("unico elemento", {7}, {-1});
    verificar("estritamente crescente", {1, 2, 3, 4}, {2, 3, 4, -1});
    verificar("estritamente decrescente", {4, 3, 2, 1}, {-1, -1, -1, -1});
    verificar("todos iguais", {5, 5, 5, 5}, {-1, -1, -1, -1});
    verificar("caso misto classico", {2, 1, 2, 4, 3}, {4, 2, 4, -1, -1});
    verificar("pico no final resolve todos anteriores", {3, 2, 1, 10}, {10, 10, 10, -1});
    verificar("valores com zero", {0, 0, 1, 0, 2}, {1, 1, 2, 2, -1});
    verificar("multiplos vales e picos", {6, 8, 0, 1, 3}, {8, -1, 1, 3, -1});
    verificar("duplicados seguidos de maior", {3, 3, 3, 9}, {9, 9, 9, -1});

    std::vector<int> pequeno(4000);
    std::vector<int> grande(40000);
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = (4000 - i) % 500;
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = (40000 - i) % 500;
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return proximo_maior_a_direita(pequeno).front();
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return proximo_maior_a_direita(grande).front();
    });

    beremiz::finalizar();
    return 0;
}
