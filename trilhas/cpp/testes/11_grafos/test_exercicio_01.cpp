#include <string>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/11_grafos/exercicio_01.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/11_grafos/exercicio_01.cpp",
        7,
        {"construir_lista_adjacencia", "contar_graus"},
        "fundamentos"
    );

    beremiz::resultado("grafo vazio lista adjacencia",
                       std::vector<std::vector<int>>{},
                       construir_lista_adjacencia(0, {}, false));
    beremiz::resultado("grafo vazio graus",
                       std::vector<int>{},
                       contar_graus(0, {}));
    beremiz::resultado("vertices isolados sem arestas",
                       std::vector<std::vector<int>>{{}, {}, {}},
                       construir_lista_adjacencia(3, {}, false));
    beremiz::resultado("nao direcionado linear",
                       std::vector<std::vector<int>>{{1}, {0, 2}, {1}},
                       construir_lista_adjacencia(3, {{0, 1}, {1, 2}}, false));
    beremiz::resultado("direcionado linear",
                       std::vector<std::vector<int>>{{1}, {2}, {}},
                       construir_lista_adjacencia(3, {{0, 1}, {1, 2}}, true));
    beremiz::resultado("auto laco nao duplica em nao direcionado",
                       std::vector<std::vector<int>>{{0, 1}, {0}},
                       construir_lista_adjacencia(2, {{0, 0}, {0, 1}}, false));
    beremiz::resultado("graus com auto laco e vertice isolado",
                       std::vector<int>{1, 2, 3, 0},
                       contar_graus(4, {{0, 1}, {1, 2}, {2, 2}}));
    beremiz::resultado("grafo completo k3 graus",
                       std::vector<int>{2, 2, 2},
                       contar_graus(3, {{0, 1}, {1, 2}, {0, 2}}));
    beremiz::resultado("componentes desconexos lista",
                       std::vector<std::vector<int>>{{1}, {0}, {3}, {2}},
                       construir_lista_adjacencia(4, {{0, 1}, {2, 3}}, false));

    std::vector<std::pair<int, int>> a_peq, a_grd;
    a_peq.reserve(2000);
    a_grd.reserve(20000);
    for (int i = 0; i < 1999; ++i) a_peq.emplace_back(i, i + 1);
    for (int i = 0; i < 19999; ++i) a_grd.emplace_back(i, i + 1);

    beremiz::escala("n=2000", 2000, [&a_peq]() {
        return construir_lista_adjacencia(2000, a_peq, false).size();
    });
    beremiz::escala("n=20000", 20000, [&a_grd]() {
        return construir_lista_adjacencia(20000, a_grd, false).size();
    });

    beremiz::finalizar();
    return 0;
}
