#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_09.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<long long>& cargas,
               int esperado) {
    const int obtido = indice_de_equilibrio(cargas);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_09.cpp",
        6,
        {"indice_de_equilibrio"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, -1);
    verificar("um elemento positivo", {42}, 0);
    verificar("um elemento zero", {0}, 0);
    verificar("um elemento negativo", {-42}, 0);
    verificar("equilibrio no meio", {1, 7, 3, 6, 5, 6}, 3);
    verificar("equilibrio no inicio", {2, 1, -1}, 0);
    verificar("equilibrio no fim", {-2, 2, 5}, 2);
    verificar("sem equilibrio", {1, 2, 3}, -1);
    verificar("sem equilibrio com todos negativos", {-1, -2, -3}, -1);
    verificar("todos zeros devolve o primeiro indice", {0, 0, 0, 0}, 0);
    verificar("varios equilibrios devolve o primeiro", {1, 0, 0, 0, 1}, 1);
    verificar("varios equilibrios com negativos devolve o primeiro", {-2, 2, 0, 0}, 2);
    verificar("equilibrio no meio com negativos", {3, -1, 2, -2, 1, 3}, 2);
    verificar("todos iguais com equilibrio", {5, 5, 5}, 1);
    verificar("todos iguais sem equilibrio", {5, 5, 5, 5}, -1);
    verificar("todos iguais com cinco elementos", {7, 7, 7, 7, 7}, 2);
    verificar("todos negativos iguais com equilibrio", {-4, -4, -4}, 1);
    verificar("todos negativos iguais sem equilibrio", {-4, -4, -4, -4}, -1);
    verificar("zero no bloco do pilar", {2, 3, 0, 5}, 2);
    verificar("valores grandes com equilibrio",
              {1'500'000'000LL, 1'500'000'000LL, 3'000'000'000LL,
               1'500'000'000LL, 1'500'000'000LL},
              2);
    verificar("valores grandes negativos com equilibrio",
              {-1'000'000'000'000LL, -1'000'000'000'000LL, -1'000'000'000'000LL},
              1);
    verificar("valores grandes sem equilibrio",
              {2'000'000'000LL, 2'000'000'000LL, 2'000'000'000LL, 2'000'000'000LL},
              -1);
    verificar("valores grandes com equilibrio no inicio",
              {1'000'000'000'000LL, -600'000'000'000LL, 600'000'000'000LL},
              0);
    verificar("valores grandes com equilibrio no meio",
              {500'000'000'000LL, 500'000'000'000LL, 1'000'000'000'000LL,
               500'000'000'000LL, 500'000'000'000LL},
              2);

    const std::vector<long long> original = {4, -2, 0, 7, -3};
    std::vector<long long> entrada = original;
    const int indice = indice_de_equilibrio(entrada);
    const std::string texto_obtido =
        std::to_string(indice) + " | vetor: " + beremiz::formatar(entrada);
    const std::string texto_esperado =
        "1 | vetor: " + beremiz::formatar(original);
    beremiz::resultado("entrada preservada", texto_esperado, texto_obtido);

    std::vector<long long> pequeno(2000);
    std::vector<long long> grande(20000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = (i % 7) - 3;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = (i % 7) - 3;
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return indice_de_equilibrio(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return indice_de_equilibrio(grande); });

    beremiz::finalizar();
    return 0;
}
