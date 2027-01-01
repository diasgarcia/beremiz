#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/07_busca_binaria/exercicio_04.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/07_busca_binaria/exercicio_04.cpp",
        5,
        {"posicao_de_insercao"},
        "fundamentos"
    );

    beremiz::resultado("alvo presente no meio", 2, posicao_de_insercao({1, 3, 5, 6}, 5));
    beremiz::resultado("inserir no meio", 1, posicao_de_insercao({1, 3, 5, 6}, 2));
    beremiz::resultado("inserir no final", 4, posicao_de_insercao({1, 3, 5, 6}, 7));
    beremiz::resultado("inserir no inicio", 0, posicao_de_insercao({1, 3, 5, 6}, 0));
    beremiz::resultado("vetor vazio", 0, posicao_de_insercao({}, 42));
    beremiz::resultado("unico elemento igual", 0, posicao_de_insercao({10}, 10));
    beremiz::resultado("unico elemento inserir antes", 0, posicao_de_insercao({10}, 5));
    beremiz::resultado("unico elemento inserir depois", 1, posicao_de_insercao({10}, 15));
    beremiz::resultado("dois elementos no meio", 1, posicao_de_insercao({-10, 10}, 0));
    beremiz::resultado("alvo na primeira posicao", 0, posicao_de_insercao({-5, -2, 0, 4}, -5));
    beremiz::resultado("alvo na ultima posicao", 3, posicao_de_insercao({-5, -2, 0, 4}, 4));

    std::vector<int> pequeno(5000);
    std::vector<int> grande(500000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = i * 3;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = i * 3;
    }
    beremiz::escala("n=5000", 5000, [&pequeno]() { return posicao_de_insercao(pequeno, 7501); });
    beremiz::escala("n=500000", 500000, [&grande]() { return posicao_de_insercao(grande, 750001); });

    beremiz::finalizar();
    return 0;
}
