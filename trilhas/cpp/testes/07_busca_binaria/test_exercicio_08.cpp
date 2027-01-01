#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/07_busca_binaria/exercicio_08.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/07_busca_binaria/exercicio_08.cpp",
        6,
        {"encontrar_minimo_rotacionado"},
        "fundamentos"
    );

    beremiz::resultado("vetor vazio", 0, encontrar_minimo_rotacionado({}));
    beremiz::resultado("unico elemento", 9, encontrar_minimo_rotacionado({9}));
    beremiz::resultado("dois elementos ordenados", 2, encontrar_minimo_rotacionado({2, 7}));
    beremiz::resultado("dois elementos rotacionados", 2, encontrar_minimo_rotacionado({7, 2}));
    beremiz::resultado("rotacao no meio", 1, encontrar_minimo_rotacionado({3, 4, 5, 1, 2}));
    beremiz::resultado("rotacao classica", 0, encontrar_minimo_rotacionado({4, 5, 6, 7, 0, 1, 2}));
    beremiz::resultado("sem rotacao", 11, encontrar_minimo_rotacionado({11, 13, 15, 17}));
    beremiz::resultado("minimo na ultima posicao", -5, encontrar_minimo_rotacionado({1, 2, 3, 4, -5}));
    beremiz::resultado("minimo na segunda posicao", -8, encontrar_minimo_rotacionado({10, -8, -4, 0, 5}));
    beremiz::resultado("todos negativos rotacionados", -30, encontrar_minimo_rotacionado({-10, -5, -30, -20, -15}));

    std::vector<int> pequeno(5000);
    std::vector<int> grande(500000);
    for (int i = 0; i < 5000; ++i) {
        pequeno[i] = (i + 3200) % 5000;
    }
    for (int i = 0; i < 500000; ++i) {
        grande[i] = (i + 320000) % 500000;
    }
    beremiz::escala("n=5000", 5000, [&pequeno]() { return encontrar_minimo_rotacionado(pequeno); });
    beremiz::escala("n=500000", 500000, [&grande]() { return encontrar_minimo_rotacionado(grande); });

    beremiz::finalizar();
    return 0;
}
