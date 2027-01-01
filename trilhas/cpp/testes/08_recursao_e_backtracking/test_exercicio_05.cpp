#include <algorithm>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/08_recursao_e_backtracking/exercicio_05.cpp"

namespace {

std::vector<std::vector<int>> normalizar(std::vector<std::vector<int>> grupos) {
    for (auto& g : grupos) {
        std::sort(g.begin(), g.end());
    }
    std::sort(grupos.begin(), grupos.end());
    return grupos;
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/08_recursao_e_backtracking/exercicio_05.cpp",
        4,
        {"explorar_subconjuntos", "gerar_subconjuntos"},
        "fundamentos"
    );

    beremiz::resultado("vetor vazio",
                       normalizar({{}}),
                       normalizar(gerar_subconjuntos({})));
    beremiz::resultado("unico elemento zero",
                       normalizar({{}, {0}}),
                       normalizar(gerar_subconjuntos({0})));
    beremiz::resultado("unico elemento negativo",
                       normalizar({{}, {-5}}),
                       normalizar(gerar_subconjuntos({-5})));
    beremiz::resultado("dois elementos",
                       normalizar({{}, {1}, {2}, {1, 2}}),
                       normalizar(gerar_subconjuntos({1, 2})));
    beremiz::resultado("exemplo leetcode tres elementos",
                       normalizar({{}, {1}, {2}, {3}, {1, 2}, {1, 3}, {2, 3}, {1, 2, 3}}),
                       normalizar(gerar_subconjuntos({1, 2, 3})));
    beremiz::resultado("elementos negativos e positivos",
                       normalizar({{}, {-2}, {4}, {-2, 4}}),
                       normalizar(gerar_subconjuntos({-2, 4})));
    beremiz::resultado("quantidade quatro elementos",
                       16,
                       static_cast<int>(gerar_subconjuntos({10, 20, 30, 40}).size()));
    beremiz::resultado("quantidade cinco elementos",
                       32,
                       static_cast<int>(gerar_subconjuntos({1, 2, 3, 4, 5}).size()));

    std::vector<int> original = {3, 7, 11};
    auto res = gerar_subconjuntos(original);
    beremiz::resultado("entrada preservada e copias independentes",
                       std::vector<int>{3, 7, 11},
                       original);
    beremiz::resultado("todos os subconjuntos distintos",
                       8,
                       static_cast<int>(normalizar(res).size()));

    std::vector<int> pequeno = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::vector<int> medio = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    beremiz::escala("n=10", 10, [&pequeno]() { return gerar_subconjuntos(pequeno).size(); });
    beremiz::escala("n=14", 14, [&medio]() { return gerar_subconjuntos(medio).size(); });

    beremiz::finalizar();
    return 0;
}
