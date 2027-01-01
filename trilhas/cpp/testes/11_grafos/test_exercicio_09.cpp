#include <string>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/11_grafos/exercicio_09.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/11_grafos/exercicio_09.cpp",
        8,
        {"e_bipartido", "colorir_componente"},
        "fundamentos"
    );

    beremiz::resultado("grafo vazio", true, e_bipartido(0, {}));
    beremiz::resultado("vertices isolados sem arestas", true, e_bipartido(4, {}));
    beremiz::resultado("auto laco nao e bipartido", false, e_bipartido(2, {{0, 0}}));
    beremiz::resultado("arvore sempre bipartida", true,
                       e_bipartido(5, {{0, 1}, {0, 2}, {1, 3}, {1, 4}}));
    beremiz::resultado("ciclo par de 4 nos", true,
                       e_bipartido(4, {{0, 1}, {1, 2}, {2, 3}, {3, 0}}));
    beremiz::resultado("ciclo impar triangulo", false,
                       e_bipartido(3, {{0, 1}, {1, 2}, {2, 0}}));
    beremiz::resultado("ciclo impar de 5 nos", false,
                       e_bipartido(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}}));
    beremiz::resultado("desconexo segundo componente impar", false,
                       e_bipartido(5, {{0, 1}, {2, 3}, {3, 4}, {4, 2}}));
    beremiz::resultado("desconexo todos componentes bipartidos", true,
                       e_bipartido(6, {{0, 1}, {2, 3}, {3, 4}, {4, 5}, {5, 2}}));

    std::vector<std::pair<int, int>> a_peq, a_grd;
    for (int i = 0; i < 1999; ++i) a_peq.emplace_back(i, i + 1);
    a_peq.emplace_back(1999, 0);
    for (int i = 0; i < 19999; ++i) a_grd.emplace_back(i, i + 1);
    a_grd.emplace_back(19999, 0);

    beremiz::escala("n=2000", 2000, [&a_peq]() { return e_bipartido(2000, a_peq); });
    beremiz::escala("n=20000", 20000, [&a_grd]() { return e_bipartido(20000, a_grd); });

    beremiz::finalizar();
    return 0;
}
