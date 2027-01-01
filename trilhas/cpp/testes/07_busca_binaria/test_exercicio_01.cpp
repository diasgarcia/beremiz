#include <limits>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/07_busca_binaria/exercicio_01.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/07_busca_binaria/exercicio_01.cpp",
        6,
        {"buscar_codigo"},
        "fundamentos"
    );

    beremiz::resultado("vetor vazio", -1, buscar_codigo({}, 10));
    beremiz::resultado("unico elemento encontrado", 0, buscar_codigo({7}, 7));
    beremiz::resultado("unico elemento ausente menor", -1, buscar_codigo({7}, 3));
    beremiz::resultado("unico elemento ausente maior", -1, buscar_codigo({7}, 12));
    beremiz::resultado("dois elementos primeiro", 0, buscar_codigo({4, 9}, 4));
    beremiz::resultado("dois elementos segundo", 1, buscar_codigo({4, 9}, 9));
    beremiz::resultado("dois elementos ausente", -1, buscar_codigo({4, 9}, 6));
    beremiz::resultado("alvo na primeira posicao", 0, buscar_codigo({-10, -3, 0, 5, 12}, -10));
    beremiz::resultado("alvo na ultima posicao", 4, buscar_codigo({-10, -3, 0, 5, 12}, 12));
    beremiz::resultado("alvo menor que todos", -1, buscar_codigo({-10, -3, 0, 5, 12}, -99));
    beremiz::resultado("alvo maior que todos", -1, buscar_codigo({-10, -3, 0, 5, 12}, 99));
    beremiz::resultado("extremos de int", 2, buscar_codigo(
        {std::numeric_limits<int>::min(), 0, std::numeric_limits<int>::max()},
        std::numeric_limits<int>::max()
    ));

    std::vector<int> pequeno(5000);
    std::vector<int> grande(500000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = i * 2;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = i * 2;
    }
    beremiz::escala("n=5000", 5000, [&pequeno]() { return buscar_codigo(pequeno, 9998); });
    beremiz::escala("n=500000", 500000, [&grande]() { return buscar_codigo(grande, 999998); });

    beremiz::finalizar();
    return 0;
}
