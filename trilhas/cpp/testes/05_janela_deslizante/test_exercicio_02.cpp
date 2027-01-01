#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/05_janela_deslizante/exercicio_02.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<int>& valores, int k,
               int limiar, int esperado) {
    const int obtido = contar_janelas_acima_do_limiar(valores, k, limiar);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/05_janela_deslizante/exercicio_02.cpp",
        7,
        {"contar_janelas_acima_do_limiar"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 3, 4, 0);
    verificar("k zero", {5, 6, 7}, 0, 5, 0);
    verificar("k maior que tamanho", {5, 6}, 3, 5, 0);
    verificar("k igual a 1 com unicos", {2, 5, 4, 7, 1}, 1, 5, 2);
    verificar("k igual a n exatamente no limiar", {4, 6, 5}, 3, 5, 1);
    verificar("exemplo classico 1", {2, 2, 2, 2, 5, 5, 5, 8}, 3, 4, 3);
    verificar("exemplo classico 2", {11, 13, 17, 23, 29, 31, 7, 5, 2, 3}, 3, 5, 6);
    verificar("nenhuma janela valida", {1, 2, 1, 2}, 2, 3, 0);
    verificar("todas as janelas validas", {10, 10, 10, 10}, 2, 10, 3);
    verificar("unica janela valida encostada no final", {0, 0, 0, 6, 6}, 2, 6, 1);
    verificar("valores negativos com limiar negativo", {-5, -1, -2, -6, -1}, 2, -2, 1);

    std::vector<int> pequeno(4000);
    std::vector<int> grande(40000);
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = (i * 7) % 100;
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = (i * 7) % 100;
    }
    beremiz::escala("n=4000, k=400", 4000, [&pequeno]() {
        return contar_janelas_acima_do_limiar(pequeno, 400, 50);
    });
    beremiz::escala("n=40000, k=4000", 40000, [&grande]() {
        return contar_janelas_acima_do_limiar(grande, 4000, 50);
    });

    beremiz::finalizar();
    return 0;
}
