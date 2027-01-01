#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/04_dois_ponteiros/exercicio_10.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& nums,
               const std::vector<std::vector<int>>& esperado) {
    const auto obtido = tres_somas_zero(nums);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/04_dois_ponteiros/exercicio_10.cpp",
        10,
        {"buscar_pares_para_fixo", "tres_somas_zero"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, {});
    verificar("menos de tres elementos", {0, 0}, {});
    verificar("exemplo classico leetcode",
              {-1, 0, 1, 2, -1, -4}, {{-1, -1, 2}, {-1, 0, 1}});
    verificar("sem solucao", {0, 1, 1}, {});
    verificar("tres zeros", {0, 0, 0}, {{0, 0, 0}});
    verificar("quatro zeros sem duplicar tripla", {0, 0, 0, 0}, {{0, 0, 0}});
    verificar("todos negativos", {-5, -4, -3, -2, -1}, {});
    verificar("todos positivos", {1, 2, 3, 4, 5}, {});
    verificar("duplicados consecutivos no inicio e fim",
              {-2, -2, 0, 0, 2, 2}, {{-2, 0, 2}});
    verificar("varias triplas distintas",
              {-4, -2, -2, -2, 0, 1, 2, 2, 2, 3, 3, 4, 4, 6, 6},
              {{-4, -2, 6}, {-4, 0, 4}, {-4, 1, 3}, {-4, 2, 2}, {-2, -2, 4}, {-2, 0, 2}});
    verificar("valores extremos sem overflow",
              {-1'000'000'000, 0, 1'000'000'000},
              {{-1'000'000'000, 0, 1'000'000'000}});

    std::vector<int> pequeno(150);
    std::vector<int> grande(600);
    for (int i = 0; i < 150; ++i) {
        pequeno[i] = (i % 41) - 20;
    }
    for (int i = 0; i < 600; ++i) {
        grande[i] = (i % 81) - 40;
    }
    beremiz::escala("n=150", 150, [&]() { return tres_somas_zero(pequeno); });
    beremiz::escala("n=600", 600, [&]() { return tres_somas_zero(grande); });

    beremiz::finalizar();
    return 0;
}
