#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_08.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<long long>& cores,
               int esperado) {
    const int obtido = maior_sequencia_igual(cores);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_08.cpp",
        6,
        {"maior_sequencia_igual"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0);
    verificar("um elemento", {42}, 1);
    verificar("dois elementos iguais", {7, 7}, 2);
    verificar("dois elementos diferentes", {7, -7}, 1);
    verificar("todos iguais", {7, 7, 7, 7}, 4);
    verificar("faixa no inicio", {8, 8, 8, 1, 2, 2}, 3);
    verificar("faixa no fim", {1, 2, 2, 4, 4, 4, 4}, 4);
    verificar("faixa no meio", {1, 3, 3, 3, 1}, 3);
    verificar("faixa longa no meio com pontas curtas", {2, 9, 4, 4, 4, 4, 9}, 4);
    verificar("duas faixas empatadas", {5, 5, 2, 2, 5, 5}, 2);
    verificar("alternancia total", {1, 2, 1, 2, 1, 2}, 1);
    verificar("crescente sem repeticoes", {1, 2, 3, 4, 5}, 1);
    verificar("todos negativos com repeticoes", {-5, -5, -2, -8, -8, -8, -1}, 3);
    verificar("todos negativos sem repeticoes", {-5, -2, -8, -1}, 1);
    verificar("todos zeros", {0, 0, 0, 0}, 4);
    verificar("zeros separados por outros valores", {0, 1, 0, 0, -1, 0}, 2);
    verificar("valores grandes com uma faixa",
              {1'000'000'000'000LL, 1'000'000'000'000LL,
               -1'000'000'000'000LL, 1'000'000'000'000LL},
              2);
    verificar("valores grandes todos iguais",
              {1'000'000'000'000LL, 1'000'000'000'000LL,
               1'000'000'000'000LL, 1'000'000'000'000LL},
              4);

    const std::vector<long long> original = {4, -2, -2, 7, 7, 7, 4};
    std::vector<long long> entrada = original;
    const int maior = maior_sequencia_igual(entrada);
    const std::string texto_obtido =
        std::to_string(maior) + " | vetor: " + beremiz::formatar(entrada);
    const std::string texto_esperado =
        "3 | vetor: " + beremiz::formatar(original);
    beremiz::resultado("entrada preservada", texto_esperado, texto_obtido);

    std::vector<long long> pequeno(2000);
    std::vector<long long> grande(20000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = (i / 4) % 3;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = (i / 4) % 3;
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return maior_sequencia_igual(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return maior_sequencia_igual(grande); });

    beremiz::finalizar();
    return 0;
}
