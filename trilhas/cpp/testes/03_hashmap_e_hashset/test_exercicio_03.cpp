#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_03.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& primeira,
               const std::vector<int>& segunda,
               const std::vector<int>& esperado) {
    const std::vector<int> obtido = intersecao_unica(primeira, segunda);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_03.cpp",
        7,
        {"intersecao_unica"},
        "fundamentos"
    );

    verificar("ambos vazios", {}, {}, {});
    verificar("primeira vazia", {}, {1, 2, 3}, {});
    verificar("segunda vazia", {1, 2, 3}, {}, {});
    verificar("unico elemento comum", {7}, {7}, {7});
    verificar("unico elemento distinto", {7}, {8}, {});
    verificar("duplicados em ambas", {1, 2, 2, 1}, {2, 2}, {2});
    verificar("ordem da segunda preservada", {4, 9, 5}, {9, 4, 9, 8, 4}, {9, 4});
    verificar("sem intersecao", {1, 2, 3}, {4, 5, 6}, {});
    verificar("todos iguais", {5, 5, 5}, {5, 5}, {5});
    verificar("negativos e zeros", {-3, 0, 5, 0}, {0, -3, 0, 9}, {0, -3});
    verificar("tamanhos muito diferentes", {10, 20, 30, 40, 50}, {30}, {30});

    std::vector<int> a_p(2000), b_p(2000);
    for (int i = 0; i < 2000; ++i) {
        a_p[i] = i;
        b_p[i] = i + 1000;
    }
    std::vector<int> a_g(20000), b_g(20000);
    for (int i = 0; i < 20000; ++i) {
        a_g[i] = i;
        b_g[i] = i + 10000;
    }
    beremiz::escala("n=2000", 2000, [&]() { return intersecao_unica(a_p, b_p); });
    beremiz::escala("n=20000", 20000, [&]() { return intersecao_unica(a_g, b_g); });

    beremiz::finalizar();
    return 0;
}
