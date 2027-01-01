#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/08_recursao_e_backtracking/exercicio_08.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/08_recursao_e_backtracking/exercicio_08.cpp",
        7,
        {"eh_duplicado_no_nivel", "explorar_permutacoes_unicas", "gerar_permutacoes_unicas"},
        "fundamentos"
    );

    beremiz::resultado("vetor vazio",
                       std::vector<std::vector<int>>{{}},
                       gerar_permutacoes_unicas({}));
    beremiz::resultado("unico elemento",
                       std::vector<std::vector<int>>{{4}},
                       gerar_permutacoes_unicas({4}));
    beremiz::resultado("todos iguais",
                       std::vector<std::vector<int>>{{5, 5, 5}},
                       gerar_permutacoes_unicas({5, 5, 5}));
    beremiz::resultado("um par duplicado",
                       std::vector<std::vector<int>>{{1, 1, 2}, {1, 2, 1}, {2, 1, 1}},
                       gerar_permutacoes_unicas({1, 1, 2}));
    beremiz::resultado("duplicado desordenado na entrada",
                       std::vector<std::vector<int>>{{1, 1, 2}, {1, 2, 1}, {2, 1, 1}},
                       gerar_permutacoes_unicas({2, 1, 1}));
    beremiz::resultado("dois pares duplicados",
                       std::vector<std::vector<int>>{
                           {1, 1, 2, 2}, {1, 2, 1, 2}, {1, 2, 2, 1},
                           {2, 1, 1, 2}, {2, 1, 2, 1}, {2, 2, 1, 1}
                       },
                       gerar_permutacoes_unicas({2, 1, 2, 1}));
    beremiz::resultado("negativos com repeticao",
                       std::vector<std::vector<int>>{{-1, -1, 0}, {-1, 0, -1}, {0, -1, -1}},
                       gerar_permutacoes_unicas({0, -1, -1}));
    beremiz::resultado("todos distintos",
                       std::vector<std::vector<int>>{{1, 2}, {2, 1}},
                       gerar_permutacoes_unicas({2, 1}));

    std::vector<int> original = {3, 1, 3};
    auto res = gerar_permutacoes_unicas(original);
    beremiz::resultado("entrada preservada", std::vector<int>{3, 1, 3}, original);
    beremiz::resultado("quantidade esperada com duplicados", 3, static_cast<int>(res.size()));

    std::vector<int> pequeno = {1, 1, 2, 2, 3, 4};
    std::vector<int> medio = {1, 1, 2, 2, 3, 4, 5};
    beremiz::escala("n=6", 6, [&pequeno]() { return gerar_permutacoes_unicas(pequeno).size(); });
    beremiz::escala("n=7", 7, [&medio]() { return gerar_permutacoes_unicas(medio).size(); });

    beremiz::finalizar();
    return 0;
}
