#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/07_busca_binaria/exercicio_05.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/07_busca_binaria/exercicio_05.cpp",
        5,
        {"buscar_limite_esquerdo", "buscar_limite_direito", "contar_ocorrencias"},
        "fundamentos"
    );

    beremiz::resultado("vetor vazio", 0, contar_ocorrencias({}, 3));
    beremiz::resultado("unico elemento encontrado", 1, contar_ocorrencias({9}, 9));
    beremiz::resultado("unico elemento ausente", 0, contar_ocorrencias({9}, 4));
    beremiz::resultado("dois elementos iguais", 2, contar_ocorrencias({4, 4}, 4));
    beremiz::resultado("dois elementos distintos", 1, contar_ocorrencias({4, 8}, 8));
    beremiz::resultado("bloco no meio", 3, contar_ocorrencias({1, 2, 2, 2, 3, 4}, 2));
    beremiz::resultado("bloco no inicio", 3, contar_ocorrencias({-5, -5, -5, 0, 2}, -5));
    beremiz::resultado("bloco no final", 2, contar_ocorrencias({-5, 0, 2, 9, 9}, 9));
    beremiz::resultado("todos iguais", 5, contar_ocorrencias({7, 7, 7, 7, 7}, 7));
    beremiz::resultado("alvo menor que todos", 0, contar_ocorrencias({1, 2, 3}, -10));
    beremiz::resultado("alvo maior que todos", 0, contar_ocorrencias({1, 2, 3}, 10));
    beremiz::resultado("alvo entre elementos", 0, contar_ocorrencias({1, 3, 5, 7}, 4));

    std::vector<int> pequeno(5000, 42);
    std::vector<int> grande(500000, 42);
    pequeno[0] = 10;
    pequeno.back() = 99;
    grande[0] = 10;
    grande.back() = 99;
    beremiz::escala("n=5000", 5000, [&pequeno]() { return contar_ocorrencias(pequeno, 42); });
    beremiz::escala("n=500000", 500000, [&grande]() { return contar_ocorrencias(grande, 42); });

    beremiz::finalizar();
    return 0;
}
