#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/04_dois_ponteiros/exercicio_07.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& numeros,
               int alvo,
               const std::vector<int>& esperado) {
    const auto obtido = dois_elementos_ordenado(numeros, alvo);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/04_dois_ponteiros/exercicio_07.cpp",
        6,
        {"dois_elementos_ordenado"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0, {});
    verificar("unico elemento", {5}, 10, {});
    verificar("dois elementos com solucao", {-1, 0}, -1, {1, 2});
    verificar("dois elementos iguais", {3, 3}, 6, {1, 2});
    verificar("exemplo classico leetcode", {2, 7, 11, 15}, 9, {1, 2});
    verificar("solucao nas extremidades", {2, 3, 4}, 6, {1, 3});
    verificar("solucao no final", {1, 2, 5, 8, 12}, 20, {4, 5});
    verificar("todos negativos", {-10, -7, -4, -1}, -11, {1, 4});
    verificar("zeros multiplos", {-2, 0, 0, 5}, 0, {2, 3});
    verificar("sem solucao", {1, 2, 3, 4}, 10, {});
    verificar("valores extremos sem overflow",
              {-1'000'000'000, 0, 1'000'000'000}, 0, {1, 3});

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = i;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = i;
    }
    beremiz::escala("n=2000", 2000, [&]() {
        return dois_elementos_ordenado(pequeno, 1999);
    });
    beremiz::escala("n=20000", 20000, [&]() {
        return dois_elementos_ordenado(grande, 19999);
    });

    beremiz::finalizar();
    return 0;
}
