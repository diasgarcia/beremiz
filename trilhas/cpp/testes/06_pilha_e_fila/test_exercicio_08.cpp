#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/06_pilha_e_fila/exercicio_08.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<int>& temperaturas,
               const std::vector<int>& esperado) {
    const std::vector<int> obtido = temperaturas_diarias(temperaturas);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/06_pilha_e_fila/exercicio_08.cpp",
        5,
        {"temperaturas_diarias"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, {});
    verificar("unico dia", {30}, {0});
    verificar("exemplo classico leetcode 739",
              {73, 74, 75, 71, 69, 72, 76, 73},
              {1, 1, 4, 2, 1, 1, 0, 0});
    verificar("estritamente crescente", {30, 40, 50, 60}, {1, 1, 1, 0});
    verificar("estritamente decrescente", {90, 80, 70, 60}, {0, 0, 0, 0});
    verificar("todas temperaturas iguais", {50, 50, 50, 50}, {0, 0, 0, 0});
    verificar("temperaturas negativas", {-10, -15, -5, -8, 0}, {2, 1, 2, 1, 0});
    verificar("dia mais quente apenas no final", {55, 50, 45, 40, 80}, {4, 3, 2, 1, 0});
    verificar("duplicados antes de dia mais quente", {70, 70, 70, 75}, {3, 2, 1, 0});
    verificar("oscilacao curta", {60, 70, 60, 70, 60}, {1, 0, 1, 0, 0});

    std::vector<int> pequeno(4000);
    std::vector<int> grande(40000);
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = 100 - (i % 60);
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = 100 - (i % 60);
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return temperaturas_diarias(pequeno).front();
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return temperaturas_diarias(grande).front();
    });

    beremiz::finalizar();
    return 0;
}
