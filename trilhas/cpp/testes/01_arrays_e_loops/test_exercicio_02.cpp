#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_02.cpp"

namespace {

std::string texto_par(int quantidade, long long soma) {
    return "{" + std::to_string(quantidade) + ", " + std::to_string(soma) + "}";
}

void verificar(const std::string& caso, const std::vector<int>& leituras, int limite,
               int quantidade_esperada, long long soma_esperada) {
    const auto [quantidade, soma] = contar_e_somar_acima_de(leituras, limite);
    beremiz::resultado(caso, texto_par(quantidade_esperada, soma_esperada),
                       texto_par(quantidade, soma));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_02.cpp",
        4,
        {"contar_e_somar_acima_de"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0, 0, 0);
    verificar("um elemento acima do limite", {12}, 10, 1, 12);
    verificar("um elemento igual ao limite", {10}, 10, 0, 0);
    verificar("um negativo acima de limite negativo", {-3}, -5, 1, -3);
    verificar("todos negativos com limite negativo", {-5, -2, -8, -1}, -4, 2, -3);
    verificar("todos zeros com limite zero", {0, 0, 0, 0}, 0, 0, 0);
    verificar("todos zeros com limite negativo", {0, 0, 0}, -1, 3, 0);
    verificar("todos iguais ao limite", {7, 7, 7, 7}, 7, 0, 0);
    verificar("todos iguais acima do limite", {4, 4, 4}, 1, 3, 12);
    verificar("nenhum acima do limite", {1, 2, 3}, 3, 0, 0);
    verificar("todos acima do limite", {4, 5, 6}, 3, 3, 15);
    verificar("misto com limite zero", {-2, 0, 5, 0, -1, 9}, 0, 2, 14);
    verificar("limite igual nas pontas", {5, 8, 2, 8, 5}, 5, 2, 16);
    verificar("valores grandes acima do limite",
              {1'500'000'000, 1'500'000'000, 1'500'000'000, 1'500'000'000},
              1'000'000'000, 4, 6'000'000'000LL);
    verificar("negativos grandes acima do limite",
              {-1'500'000'000, -1'500'000'000}, -2'000'000'000, 2, -3'000'000'000LL);

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = (i % 5) - 2;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = (i % 5) - 2;
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return contar_e_somar_acima_de(pequeno, 0); });
    beremiz::escala("n=20000", 20000, [&grande]() { return contar_e_somar_acima_de(grande, 0); });

    beremiz::finalizar();
    return 0;
}
