#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/07_busca_binaria/exercicio_03.cpp"

int main() {
    beremiz::iniciar(
        "exercicios/07_busca_binaria/exercicio_03.cpp",
        5,
        {"encontrar_primeiro_maior_ou_igual"},
        "fundamentos"
    );

    beremiz::resultado("vetor vazio", 0, encontrar_primeiro_maior_ou_igual({}, 5));
    beremiz::resultado("unico elemento igual", 0, encontrar_primeiro_maior_ou_igual({8}, 8));
    beremiz::resultado("unico elemento maior", 0, encontrar_primeiro_maior_ou_igual({8}, 3));
    beremiz::resultado("unico elemento menor", 1, encontrar_primeiro_maior_ou_igual({8}, 12));
    beremiz::resultado("dois elementos no meio", 1, encontrar_primeiro_maior_ou_igual({1, 5}, 3));
    beremiz::resultado("duplicados no meio", 1, encontrar_primeiro_maior_ou_igual({2, 4, 4, 4, 9}, 4));
    beremiz::resultado("entre duplicados e proximo", 4, encontrar_primeiro_maior_ou_igual({2, 4, 4, 4, 9}, 5));
    beremiz::resultado("todos iguais alvo igual", 0, encontrar_primeiro_maior_ou_igual({5, 5, 5, 5}, 5));
    beremiz::resultado("todos iguais alvo menor", 0, encontrar_primeiro_maior_ou_igual({5, 5, 5, 5}, 4));
    beremiz::resultado("todos iguais alvo maior", 4, encontrar_primeiro_maior_ou_igual({5, 5, 5, 5}, 6));
    beremiz::resultado("alvo menor que todos", 0, encontrar_primeiro_maior_ou_igual({-5, 0, 10}, -100));
    beremiz::resultado("alvo maior que todos", 3, encontrar_primeiro_maior_ou_igual({-5, 0, 10}, 100));

    std::vector<int> pequeno(5000);
    std::vector<int> grande(500000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = i / 4;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = i / 4;
    }
    beremiz::escala("n=5000", 5000, [&pequeno]() {
        return encontrar_primeiro_maior_ou_igual(pequeno, 900);
    });
    beremiz::escala("n=500000", 500000, [&grande]() {
        return encontrar_primeiro_maior_ou_igual(grande, 90000);
    });

    beremiz::finalizar();
    return 0;
}
