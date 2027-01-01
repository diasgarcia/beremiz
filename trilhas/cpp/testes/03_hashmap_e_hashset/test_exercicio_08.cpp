#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_08.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& nums,
               int alvo,
               const std::vector<int>& esperado) {
    const std::vector<int> obtido = dois_elementos_soma(nums, alvo);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_08.cpp",
        5,
        {"dois_elementos_soma"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0, {});
    verificar("unico elemento metade do alvo", {3}, 6, {});
    verificar("caso classico", {2, 7, 11, 15}, 9, {0, 1});
    verificar("protecao mesmo indice metade do alvo", {3, 2, 4}, 6, {1, 2});
    verificar("dois elementos iguais metade do alvo", {3, 3}, 6, {0, 1});
    verificar("sem solucao", {3, 1, 4}, 6, {});
    verificar("negativos somando zero", {-3, 4, 3, 90}, 0, {0, 2});
    verificar("todos negativos", {-10, -20, -30, -40}, -50, {1, 2});
    verificar("zeros multiplos com alvo zero", {5, 0, 7, 0}, 0, {1, 3});
    verificar("par nas extremidades", {1, 4, 8, 12, 9}, 10, {0, 4});
    verificar("valores extremos sem overflow",
              {-1'000'000'000, 500'000'000, 1'000'000'000},
              0,
              {0, 2});

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = i;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = i;
    }
    beremiz::escala("n=2000", 2000, [&]() {
        return dois_elementos_soma(pequeno, 3997);
    });
    beremiz::escala("n=20000", 20000, [&]() {
        return dois_elementos_soma(grande, 39997);
    });

    beremiz::finalizar();
    return 0;
}
