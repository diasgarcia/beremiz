#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/08_recursao_e_backtracking/exercicio_04.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/08_recursao_e_backtracking/exercicio_04.cpp",
        5,
        {"contar_recursivo", "contar_subconjuntos_com_soma"},
        "fundamentos"
    );

    beremiz::resultado("vetor vazio alvo zero", 1, contar_subconjuntos_com_soma({}, 0));
    beremiz::resultado("vetor vazio alvo positivo", 0, contar_subconjuntos_com_soma({}, 5));
    beremiz::resultado("unico elemento igual ao alvo", 1, contar_subconjuntos_com_soma({7}, 7));
    beremiz::resultado("unico elemento diferente do alvo", 0, contar_subconjuntos_com_soma({7}, 3));
    beremiz::resultado("unico elemento zero alvo zero", 2, contar_subconjuntos_com_soma({0}, 0));
    beremiz::resultado("caso classico", 2, contar_subconjuntos_com_soma({1, 2, 3}, 3));
    beremiz::resultado("sem combinacao valida", 0, contar_subconjuntos_com_soma({2, 4, 6}, 5));
    beremiz::resultado("elementos duplicados", 3, contar_subconjuntos_com_soma({2, 2, 2}, 4));
    beremiz::resultado("com numeros negativos", 2, contar_subconjuntos_com_soma({-1, 1, 2}, 1));
    beremiz::resultado("todos zeros alvo zero", 8, contar_subconjuntos_com_soma({0, 0, 0}, 0));

    std::vector<int> pequeno(12, 1);
    std::vector<int> medio(16, 1);
    beremiz::escala("n=12", 12, [&pequeno]() { return contar_subconjuntos_com_soma(pequeno, 6); });
    beremiz::escala("n=16", 16, [&medio]() { return contar_subconjuntos_com_soma(medio, 8); });

    beremiz::finalizar();
    return 0;
}
