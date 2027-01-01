#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_14.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<int>& nums, int esperado) {
    const int obtido = find_max_consecutive_ones(nums);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_14.cpp",
        6,
        {"find_max_consecutive_ones"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0);
    verificar("unico zero", {0}, 0);
    verificar("unico um", {1}, 1);
    verificar("todos zeros", {0, 0, 0, 0}, 0);
    verificar("todos uns", {1, 1, 1, 1, 1}, 5);
    verificar("maior sequencia no fim", {1, 1, 0, 1, 1, 1}, 3);
    verificar("maior sequencia no inicio", {1, 1, 1, 1, 0, 1, 1}, 4);
    verificar("maior sequencia no meio", {1, 0, 1, 1, 1, 0, 1}, 3);
    verificar("alternados", {1, 0, 1, 0, 1, 0, 1}, 1);
    verificar("zeros nas bordas", {0, 0, 1, 1, 0, 0}, 2);
    verificar("multiplas sequencias empatadas", {1, 1, 0, 1, 1, 0, 1, 1}, 2);

    const std::vector<int> original = {1, 0, 1, 1, 0};
    std::vector<int> entrada = original;
    const int res = find_max_consecutive_ones(entrada);
    beremiz::resultado(
        "entrada preservada",
        "2 | vetor: " + beremiz::formatar(original),
        std::to_string(res) + " | vetor: " + beremiz::formatar(entrada)
    );

    std::vector<int> pequeno(2000, 1);
    std::vector<int> grande(20000, 1);
    for (int i = 0; i < 2000; i += 7) {
        pequeno[i] = 0;
    }
    for (int i = 0; i < 20000; i += 7) {
        grande[i] = 0;
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return find_max_consecutive_ones(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return find_max_consecutive_ones(grande); });

    beremiz::finalizar();
    return 0;
}
