#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/08_recursao_e_backtracking/pratica_01.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/08_recursao_e_backtracking/pratica_01.cpp",
        7,
        {"calcular_custo_rota", "menor_rota_entregas"},
        "vida_real"
    );

    beremiz::resultado("matriz vazia", 0, menor_rota_entregas({}));
    beremiz::resultado("apenas deposito", 0, menor_rota_entregas({{0}}));
    beremiz::resultado("uma parada simetrica", 14,
                       menor_rota_entregas({{0, 7}, {7, 0}}));
    beremiz::resultado("uma parada assimetrica", 19,
                       menor_rota_entregas({{0, 7}, {12, 0}}));
    beremiz::resultado("duas paradas simetricas", 45,
                       menor_rota_entregas({{0, 10, 15}, {10, 0, 20}, {15, 20, 0}}));
    beremiz::resultado("duas paradas assimetricas escolhe melhor ordem", 16,
                       menor_rota_entregas({{0, 2, 50}, {50, 0, 4}, {10, 50, 0}}));
    beremiz::resultado("quatro pontos classico", 80,
                       menor_rota_entregas({
                           {0, 10, 15, 20},
                           {10, 0, 35, 25},
                           {15, 35, 0, 30},
                           {20, 25, 30, 0}
                       }));
    beremiz::resultado("todas distancias iguais", 20,
                       menor_rota_entregas({
                           {0, 5, 5, 5},
                           {5, 0, 5, 5},
                           {5, 5, 0, 5},
                           {5, 5, 5, 0}
                       }));
    beremiz::resultado("custos zero", 0,
                       menor_rota_entregas({
                           {0, 0, 0},
                           {0, 0, 0},
                           {0, 0, 0}
                       }));

    auto criar_grafo = [](int n) {
        std::vector<std::vector<int>> mat(static_cast<std::size_t>(n),
                                          std::vector<int>(static_cast<std::size_t>(n), 0));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i != j) {
                    mat[static_cast<std::size_t>(i)][static_cast<std::size_t>(j)] =
                        ((i * 7 + j * 13) % 25) + 1;
                }
            }
        }
        return mat;
    };

    const auto grafo6 = criar_grafo(6);
    const auto grafo8 = criar_grafo(8);
    beremiz::escala("n=6", 6, [&grafo6]() { return menor_rota_entregas(grafo6); });
    beremiz::escala("n=8", 8, [&grafo8]() { return menor_rota_entregas(grafo8); });

    beremiz::finalizar();
    return 0;
}
