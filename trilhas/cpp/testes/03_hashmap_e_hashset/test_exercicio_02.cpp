#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_02.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& nums,
               bool esperado) {
    const bool obtido = contem_duplicado(nums);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_02.cpp",
        5,
        {"contem_duplicado"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, false);
    verificar("unico elemento", {42}, false);
    verificar("dois elementos distintos", {1, 2}, false);
    verificar("dois elementos iguais", {7, 7}, true);
    verificar("duplicado nas pontas", {1, 2, 3, 1}, true);
    verificar("todos distintos", {1, 2, 3, 4, 5}, false);
    verificar("multiplos duplicados", {1, 1, 1, 3, 3, 4, 3, 2, 4, 2}, true);
    verificar("todos iguais", {9, 9, 9, 9}, true);
    verificar("negativos com duplicado", {-10, -20, -30, -10}, true);
    verificar("negativos distintos", {-10, -20, -30, -40}, false);
    verificar("zeros multiplos", {1, 0, 2, 0}, true);
    verificar("valores extremos distintos", {-1'000'000'000, 0, 1'000'000'000}, false);

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = i;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = i;
    }
    beremiz::escala("n=2000", 2000, [&]() { return contem_duplicado(pequeno); });
    beremiz::escala("n=20000", 20000, [&]() { return contem_duplicado(grande); });

    beremiz::finalizar();
    return 0;
}
