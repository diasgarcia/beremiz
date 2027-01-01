#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/04_dois_ponteiros/exercicio_09.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& alturas,
               long long esperado) {
    const long long obtido = maior_area_reservatorio(alturas);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/04_dois_ponteiros/exercicio_09.cpp",
        7,
        {"maior_area_reservatorio"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0);
    verificar("unica parede", {10}, 0);
    verificar("duas paredes iguais", {1, 1}, 1);
    verificar("exemplo classico leetcode", {1, 8, 6, 2, 5, 4, 8, 3, 7}, 49);
    verificar("paredes altas nas extremidades", {4, 3, 2, 1, 4}, 16);
    verificar("todas alturas zero", {0, 0, 0, 0}, 0);
    verificar("alturas com zero nas pontas", {0, 5, 0}, 0);
    verificar("alturas com zero no meio", {5, 0, 0, 5}, 15);
    verificar("todas alturas iguais", {6, 6, 6, 6, 6}, 24);
    verificar("estritamente crescente", {1, 2, 3, 4, 5}, 6);
    verificar("estritamente decrescente", {5, 4, 3, 2, 1}, 6);
    verificar("valores grandes sem overflow",
              {1'000'000'000, 0, 0, 1'000'000'000}, 3'000'000'000LL);

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = (i * 37) % 1000;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = (i * 37) % 1000;
    }
    beremiz::escala("n=2000", 2000, [&]() { return maior_area_reservatorio(pequeno); });
    beremiz::escala("n=20000", 20000, [&]() { return maior_area_reservatorio(grande); });

    beremiz::finalizar();
    return 0;
}
