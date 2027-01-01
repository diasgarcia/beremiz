#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/05_janela_deslizante/exercicio_03.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<int>& custos,
               long long orcamento, int esperado) {
    const int obtido = maior_subarray_com_soma_ate(custos, orcamento);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/05_janela_deslizante/exercicio_03.cpp",
        7,
        {"maior_subarray_com_soma_ate"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 10, 0);
    verificar("um elemento dentro do orcamento", {4}, 4, 1);
    verificar("um elemento acima do orcamento", {5}, 4, 0);
    verificar("nenhuma janela valida", {5, 6, 7}, 4, 0);
    verificar("vetor inteiro cabe no orcamento", {1, 2, 3, 4}, 10, 4);
    verificar("orcamento zero com sequencia de zeros", {0, 0, 5, 0}, 0, 2);
    verificar("orcamento zero sem zeros", {1, 2, 3}, 0, 0);
    verificar("caso geral no meio", {3, 1, 2, 7, 4, 2, 1, 1, 5}, 8, 4);
    verificar("resposta no inicio", {1, 1, 1, 1, 20, 20}, 4, 4);
    verificar("resposta encostada no final", {10, 10, 1, 2, 1, 1}, 5, 4);
    verificar("todos elementos iguais", {3, 3, 3, 3, 3}, 7, 2);
    verificar("valores grandes em long long",
              {1'000'000'000, 1'000'000'000, 1'000'000'000, 500'000'000},
              2'500'000'000LL, 3);

    std::vector<int> pequeno(4000);
    std::vector<int> grande(40000);
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = (i % 11) + 1;
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = (i % 11) + 1;
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return maior_subarray_com_soma_ate(pequeno, 250);
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return maior_subarray_com_soma_ate(grande, 250);
    });

    beremiz::finalizar();
    return 0;
}
