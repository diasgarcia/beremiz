#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/07_busca_binaria/exercicio_10.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/07_busca_binaria/exercicio_10.cpp",
        8,
        {"horas_necessarias", "velocidade_minima_koko"},
        "fundamentos"
    );

    beremiz::resultado("exemplo leetcode 1", 4, velocidade_minima_koko({3, 6, 7, 11}, 8));
    beremiz::resultado("exemplo leetcode 2 horas iguais a n", 30,
                       velocidade_minima_koko({30, 11, 23, 4, 20}, 5));
    beremiz::resultado("exemplo leetcode 3", 23,
                       velocidade_minima_koko({30, 11, 23, 4, 20}, 6));
    beremiz::resultado("vetor vazio", 0, velocidade_minima_koko({}, 5));
    beremiz::resultado("unica pilha exata", 5, velocidade_minima_koko({15}, 3));
    beremiz::resultado("unica pilha com sobra", 4, velocidade_minima_koko({15}, 4));
    beremiz::resultado("unica pilha muitas horas", 1, velocidade_minima_koko({15}, 100));
    beremiz::resultado("todas pilhas iguais", 2, velocidade_minima_koko({4, 4, 4, 4}, 8));
    beremiz::resultado("velocidade 1 suficiente", 1, velocidade_minima_koko({1, 1, 1, 1}, 4));
    beremiz::resultado("valores grandes risco overflow", 1'000'000'000,
                       velocidade_minima_koko({1'000'000'000, 1'000'000'000, 1'000'000'000}, 3));
    beremiz::resultado("valores grandes com folga", 500'000'000,
                       velocidade_minima_koko({1'000'000'000, 1'000'000'000}, 4));

    std::vector<int> pequeno(500);
    std::vector<int> grande(5000);
    for (int i = 0; i < 500; ++i) {
        pequeno[i] = 100 + (i % 900);
    }
    for (int i = 0; i < 5000; ++i) {
        grande[i] = 100 + (i % 900);
    }
    beremiz::escala("n=500", 500, [&pequeno]() { return velocidade_minima_koko(pequeno, 2500); });
    beremiz::escala("n=5000", 5000, [&grande]() { return velocidade_minima_koko(grande, 25000); });

    beremiz::finalizar();
    return 0;
}
