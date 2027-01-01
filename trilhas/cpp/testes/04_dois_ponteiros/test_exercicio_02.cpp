#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/04_dois_ponteiros/exercicio_02.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& nums,
               const std::vector<long long>& esperado) {
    const auto obtido = quadrados_ordenados(nums);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/04_dois_ponteiros/exercicio_02.cpp",
        5,
        {"quadrados_ordenados"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, {});
    verificar("unico elemento negativo", {-5}, {25});
    verificar("unico elemento zero", {0}, {0});
    verificar("dois elementos simetricos", {-3, 3}, {9, 9});
    verificar("mistura negativos zero e positivos",
              {-4, -1, 0, 3, 10}, {0, 1, 9, 16, 100});
    verificar("duplicados em modulo",
              {-7, -3, 2, 3, 11}, {4, 9, 9, 49, 121});
    verificar("todos negativos", {-5, -3, -1}, {1, 9, 25});
    verificar("todos positivos", {1, 2, 3, 4}, {1, 4, 9, 16});
    verificar("todos iguais negativos", {-2, -2, -2}, {4, 4, 4});
    verificar("todos zeros", {0, 0, 0}, {0, 0, 0});
    verificar("valores grandes sem overflow",
              {-1'000'000, 0, 1'000'000},
              {0, 1'000'000'000'000LL, 1'000'000'000'000LL});

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = i - 1000;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = i - 10000;
    }
    beremiz::escala("n=2000", 2000, [&]() { return quadrados_ordenados(pequeno); });
    beremiz::escala("n=20000", 20000, [&]() { return quadrados_ordenados(grande); });

    beremiz::finalizar();
    return 0;
}
