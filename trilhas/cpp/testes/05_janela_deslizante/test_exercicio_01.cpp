#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/05_janela_deslizante/exercicio_01.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<long long>& valores,
               int k, long long esperado) {
    const long long obtido = maior_soma_janela_fixa(valores, k);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/05_janela_deslizante/exercicio_01.cpp",
        6,
        {"maior_soma_janela_fixa"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 3, 0);
    verificar("k zero", {1, 2, 3}, 0, 0);
    verificar("k negativo", {1, 2, 3}, -2, 0);
    verificar("k maior que tamanho", {4, 5}, 3, 0);
    verificar("k igual a 1", {3, -1, 9, 4}, 1, 9);
    verificar("k igual a n", {10, -3, 4, 2}, 4, 13);
    verificar("melhor janela no meio", {2, 1, 5, 1, 3, 2}, 3, 9);
    verificar("melhor janela no inicio", {8, 7, 1, 2, 1}, 2, 15);
    verificar("melhor janela encostada no final", {1, 2, 1, 6, 9}, 2, 15);
    verificar("todos negativos", {-5, -2, -8, -1, -4}, 2, -5);
    verificar("todos iguais", {4, 4, 4, 4}, 3, 12);
    verificar("valores grandes em long long",
              {1'000'000'000LL, 2'000'000'000LL, 1'500'000'000LL, 500'000'000LL},
              2, 3'500'000'000LL);

    std::vector<long long> pequeno(4000);
    std::vector<long long> grande(40000);
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = (i % 19) - 9;
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = (i % 19) - 9;
    }
    beremiz::escala("n=4000, k=500", 4000, [&pequeno]() {
        return maior_soma_janela_fixa(pequeno, 500);
    });
    beremiz::escala("n=40000, k=5000", 40000, [&grande]() {
        return maior_soma_janela_fixa(grande, 5000);
    });

    beremiz::finalizar();
    return 0;
}
