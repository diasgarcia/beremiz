#include <limits>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_06.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<int>& entrada,
               const std::vector<int>& esperado) {
    const std::vector<int> obtido = espelhar_ordem(entrada);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_06.cpp",
        3,
        {"espelhar_ordem"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, {});
    verificar("um elemento", {42}, {42});
    verificar("dois elementos", {1, 2}, {2, 1});
    verificar("crescente vira ordem invertida", {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1});
    verificar("decrescente vira crescente", {5, 4, 3, 2, 1}, {1, 2, 3, 4, 5});
    verificar("tamanho par com valores variados", {10, 20, 30, 40}, {40, 30, 20, 10});
    verificar("valores variados", {9, 3, 5, 1, 8}, {8, 1, 5, 3, 9});
    verificar("todos iguais", {7, 7, 7, 7}, {7, 7, 7, 7});
    verificar("palindromo permanece igual", {1, 0, 1}, {1, 0, 1});
    verificar("duplicados fora de palindromo", {3, 1, 3, 3, 2}, {2, 3, 3, 1, 3});
    verificar("todos negativos", {-5, -2, -8, -1}, {-1, -8, -2, -5});
    verificar("todos zeros", {0, 0, 0, 0}, {0, 0, 0, 0});
    verificar("zeros entre negativos e positivos", {-3, 0, 5, 0, -1}, {-1, 0, 5, 0, -3});
    verificar("valores grandes", {2'000'000'000, -2'000'000'000, 1'500'000'000},
              {1'500'000'000, -2'000'000'000, 2'000'000'000});
    verificar("valores nos limites de int",
              {std::numeric_limits<int>::max(), std::numeric_limits<int>::min(), 0},
              {0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max()});

    const std::vector<int> original = {4, -2, 0, 7, -2};
    std::vector<int> entrada = original;
    const std::vector<int> devolvido = espelhar_ordem(entrada);
    const std::vector<int> espelho_esperado = {-2, 7, 0, -2, 4};
    const std::string texto_obtido =
        beremiz::formatar(devolvido) + " | vetor: " + beremiz::formatar(entrada);
    const std::string texto_esperado =
        beremiz::formatar(espelho_esperado) + " | vetor: " + beremiz::formatar(original);
    beremiz::resultado("entrada preservada", texto_esperado, texto_obtido);

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = (i % 7) - 3;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = (i % 7) - 3;
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return espelhar_ordem(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return espelhar_ordem(grande); });

    beremiz::finalizar();
    return 0;
}
