#include <algorithm>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/08_recursao_e_backtracking/exercicio_07.cpp"

namespace {

std::vector<std::vector<int>> ordenar_lista(std::vector<std::vector<int>> lista) {
    std::sort(lista.begin(), lista.end());
    return lista;
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/08_recursao_e_backtracking/exercicio_07.cpp",
        6,
        {"explorar_permutacoes", "gerar_permutacoes"},
        "fundamentos"
    );

    beremiz::resultado("vetor vazio",
                       std::vector<std::vector<int>>{{}},
                       gerar_permutacoes({}));
    beremiz::resultado("unico elemento",
                       std::vector<std::vector<int>>{{7}},
                       gerar_permutacoes({7}));
    beremiz::resultado("dois elementos",
                       ordenar_lista({{0, 1}, {1, 0}}),
                       ordenar_lista(gerar_permutacoes({0, 1})));
    beremiz::resultado("exemplo leetcode tres elementos",
                       ordenar_lista({{1, 2, 3}, {1, 3, 2}, {2, 1, 3}, {2, 3, 1}, {3, 1, 2}, {3, 2, 1}}),
                       ordenar_lista(gerar_permutacoes({1, 2, 3})));
    beremiz::resultado("elementos negativos",
                       ordenar_lista({{-3, 5}, {5, -3}}),
                       ordenar_lista(gerar_permutacoes({-3, 5})));
    beremiz::resultado("entrada desordenada",
                       ordenar_lista({{1, 2, 3}, {1, 3, 2}, {2, 1, 3}, {2, 3, 1}, {3, 1, 2}, {3, 2, 1}}),
                       ordenar_lista(gerar_permutacoes({3, 1, 2})));
    beremiz::resultado("quantidade quatro elementos 4!",
                       24,
                       static_cast<int>(gerar_permutacoes({1, 2, 3, 4}).size()));
    beremiz::resultado("quantidade cinco elementos 5!",
                       120,
                       static_cast<int>(gerar_permutacoes({1, 2, 3, 4, 5}).size()));

    std::vector<int> original = {9, 4, 1};
    auto perms = gerar_permutacoes(original);
    beremiz::resultado("entrada preservada", std::vector<int>{9, 4, 1}, original);
    beremiz::resultado("permutacoes unicas confirmadas",
                       6,
                       static_cast<int>(ordenar_lista(perms).size()));

    std::vector<int> pequeno = {1, 2, 3, 4, 5, 6};
    std::vector<int> medio = {1, 2, 3, 4, 5, 6, 7};
    beremiz::escala("n=6", 6, [&pequeno]() { return gerar_permutacoes(pequeno).size(); });
    beremiz::escala("n=7", 7, [&medio]() { return gerar_permutacoes(medio).size(); });

    beremiz::finalizar();
    return 0;
}
