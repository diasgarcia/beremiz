#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/04_dois_ponteiros/exercicio_04.cpp"

namespace {

void verificar(const std::string& caso,
               std::vector<int> nums,
               const std::vector<int>& esperado) {
    mover_zeros(nums);
    beremiz::resultado(caso, esperado, nums);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/04_dois_ponteiros/exercicio_04.cpp",
        6,
        {"mover_zeros"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, {});
    verificar("unico elemento zero", {0}, {0});
    verificar("unico elemento nao nulo", {7}, {7});
    verificar("exemplo classico leetcode", {0, 1, 0, 3, 12}, {1, 3, 12, 0, 0});
    verificar("sem zeros", {1, 2, 3, 4}, {1, 2, 3, 4});
    verificar("todos zeros", {0, 0, 0, 0}, {0, 0, 0, 0});
    verificar("zeros ja no final", {4, 5, 0, 0}, {4, 5, 0, 0});
    verificar("zeros consecutivos no inicio", {0, 0, 0, 8, 9}, {8, 9, 0, 0, 0});
    verificar("valores negativos intercalados", {-1, 0, -2, 0, 3}, {-1, -2, 3, 0, 0});
    verificar("todos iguais nao nulos", {5, 5, 5}, {5, 5, 5});

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = (i % 4 == 0) ? 0 : i;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = (i % 4 == 0) ? 0 : i;
    }
    beremiz::escala("n=2000", 2000, [&]() {
        auto copia = pequeno;
        mover_zeros(copia);
        beremiz::nao_otimizar(copia);
    });
    beremiz::escala("n=20000", 20000, [&]() {
        auto copia = grande;
        mover_zeros(copia);
        beremiz::nao_otimizar(copia);
    });

    beremiz::finalizar();
    return 0;
}
