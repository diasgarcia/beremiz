#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/07_busca_binaria/exercicio_06.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/07_busca_binaria/exercicio_06.cpp",
        5,
        {"buscar_limite_esquerdo", "buscar_limite_direito", "intervalo_ocorrencias"},
        "fundamentos"
    );

    beremiz::resultado("exemplo leetcode encontrado", std::vector<int>{3, 4},
                       intervalo_ocorrencias({5, 7, 7, 8, 8, 10}, 8));
    beremiz::resultado("exemplo leetcode ausente", std::vector<int>{-1, -1},
                       intervalo_ocorrencias({5, 7, 7, 8, 8, 10}, 6));
    beremiz::resultado("vetor vazio", std::vector<int>{-1, -1},
                       intervalo_ocorrencias({}, 0));
    beremiz::resultado("unico elemento encontrado", std::vector<int>{0, 0},
                       intervalo_ocorrencias({9}, 9));
    beremiz::resultado("unico elemento ausente", std::vector<int>{-1, -1},
                       intervalo_ocorrencias({9}, 5));
    beremiz::resultado("dois elementos iguais", std::vector<int>{0, 1},
                       intervalo_ocorrencias({3, 3}, 3));
    beremiz::resultado("dois elementos primeiro", std::vector<int>{0, 0},
                       intervalo_ocorrencias({3, 7}, 3));
    beremiz::resultado("dois elementos segundo", std::vector<int>{1, 1},
                       intervalo_ocorrencias({3, 7}, 7));
    beremiz::resultado("todos iguais", std::vector<int>{0, 4},
                       intervalo_ocorrencias({2, 2, 2, 2, 2}, 2));
    beremiz::resultado("alvo menor que todos", std::vector<int>{-1, -1},
                       intervalo_ocorrencias({1, 2, 3}, -5));
    beremiz::resultado("alvo maior que todos", std::vector<int>{-1, -1},
                       intervalo_ocorrencias({1, 2, 3}, 99));

    std::vector<int> pequeno(5000, 15);
    std::vector<int> grande(500000, 15);
    pequeno[0] = 1;
    pequeno.back() = 50;
    grande[0] = 1;
    grande.back() = 50;
    beremiz::escala("n=5000", 5000, [&pequeno]() { return intervalo_ocorrencias(pequeno, 15); });
    beremiz::escala("n=500000", 500000, [&grande]() { return intervalo_ocorrencias(grande, 15); });

    beremiz::finalizar();
    return 0;
}
