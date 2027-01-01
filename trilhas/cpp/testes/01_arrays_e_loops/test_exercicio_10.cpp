#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_10.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<long long>& valores,
               long long alvo, long long esperado) {
    const long long obtido = contar_pares_com_soma(valores, alvo);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_10.cpp",
        6,
        {"contar_pares_com_soma"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 10, 0);
    verificar("unico elemento nao forma par consigo mesmo", {5}, 10, 0);
    verificar("dois elementos que somam alvo", {4, 6}, 10, 1);
    verificar("dois elementos que nao somam alvo", {4, 7}, 10, 0);
    verificar("um par no inicio", {2, 7, 11, 15}, 9, 1);
    verificar("um par no fim", {10, 20, 3, 6}, 9, 1);
    verificar("multiplos pares com duplicados", {1, 5, 7, -1, 5}, 6, 3);
    verificar("todos iguais formando combinacao n*(n-1)/2", {3, 3, 3, 3}, 6, 6);
    verificar("todos zeros com alvo zero", {0, 0, 0}, 0, 3);
    verificar("todos negativos", {-4, -1, -3, -2}, -5, 2);
    verificar("opostos somando zero", {-5, 5, -2, 2, 0}, 0, 2);
    verificar("nenhum par atinge alvo", {1, 2, 3, 4}, 10, 0);
    verificar("valores grandes sem overflow",
              {1'000'000'000'000LL, 2'000'000'000'000LL, 1'000'000'000'000LL},
              3'000'000'000'000LL,
              2);

    const std::vector<long long> original = {3, 1, 2, 4, 2};
    std::vector<long long> entrada = original;
    const long long pares = contar_pares_com_soma(entrada, 4);
    beremiz::resultado(
        "entrada preservada",
        "2 | vetor: " + beremiz::formatar(original),
        std::to_string(pares) + " | vetor: " + beremiz::formatar(entrada)
    );

    std::vector<long long> pequeno(200);
    std::vector<long long> grande(1000);
    for (int i = 0; i < 200; ++i) {
        pequeno[i] = (i % 15) - 7;
    }
    for (int i = 0; i < 1000; ++i) {
        grande[i] = (i % 15) - 7;
    }
    beremiz::escala("n=200", 200, [&pequeno]() { return contar_pares_com_soma(pequeno, 0); });
    beremiz::escala("n=1000", 1000, [&grande]() { return contar_pares_com_soma(grande, 0); });

    beremiz::finalizar();
    return 0;
}
