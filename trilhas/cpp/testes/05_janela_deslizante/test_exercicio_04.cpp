#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/05_janela_deslizante/exercicio_04.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<int>& precos,
               int esperado) {
    const int obtido = melhor_lucro_acao(precos);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/05_janela_deslizante/exercicio_04.cpp",
        6,
        {"melhor_lucro_acao"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0);
    verificar("unico dia", {10}, 0);
    verificar("dois dias com lucro", {1, 2}, 1);
    verificar("dois dias sem lucro", {5, 2}, 0);
    verificar("exemplo classico leetcode 121", {7, 1, 5, 3, 6, 4}, 5);
    verificar("estritamente decrescente sem lucro", {7, 6, 4, 3, 1}, 0);
    verificar("todos precos iguais", {4, 4, 4, 4}, 0);
    verificar("lucro no inicio seguido de vale menor", {2, 8, 1, 3}, 6);
    verificar("melhor venda encostada no final", {9, 3, 5, 2, 11}, 9);
    verificar("sequencia estritamente crescente", {1, 3, 6, 10, 15}, 14);
    verificar("precos com zero", {0, 0, 5, 0, 8}, 8);

    std::vector<int> pequeno(4000);
    std::vector<int> grande(40000);
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = (i * 37) % 10000;
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = (i * 37) % 10000;
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return melhor_lucro_acao(pequeno);
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return melhor_lucro_acao(grande);
    });

    beremiz::finalizar();
    return 0;
}
