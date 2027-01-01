#include <string>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/11_grafos/exercicio_07.cpp"

namespace {

bool eh_ordem_valida(int n,
                     const std::vector<std::pair<int, int>>& deps,
                     const std::vector<int>& ordem) {
    if (static_cast<int>(ordem.size()) != n) {
        return false;
    }
    std::vector<int> pos(static_cast<std::size_t>(n), -1);
    for (int i = 0; i < n; ++i) {
        const int v = ordem[static_cast<std::size_t>(i)];
        if (v < 0 || v >= n || pos[static_cast<std::size_t>(v)] != -1) {
            return false;
        }
        pos[static_cast<std::size_t>(v)] = i;
    }
    for (const auto& [a, b] : deps) {
        if (pos[static_cast<std::size_t>(a)] >= pos[static_cast<std::size_t>(b)]) {
            return false;
        }
    }
    return true;
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/11_grafos/exercicio_07.cpp",
        10,
        {"ordenacao_topologica"},
        "fundamentos"
    );

    beremiz::resultado("grafo vazio", std::vector<int>{},
                       ordenacao_topologica(0, {}));
    beremiz::resultado("unico vertice sem dependencias", std::vector<int>{0},
                       ordenacao_topologica(1, {}));
    beremiz::resultado("sem dependencias todos validos", true,
                       eh_ordem_valida(4, {}, ordenacao_topologica(4, {})));
    {
        const std::vector<std::pair<int, int>> deps = {{0, 1}, {1, 2}, {2, 3}};
        beremiz::resultado("cadeia linear", std::vector<int>{0, 1, 2, 3},
                           ordenacao_topologica(4, deps));
    }
    {
        const std::vector<std::pair<int, int>> deps = {{0, 1}, {0, 2}, {1, 3}, {2, 3}};
        beremiz::resultado("dag em diamante valido", true,
                           eh_ordem_valida(4, deps, ordenacao_topologica(4, deps)));
    }
    {
        const std::vector<std::pair<int, int>> deps = {{0, 1}, {1, 0}};
        beremiz::resultado("ciclo simples de 2 nos retorna vazio",
                           std::vector<int>{}, ordenacao_topologica(2, deps));
    }
    {
        const std::vector<std::pair<int, int>> deps = {{0, 0}};
        beremiz::resultado("auto laco retorna vazio",
                           std::vector<int>{}, ordenacao_topologica(1, deps));
    }
    {
        const std::vector<std::pair<int, int>> deps = {{0, 1}, {2, 3}, {3, 4}, {4, 2}};
        beremiz::resultado("ciclo em componente desconexo retorna vazio",
                           std::vector<int>{}, ordenacao_topologica(5, deps));
    }
    {
        const std::vector<std::pair<int, int>> deps = {{2, 0}, {4, 1}, {1, 3}};
        beremiz::resultado("componentes desconexos aciclicos validos", true,
                           eh_ordem_valida(5, deps, ordenacao_topologica(5, deps)));
    }

    std::vector<std::pair<int, int>> d_peq, d_grd;
    for (int i = 0; i < 1999; ++i) d_peq.emplace_back(i, i + 1);
    for (int i = 0; i < 19999; ++i) d_grd.emplace_back(i, i + 1);

    beremiz::escala("n=2000", 2000, [&d_peq]() {
        return ordenacao_topologica(2000, d_peq).size();
    });
    beremiz::escala("n=20000", 20000, [&d_grd]() {
        return ordenacao_topologica(20000, d_grd).size();
    });

    beremiz::finalizar();
    return 0;
}
