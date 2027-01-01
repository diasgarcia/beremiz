#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/08_recursao_e_backtracking/exercicio_09.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/08_recursao_e_backtracking/exercicio_09.cpp",
        6,
        {"explorar_soma", "combinacoes_soma"},
        "fundamentos"
    );

    beremiz::resultado("candidatos vazios",
                       std::vector<std::vector<int>>{},
                       combinacoes_soma({}, 7));
    beremiz::resultado("alvo zero",
                       std::vector<std::vector<int>>{},
                       combinacoes_soma({2, 3, 5}, 0));
    beremiz::resultado("exemplo leetcode 1",
                       std::vector<std::vector<int>>{{2, 2, 3}, {7}},
                       combinacoes_soma({2, 3, 6, 7}, 7));
    beremiz::resultado("exemplo leetcode 2",
                       std::vector<std::vector<int>>{{2, 2, 2, 2}, {2, 3, 3}, {3, 5}},
                       combinacoes_soma({2, 3, 5}, 8));
    beremiz::resultado("sem combinacao valida",
                       std::vector<std::vector<int>>{},
                       combinacoes_soma({2}, 1));
    beremiz::resultado("alvo exato em um unico elemento",
                       std::vector<std::vector<int>>{{5}},
                       combinacoes_soma({5}, 5));
    beremiz::resultado("multiplos de unico elemento",
                       std::vector<std::vector<int>>{{3, 3, 3}},
                       combinacoes_soma({3}, 9));
    beremiz::resultado("candidatos desordenados na entrada",
                       std::vector<std::vector<int>>{{2, 2, 3}, {7}},
                       combinacoes_soma({7, 3, 6, 2}, 7));
    beremiz::resultado("todos candidatos maiores que alvo",
                       std::vector<std::vector<int>>{},
                       combinacoes_soma({10, 20, 30}, 5));

    std::vector<int> original = {6, 2, 7, 3};
    auto res = combinacoes_soma(original, 7);
    beremiz::resultado("entrada preservada", std::vector<int>{6, 2, 7, 3}, original);
    beremiz::resultado("total combinacoes preservado", 2, static_cast<int>(res.size()));

    const std::vector<int> moedas = {2, 3, 5, 7};
    beremiz::escala("alvo=16", 16, [&moedas]() { return combinacoes_soma(moedas, 16).size(); });
    beremiz::escala("alvo=26", 26, [&moedas]() { return combinacoes_soma(moedas, 26).size(); });

    beremiz::finalizar();
    return 0;
}
