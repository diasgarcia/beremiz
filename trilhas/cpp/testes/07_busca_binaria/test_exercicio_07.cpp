#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/07_busca_binaria/exercicio_07.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/07_busca_binaria/exercicio_07.cpp",
        7,
        {"buscar_em_matriz"},
        "fundamentos"
    );

    const std::vector<std::vector<int>> grade = {
        {1, 3, 5, 7},
        {10, 11, 16, 20},
        {23, 30, 34, 60}
    };

    beremiz::resultado("matriz vazia", false, buscar_em_matriz({}, 1));
    beremiz::resultado("matriz com linha vazia", false, buscar_em_matriz({{}}, 1));
    beremiz::resultado("unico elemento encontrado", true, buscar_em_matriz({{5}}, 5));
    beremiz::resultado("unico elemento ausente", false, buscar_em_matriz({{5}}, 2));
    beremiz::resultado("uma linha", true, buscar_em_matriz({{-4, 0, 8, 15}}, 8));
    beremiz::resultado("uma coluna", true, buscar_em_matriz({{-10}, {-3}, {4}, {9}}, -3));
    beremiz::resultado("alvo no meio", true, buscar_em_matriz(grade, 16));
    beremiz::resultado("alvo na primeira celula", true, buscar_em_matriz(grade, 1));
    beremiz::resultado("alvo na ultima celula", true, buscar_em_matriz(grade, 60));
    beremiz::resultado("alvo ausente entre linhas", false, buscar_em_matriz(grade, 8));
    beremiz::resultado("alvo menor que todos", false, buscar_em_matriz(grade, -1));
    beremiz::resultado("alvo maior que todos", false, buscar_em_matriz(grade, 100));

    std::vector<std::vector<int>> pequena(50, std::vector<int>(50));
    std::vector<std::vector<int>> grande(500, std::vector<int>(500));
    for (int i = 0; i < 50; ++i) {
        for (int j = 0; j < 50; ++j) {
            pequena[i][j] = (i * 50 + j) * 2;
        }
    }
    for (int i = 0; i < 500; ++i) {
        for (int j = 0; j < 500; ++j) {
            grande[i][j] = (i * 500 + j) * 2;
        }
    }
    beremiz::escala("n=2500", 2500, [&pequena]() { return buscar_em_matriz(pequena, 4998); });
    beremiz::escala("n=250000", 250000, [&grande]() { return buscar_em_matriz(grande, 499998); });

    beremiz::finalizar();
    return 0;
}
