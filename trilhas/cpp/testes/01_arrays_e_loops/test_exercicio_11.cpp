#include <cstddef>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_11.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<std::vector<long long>>& matriz,
               long long esperado) {
    const long long obtido = soma_diagonais_matriz(matriz);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_11.cpp",
        5,
        {"soma_diagonais_matriz"},
        "fundamentos"
    );

    verificar("matriz vazia", {}, 0);
    verificar("matriz 1x1 positiva", {{7}}, 7);
    verificar("matriz 1x1 negativa", {{-13}}, -13);
    verificar("matriz 2x2 comum", {{1, 2}, {3, 4}}, 10);
    verificar("matriz 3x3 centro contado uma vez",
              {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, 25);
    verificar("matriz 4x4 sem centro compartilhado",
              {{1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1}}, 8);
    verificar("todos zeros 3x3",
              {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, 0);
    verificar("todos negativos 3x3",
              {{-1, -2, -3}, {-4, -5, -6}, {-7, -8, -9}}, -25);
    verificar("mistura de positivos e negativos que se anulam",
              {{5, 1, -5}, {2, 0, 3}, {-5, 4, 5}}, 0);
    verificar("valores grandes sem overflow",
              {{1'000'000'000'000LL, 0, 2'000'000'000'000LL},
               {0, 3'000'000'000'000LL, 0},
               {4'000'000'000'000LL, 0, 5'000'000'000'000LL}},
              15'000'000'000'000LL);

    const std::vector<std::vector<long long>> original = {{2, 4}, {6, 8}};
    std::vector<std::vector<long long>> entrada = original;
    const long long soma = soma_diagonais_matriz(entrada);
    beremiz::resultado(
        "entrada preservada",
        "20 | matriz: " + beremiz::formatar(original[0]) + beremiz::formatar(original[1]),
        std::to_string(soma) + " | matriz: " + beremiz::formatar(entrada[0]) + beremiz::formatar(entrada[1])
    );

    const std::size_t n1 = 200;
    const std::size_t n2 = 2000;
    std::vector<std::vector<long long>> m1(n1, std::vector<long long>(n1, 1));
    std::vector<std::vector<long long>> m2(n2, std::vector<long long>(n2, 1));
    beremiz::escala("n=200", 200, [&m1]() { return soma_diagonais_matriz(m1); });
    beremiz::escala("n=2000", 2000, [&m2]() { return soma_diagonais_matriz(m2); });

    beremiz::finalizar();
    return 0;
}
