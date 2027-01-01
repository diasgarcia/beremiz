#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/07_busca_binaria/exercicio_09.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/07_busca_binaria/exercicio_09.cpp",
        8,
        {"esta_no_intervalo", "buscar_em_rotacionado"},
        "fundamentos"
    );

    beremiz::resultado("exemplo leetcode encontrado", 4,
                       buscar_em_rotacionado({4, 5, 6, 7, 0, 1, 2}, 0));
    beremiz::resultado("exemplo leetcode ausente", -1,
                       buscar_em_rotacionado({4, 5, 6, 7, 0, 1, 2}, 3));
    beremiz::resultado("vetor vazio", -1, buscar_em_rotacionado({}, 1));
    beremiz::resultado("unico elemento encontrado", 0, buscar_em_rotacionado({1}, 1));
    beremiz::resultado("unico elemento ausente", -1, buscar_em_rotacionado({1}, 0));
    beremiz::resultado("dois elementos rotacionado busca segundo", 1, buscar_em_rotacionado({3, 1}, 1));
    beremiz::resultado("dois elementos rotacionado busca primeiro", 0, buscar_em_rotacionado({3, 1}, 3));
    beremiz::resultado("alvo na primeira posicao", 0, buscar_em_rotacionado({4, 5, 6, 7, 0, 1, 2}, 4));
    beremiz::resultado("alvo na ultima posicao", 6, buscar_em_rotacionado({4, 5, 6, 7, 0, 1, 2}, 2));
    beremiz::resultado("sem rotacao", 3, buscar_em_rotacionado({10, 20, 30, 40, 50}, 40));
    beremiz::resultado("alvo menor que todos", -1, buscar_em_rotacionado({5, 6, 1, 2, 3}, -2));
    beremiz::resultado("alvo maior que todos", -1, buscar_em_rotacionado({5, 6, 1, 2, 3}, 99));

    std::vector<int> pequeno(5000);
    std::vector<int> grande(500000);
    for (int i = 0; i < 5000; ++i) {
        pequeno[i] = (i + 3500) % 5000;
    }
    for (int i = 0; i < 500000; ++i) {
        grande[i] = (i + 350000) % 500000;
    }
    beremiz::escala("n=5000", 5000, [&pequeno]() { return buscar_em_rotacionado(pequeno, 123); });
    beremiz::escala("n=500000", 500000, [&grande]() { return buscar_em_rotacionado(grande, 12345); });

    beremiz::finalizar();
    return 0;
}
