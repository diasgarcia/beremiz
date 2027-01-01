#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_13.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<std::vector<long long>>& accounts,
               long long esperado) {
    const long long obtido = maximum_wealth(accounts);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_13.cpp",
        7,
        {"maximum_wealth"},
        "fundamentos"
    );

    verificar("matriz vazia", {}, 0);
    verificar("unico cliente uma conta", {{42}}, 42);
    verificar("empate entre clientes", {{1, 2, 3}, {3, 2, 1}}, 6);
    verificar("maior riqueza no meio", {{1, 5}, {7, 3}, {3, 5}}, 10);
    verificar("maior riqueza no inicio", {{2, 8, 7}, {7, 1, 3}, {1, 9, 5}}, 17);
    verificar("maior riqueza no fim", {{1, 1}, {2, 2}, {9, 8}}, 17);
    verificar("todos zeros", {{0, 0}, {0, 0, 0}}, 0);
    verificar("todos negativos", {{-5, -2}, {-1, -3}, {-10, -1}}, -4);
    verificar("cliente sem contas e cliente negativo", {{}, {-5, -2}}, 0);
    verificar("valores grandes sem overflow",
              {{1'000'000'000LL, 1'000'000'000LL, 1'000'000'000LL},
               {500'000'000LL, 500'000'000LL, 500'000'000LL}},
              3'000'000'000LL);

    const std::vector<std::vector<long long>> original = {{3, 4}, {1, 2}};
    std::vector<std::vector<long long>> entrada = original;
    const long long res = maximum_wealth(entrada);
    beremiz::resultado(
        "entrada preservada",
        "7 | linha0: " + beremiz::formatar(original[0]),
        std::to_string(res) + " | linha0: " + beremiz::formatar(entrada[0])
    );

    std::vector<std::vector<long long>> pequena(50, std::vector<long long>(40, 2));
    std::vector<std::vector<long long>> grande(200, std::vector<long long>(100, 2));
    beremiz::escala("n=2000", 2000, [&pequena]() { return maximum_wealth(pequena); });
    beremiz::escala("n=20000", 20000, [&grande]() { return maximum_wealth(grande); });

    beremiz::finalizar();
    return 0;
}
