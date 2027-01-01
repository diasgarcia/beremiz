#include <string>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/11_grafos/exercicio_02.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/11_grafos/exercicio_02.cpp",
        8,
        {"existe_caminho", "contar_componentes"},
        "fundamentos"
    );

    beremiz::resultado("grafo vazio componentes", 0, contar_componentes(0, {}));
    beremiz::resultado("grafo vazio caminho", false, existe_caminho(0, {}, 0, 0));
    beremiz::resultado("vertice isolado para si mesmo", true, existe_caminho(1, {}, 0, 0));
    beremiz::resultado("todos isolados", 4, contar_componentes(4, {}));
    beremiz::resultado("caminho em cadeia", true,
                       existe_caminho(4, {{0, 1}, {1, 2}, {2, 3}}, 0, 3));
    beremiz::resultado("sem caminho entre componentes", false,
                       existe_caminho(4, {{0, 1}, {2, 3}}, 0, 3));
    beremiz::resultado("ciclo e auto laco nao travam", true,
                       existe_caminho(4, {{0, 0}, {0, 1}, {1, 2}, {2, 0}, {2, 3}}, 0, 3));
    beremiz::resultado("componentes com ciclo e isolado", 3,
                       contar_componentes(6, {{0, 1}, {1, 2}, {2, 0}, {3, 4}}));
    beremiz::resultado("todos conectados em um componente", 1,
                       contar_componentes(4, {{0, 1}, {1, 2}, {2, 3}}));

    std::vector<std::pair<int, int>> a_peq, a_grd;
    for (int i = 0; i < 1999; ++i) a_peq.emplace_back(i, i + 1);
    for (int i = 0; i < 19999; ++i) a_grd.emplace_back(i, i + 1);

    beremiz::escala("n=2000", 2000, [&a_peq]() { return contar_componentes(2000, a_peq); });
    beremiz::escala("n=20000", 20000, [&a_grd]() { return contar_componentes(20000, a_grd); });

    beremiz::finalizar();
    return 0;
}
