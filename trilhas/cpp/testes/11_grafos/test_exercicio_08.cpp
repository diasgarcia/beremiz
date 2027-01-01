#include <string>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/11_grafos/exercicio_08.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/11_grafos/exercicio_08.cpp",
        10,
        {"pode_concluir_cursos"},
        "fundamentos"
    );

    beremiz::resultado("zero cursos", true, pode_concluir_cursos(0, {}));
    beremiz::resultado("sem pre requisitos", true, pode_concluir_cursos(5, {}));
    beremiz::resultado("exemplo leetcode 207 possivel", true,
                       pode_concluir_cursos(2, {{1, 0}}));
    beremiz::resultado("exemplo leetcode 207 ciclo", false,
                       pode_concluir_cursos(2, {{1, 0}, {0, 1}}));
    beremiz::resultado("auto dependencia impossivel", false,
                       pode_concluir_cursos(3, {{1, 1}}));
    beremiz::resultado("cadeia longa sem ciclo", true,
                       pode_concluir_cursos(5, {{1, 0}, {2, 1}, {3, 2}, {4, 3}}));
    beremiz::resultado("diamante com multiplos pre requisitos", true,
                       pode_concluir_cursos(4, {{1, 0}, {2, 0}, {3, 1}, {3, 2}}));
    beremiz::resultado("ciclo indireto de 3 cursos", false,
                       pode_concluir_cursos(4, {{1, 0}, {2, 1}, {0, 2}}));
    beremiz::resultado("componentes desconexos um com ciclo", false,
                       pode_concluir_cursos(6, {{1, 0}, {3, 2}, {4, 3}, {2, 4}}));

    std::vector<std::pair<int, int>> p_peq, p_grd;
    for (int i = 1; i < 2000; ++i) p_peq.emplace_back(i, i - 1);
    for (int i = 1; i < 20000; ++i) p_grd.emplace_back(i, i - 1);

    beremiz::escala("n=2000", 2000, [&p_peq]() {
        return pode_concluir_cursos(2000, p_peq);
    });
    beremiz::escala("n=20000", 20000, [&p_grd]() {
        return pode_concluir_cursos(20000, p_grd);
    });

    beremiz::finalizar();
    return 0;
}
