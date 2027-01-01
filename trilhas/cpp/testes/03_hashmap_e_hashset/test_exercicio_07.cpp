#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_07.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<long long>& valores,
               long long alvo,
               bool esperado) {
    const bool obtido = existe_par_com_soma(valores, alvo);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_07.cpp",
        5,
        {"existe_par_com_soma"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0, false);
    verificar("unico elemento metade do alvo", {3}, 6, false);
    verificar("mesmo elemento metade sem par", {3, 1, 4}, 6, false);
    verificar("dois elementos iguais metade do alvo", {3, 3}, 6, true);
    verificar("caso comum", {2, 7, 11, 15}, 9, true);
    verificar("metade presente mas solucao usa outros", {3, 2, 4}, 6, true);
    verificar("sem solucao", {1, 2, 3, 4}, 10, false);
    verificar("valores negativos", {-4, -1, 0, 5}, -5, true);
    verificar("zeros multiplos com alvo zero", {0, 5, 0}, 0, true);
    verificar("unico zero com alvo zero", {0, 5, -3}, 0, false);
    verificar("valores grandes em long long",
              {2'000'000'000LL, 3'000'000'000LL, -1'000'000'000LL},
              5'000'000'000LL,
              true);

    std::vector<long long> pequeno(2000);
    std::vector<long long> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = i;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = i;
    }
    beremiz::escala("n=2000", 2000, [&]() {
        return existe_par_com_soma(pequeno, 9'999'999LL);
    });
    beremiz::escala("n=20000", 20000, [&]() {
        return existe_par_com_soma(grande, 9'999'999LL);
    });

    beremiz::finalizar();
    return 0;
}
