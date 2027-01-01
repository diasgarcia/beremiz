#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_15.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<int>& nums, int esperado) {
    const int obtido = pivot_index(nums);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_15.cpp",
        6,
        {"pivot_index"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, -1);
    verificar("unico elemento", {7}, 0);
    verificar("pivo no meio", {1, 7, 3, 6, 5, 6}, 3);
    verificar("sem pivo", {1, 2, 3}, -1);
    verificar("pivo no indice zero", {2, 1, -1}, 0);
    verificar("pivo no ultimo indice", {-1, -1, 0, 1, 1, 0}, 5);
    verificar("todos zeros devolve zero", {0, 0, 0, 0}, 0);
    verificar("todos negativos com pivo", {-3, -3, -3}, 1);
    verificar("todos negativos sem pivo", {-1, -2, -3}, -1);
    verificar("multiplos pivos devolve o menor", {0, 1, -1, 0}, 0);
    verificar("valores grandes evitando overflow de int",
              {1'000'000'000, 1'000'000'000, 1'000'000'000, 5,
               1'000'000'000, 1'000'000'000, 1'000'000'000},
              3);

    const std::vector<int> original = {1, 7, 3, 6, 5, 6};
    std::vector<int> entrada = original;
    const int res = pivot_index(entrada);
    beremiz::resultado(
        "entrada preservada",
        "3 | vetor: " + beremiz::formatar(original),
        std::to_string(res) + " | vetor: " + beremiz::formatar(entrada)
    );

    std::vector<int> pequeno(2000, 1);
    std::vector<int> grande(20000, 1);
    pequeno[1999] = 1999;
    grande[19999] = 19999;
    beremiz::escala("n=2000", 2000, [&pequeno]() { return pivot_index(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return pivot_index(grande); });

    beremiz::finalizar();
    return 0;
}
