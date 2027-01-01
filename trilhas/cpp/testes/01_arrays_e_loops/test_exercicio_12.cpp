#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_12.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<long long>& nums,
               const std::vector<long long>& esperado) {
    const std::vector<long long> obtido = running_sum(nums);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_12.cpp",
        4,
        {"running_sum"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, {});
    verificar("unico elemento positivo", {5}, {5});
    verificar("unico elemento negativo", {-9}, {-9});
    verificar("sequencia crescente", {1, 2, 3, 4}, {1, 3, 6, 10});
    verificar("todos iguais a um", {1, 1, 1, 1, 1}, {1, 2, 3, 4, 5});
    verificar("valores variados", {3, 1, 2, 10, 1}, {3, 4, 6, 16, 17});
    verificar("todos zeros", {0, 0, 0, 0}, {0, 0, 0, 0});
    verificar("todos negativos", {-1, -2, -3, -4}, {-1, -3, -6, -10});
    verificar("mistura de positivos negativos e zeros", {-2, 5, -3, 0, 4}, {-2, 3, 0, 0, 4});
    verificar("valores grandes sem overflow",
              {1'000'000'000LL, 1'000'000'000LL, 1'000'000'000LL},
              {1'000'000'000LL, 2'000'000'000LL, 3'000'000'000LL});

    const std::vector<long long> original = {4, -1, 2, 8};
    std::vector<long long> entrada = original;
    const std::vector<long long> res = running_sum(entrada);
    beremiz::resultado(
        "entrada preservada",
        "[4, 3, 5, 13] | vetor: " + beremiz::formatar(original),
        beremiz::formatar(res) + " | vetor: " + beremiz::formatar(entrada)
    );

    std::vector<long long> pequeno(2000, 3);
    std::vector<long long> grande(20000, 3);
    beremiz::escala("n=2000", 2000, [&pequeno]() { return running_sum(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return running_sum(grande); });

    beremiz::finalizar();
    return 0;
}
