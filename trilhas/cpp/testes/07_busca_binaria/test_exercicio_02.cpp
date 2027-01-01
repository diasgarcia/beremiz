#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/07_busca_binaria/exercicio_02.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/07_busca_binaria/exercicio_02.cpp",
        6,
        {"buscar_binaria"},
        "fundamentos"
    );

    beremiz::resultado("exemplo leetcode encontrado", 4, buscar_binaria({-1, 0, 3, 5, 9, 12}, 9));
    beremiz::resultado("exemplo leetcode ausente", -1, buscar_binaria({-1, 0, 3, 5, 9, 12}, 2));
    beremiz::resultado("vetor vazio", -1, buscar_binaria({}, 0));
    beremiz::resultado("unico elemento encontrado", 0, buscar_binaria({5}, 5));
    beremiz::resultado("unico elemento ausente", -1, buscar_binaria({5}, -5));
    beremiz::resultado("dois elementos esquerda", 0, buscar_binaria({-8, 3}, -8));
    beremiz::resultado("dois elementos direita", 1, buscar_binaria({-8, 3}, 3));
    beremiz::resultado("alvo na primeira posicao", 0, buscar_binaria({-100, -50, 0, 50, 100}, -100));
    beremiz::resultado("alvo na ultima posicao", 4, buscar_binaria({-100, -50, 0, 50, 100}, 100));
    beremiz::resultado("alvo menor que todos", -1, buscar_binaria({10, 20, 30, 40}, 5));
    beremiz::resultado("alvo maior que todos", -1, buscar_binaria({10, 20, 30, 40}, 45));

    std::vector<int> pequeno(10000);
    std::vector<int> grande(1000000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = i - 5000;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = i - 500000;
    }
    beremiz::escala("n=10000", 10000, [&pequeno]() { return buscar_binaria(pequeno, 4999); });
    beremiz::escala("n=1000000", 1000000, [&grande]() { return buscar_binaria(grande, 499999); });

    beremiz::finalizar();
    return 0;
}
