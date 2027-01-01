#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/04_dois_ponteiros/exercicio_08.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& nums,
               int alvo,
               const std::vector<std::vector<int>>& esperado) {
    const auto obtido = pares_unicos_soma(nums, alvo);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/04_dois_ponteiros/exercicio_08.cpp",
        10,
        {"pares_unicos_soma"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0, {});
    verificar("unico elemento", {3}, 6, {});
    verificar("dois elementos iguais", {3, 3}, 6, {{3, 3}});
    verificar("todos iguais gera um unico par", {2, 2, 2, 2}, 4, {{2, 2}});
    verificar("multiplos pares com duplicados",
              {1, 1, 2, 2, 3, 4, 4, 5}, 6, {{1, 5}, {2, 4}});
    verificar("duplicados no inicio e fim com negativos",
              {-3, -3, 0, 3, 3}, 0, {{-3, 3}});
    verificar("zeros multiplos com alvo zero",
              {-2, 0, 0, 0, 2}, 0, {{-2, 2}, {0, 0}});
    verificar("todos negativos", {-5, -4, -3, -2, -1}, -6, {{-5, -1}, {-4, -2}});
    verificar("sem solucao", {1, 2, 3, 4}, 10, {});
    verificar("tres pares distintos sem repeticao",
              {0, 1, 2, 3, 4, 5}, 5, {{0, 5}, {1, 4}, {2, 3}});

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = i / 2;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = i / 2;
    }
    beremiz::escala("n=2000", 2000, [&]() { return pares_unicos_soma(pequeno, 999); });
    beremiz::escala("n=20000", 20000, [&]() { return pares_unicos_soma(grande, 9999); });

    beremiz::finalizar();
    return 0;
}
