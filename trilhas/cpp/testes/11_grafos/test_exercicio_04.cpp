#include <string>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/11_grafos/exercicio_04.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/11_grafos/exercicio_04.cpp",
        12,
        {"menor_distancia_bfs"},
        "fundamentos"
    );

    beremiz::resultado("grafo vazio", -1, menor_distancia_bfs(0, {}, 0, 0));
    beremiz::resultado("origem igual destino", 0, menor_distancia_bfs(3, {}, 1, 1));
    beremiz::resultado("destino inalcancavel", -1,
                       menor_distancia_bfs(4, {{0, 1}, {2, 3}}, 0, 3));
    beremiz::resultado("vizinho direto distancia 1", 1,
                       menor_distancia_bfs(4, {{0, 1}, {1, 2}, {2, 3}, {0, 3}}, 0, 3));
    beremiz::resultado("cadeia linear distancia 4", 4,
                       menor_distancia_bfs(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}}, 0, 4));
    beremiz::resultado("escolhe caminho mais curto em ciclo", 2,
                       menor_distancia_bfs(6, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {0, 5}}, 0, 4));
    beremiz::resultado("auto laco ignorado corretamente", 1,
                       menor_distancia_bfs(2, {{0, 0}, {0, 1}}, 0, 1));
    beremiz::resultado("grafo em estrela distancia 2", 2,
                       menor_distancia_bfs(5, {{0, 1}, {0, 2}, {0, 3}, {0, 4}}, 1, 4));
    beremiz::resultado("indice fora do limite", -1,
                       menor_distancia_bfs(3, {{0, 1}}, 0, 5));

    std::vector<std::pair<int, int>> a_peq, a_grd;
    for (int i = 0; i < 1999; ++i) a_peq.emplace_back(i, i + 1);
    for (int i = 0; i < 19999; ++i) a_grd.emplace_back(i, i + 1);

    beremiz::escala("n=2000", 2000, [&a_peq]() {
        return menor_distancia_bfs(2000, a_peq, 0, 1999);
    });
    beremiz::escala("n=20000", 20000, [&a_grd]() {
        return menor_distancia_bfs(20000, a_grd, 0, 19999);
    });

    beremiz::finalizar();
    return 0;
}
