#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/08_recursao_e_backtracking/exercicio_06.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/08_recursao_e_backtracking/exercicio_06.cpp",
        5,
        {"explorar_combinacoes", "gerar_combinacoes"},
        "fundamentos"
    );

    beremiz::resultado("n=0 k=0", std::vector<std::vector<int>>{{}}, gerar_combinacoes(0, 0));
    beremiz::resultado("n=3 k=0", std::vector<std::vector<int>>{{}}, gerar_combinacoes(3, 0));
    beremiz::resultado("k maior que n", std::vector<std::vector<int>>{}, gerar_combinacoes(2, 5));
    beremiz::resultado("n=1 k=1", std::vector<std::vector<int>>{{1}}, gerar_combinacoes(1, 1));
    beremiz::resultado("n=3 k=3", std::vector<std::vector<int>>{{1, 2, 3}}, gerar_combinacoes(3, 3));
    beremiz::resultado("n=3 k=1",
                       std::vector<std::vector<int>>{{1}, {2}, {3}},
                       gerar_combinacoes(3, 1));
    beremiz::resultado("n=4 k=2",
                       std::vector<std::vector<int>>{{1, 2}, {1, 3}, {1, 4}, {2, 3}, {2, 4}, {3, 4}},
                       gerar_combinacoes(4, 2));
    beremiz::resultado("n=4 k=3",
                       std::vector<std::vector<int>>{{1, 2, 3}, {1, 2, 4}, {1, 3, 4}, {2, 3, 4}},
                       gerar_combinacoes(4, 3));
    beremiz::resultado("quantidade C(6, 3) = 20", 20, static_cast<int>(gerar_combinacoes(6, 3).size()));
    beremiz::resultado("quantidade C(10, 4) = 210", 210, static_cast<int>(gerar_combinacoes(10, 4).size()));

    beremiz::escala("C(12, 4)", 12, []() { return gerar_combinacoes(12, 4).size(); });
    beremiz::escala("C(16, 4)", 16, []() { return gerar_combinacoes(16, 4).size(); });

    beremiz::finalizar();
    return 0;
}
