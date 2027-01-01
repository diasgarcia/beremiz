#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/11_grafos/exercicio_05.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/11_grafos/exercicio_05.cpp",
        12,
        {"minutos_para_apodrecer", "expandir_camada"},
        "fundamentos"
    );

    beremiz::resultado("grade vazia", 0, minutos_para_apodrecer({}));
    beremiz::resultado("sem laranjas frescas apenas vazia e podre", 0,
                       minutos_para_apodrecer({{0, 2}}));
    beremiz::resultado("apenas uma fresca isolada", -1,
                       minutos_para_apodrecer({{1}}));
    beremiz::resultado("apenas uma podre", 0,
                       minutos_para_apodrecer({{2}}));
    beremiz::resultado("exemplo leetcode 994 quatro minutos", 4,
                       minutos_para_apodrecer({
                           {2, 1, 1},
                           {1, 1, 0},
                           {0, 1, 1}
                       }));
    beremiz::resultado("exemplo leetcode 994 canto inalcancavel", -1,
                       minutos_para_apodrecer({
                           {2, 1, 1},
                           {0, 1, 1},
                           {1, 0, 1}
                       }));
    beremiz::resultado("bfs multi origem duas fontes simultaneas", 2,
                       minutos_para_apodrecer({
                           {2, 1, 1, 1, 2}
                       }));
    beremiz::resultado("multi origem em cantos opostos 3x3", 2,
                       minutos_para_apodrecer({
                           {2, 1, 1},
                           {1, 1, 1},
                           {1, 1, 2}
                       }));
    beremiz::resultado("tudo vazio", 0,
                       minutos_para_apodrecer({{0, 0}, {0, 0}}));

    auto gerar_grid = [](int lado) {
        std::vector<std::vector<int>> g(
            static_cast<std::size_t>(lado),
            std::vector<int>(static_cast<std::size_t>(lado), 1));
        g[0][0] = 2;
        g[static_cast<std::size_t>(lado - 1)][static_cast<std::size_t>(lado - 1)] = 2;
        return g;
    };

    const auto g_peq = gerar_grid(40);
    const auto g_grd = gerar_grid(120);

    beremiz::escala("n=1600", 1600, [&g_peq]() { return minutos_para_apodrecer(g_peq); });
    beremiz::escala("n=14400", 14400, [&g_grd]() { return minutos_para_apodrecer(g_grd); });

    beremiz::finalizar();
    return 0;
}
