#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_01.cpp"

namespace {

std::string texto_par(long long soma, long long produto) {
    return "{" + std::to_string(soma) + ", " + std::to_string(produto) + "}";
}

void verificar(const std::string& caso, const std::vector<int>& entrada,
               long long soma_esperada, long long produto_esperado) {
    const auto [soma, produto] = somar_e_multiplicar(entrada);
    beremiz::resultado(caso, texto_par(soma_esperada, produto_esperado),
                       texto_par(soma, produto));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_01.cpp",
        3,
        {"somar_e_multiplicar"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0, 1);
    verificar("um elemento positivo", {7}, 7, 7);
    verificar("um elemento negativo", {-9}, -9, -9);
    verificar("positivos variados", {2, 3, 4}, 9, 24);
    verificar("todos negativos", {-2, -3, -4}, -9, -24);
    verificar("todos zeros", {0, 0, 0, 0}, 0, 0);
    verificar("todos iguais", {5, 5, 5}, 15, 125);
    verificar("soma zero com produto positivo", {-2, -1, 1, 2}, 0, 4);
    verificar("zero no meio", {-3, 0, 7}, 4, 0);
    verificar("valores grandes", {1'500'000'000, 1'500'000'000},
              3'000'000'000LL, 2'250'000'000'000'000'000LL);

    const std::vector<int> original = {4, -2, 0, 7};
    std::vector<int> entrada = original;
    const auto [soma, produto] = somar_e_multiplicar(entrada);
    const std::string obtido =
        texto_par(soma, produto) + " | vetor: " + beremiz::formatar(entrada);
    const std::string esperado =
        texto_par(9, 0) + " | vetor: " + beremiz::formatar(original);
    beremiz::resultado("entrada preservada", esperado, obtido);

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = (i % 3) - 1;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = (i % 3) - 1;
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return somar_e_multiplicar(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return somar_e_multiplicar(grande); });

    beremiz::finalizar();
    return 0;
}
