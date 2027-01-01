#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/11_grafos/exercicio_03.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/11_grafos/exercicio_03.cpp",
        8,
        {"contar_ilhas", "marcar_ilha"},
        "fundamentos"
    );

    beremiz::resultado("grade vazia", 0, contar_ilhas({}));
    beremiz::resultado("grid 1x1 agua", 0, contar_ilhas({{'0'}}));
    beremiz::resultado("grid 1x1 terra", 1, contar_ilhas({{'1'}}));
    beremiz::resultado("tudo agua", 0,
                       contar_ilhas({{'0', '0', '0'}, {'0', '0', '0'}}));
    beremiz::resultado("tudo terra uma ilha", 1,
                       contar_ilhas({{'1', '1', '1'}, {'1', '1', '1'}}));
    beremiz::resultado("diagonais nao conectam", 4,
                       contar_ilhas({
                           {'1', '0', '1'},
                           {'0', '0', '0'},
                           {'1', '0', '1'}
                       }));
    beremiz::resultado("exemplo leetcode 200 tres ilhas", 3,
                       contar_ilhas({
                           {'1', '1', '0', '0', '0'},
                           {'1', '1', '0', '0', '0'},
                           {'0', '0', '1', '0', '0'},
                           {'0', '0', '0', '1', '1'}
                       }));
    beremiz::resultado("ilha em espiral unica", 1,
                       contar_ilhas({
                           {'1', '1', '1', '1'},
                           {'0', '0', '0', '1'},
                           {'1', '1', '0', '1'},
                           {'1', '0', '0', '1'},
                           {'1', '1', '1', '1'}
                       }));
    beremiz::resultado("tabuleiro xadrez 3x3", 5,
                       contar_ilhas({
                           {'1', '0', '1'},
                           {'0', '1', '0'},
                           {'1', '0', '1'}
                       }));

    auto gerar_grid = [](int lado) {
        std::vector<std::vector<char>> g(
            static_cast<std::size_t>(lado),
            std::vector<char>(static_cast<std::size_t>(lado), '0'));
        for (int r = 0; r < lado; ++r) {
            for (int c = 0; c < lado; ++c) {
                g[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] =
                    ((r + c) % 2 == 0) ? '1' : '0';
            }
        }
        return g;
    };

    const auto g_peq = gerar_grid(40);
    const auto g_grd = gerar_grid(120);

    beremiz::escala("n=1600", 1600, [&g_peq]() { return contar_ilhas(g_peq); });
    beremiz::escala("n=14400", 14400, [&g_grd]() { return contar_ilhas(g_grd); });

    beremiz::finalizar();
    return 0;
}
