#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/05_janela_deslizante/exercicio_05.cpp"

namespace {

void verificar(const std::string& caso, long long alvo,
               const std::vector<int>& numeros, int esperado) {
    const int obtido = menor_subarray_com_soma_alvo(alvo, numeros);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/05_janela_deslizante/exercicio_05.cpp",
        8,
        {"menor_subarray_com_soma_alvo"},
        "fundamentos"
    );

    verificar("vetor vazio", 7, {}, 0);
    verificar("alvo invalido zero", 0, {1, 2, 3}, 0);
    verificar("exemplo classico leetcode 209", 7, {2, 3, 1, 2, 4, 3}, 2);
    verificar("elemento unico atinge alvo", 4, {1, 4, 4}, 1);
    verificar("nenhuma janela valida", 11, {1, 1, 1, 1, 1, 1, 1, 1}, 0);
    verificar("vetor inteiro necessario", 10, {1, 2, 3, 4}, 4);
    verificar("unico elemento suficiente", 5, {8}, 1);
    verificar("unico elemento insuficiente", 10, {8}, 0);
    verificar("resposta no inicio", 6, {6, 1, 1, 1}, 1);
    verificar("resposta encostada no final", 9, {1, 1, 1, 2, 4, 5}, 2);
    verificar("todos iguais", 6, {2, 2, 2, 2, 2}, 3);
    verificar("valores grandes em long long",
              3'000'000'000LL,
              {1'000'000'000, 1'000'000'000, 1'000'000'000, 1'000'000'000},
              3);

    std::vector<int> pequeno(4000, 2);
    std::vector<int> grande(40000, 2);
    pequeno[3999] = 100;
    grande[39999] = 100;
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return menor_subarray_com_soma_alvo(100, pequeno);
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return menor_subarray_com_soma_alvo(100, grande);
    });

    beremiz::finalizar();
    return 0;
}
