#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/04_dois_ponteiros/exercicio_05.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& a,
               const std::vector<int>& b,
               const std::vector<int>& esperado) {
    const auto obtido = mesclar_ordenados(a, b);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/04_dois_ponteiros/exercicio_05.cpp",
        7,
        {"mesclar_ordenados"},
        "fundamentos"
    );

    verificar("ambos vazios", {}, {}, {});
    verificar("primeiro vazio", {}, {1, 2, 3}, {1, 2, 3});
    verificar("segundo vazio", {1, 2, 3}, {}, {1, 2, 3});
    verificar("um elemento em cada", {5}, {2}, {2, 5});
    verificar("intercalados", {1, 3, 5}, {2, 4, 6}, {1, 2, 3, 4, 5, 6});
    verificar("duplicados entre listas", {1, 2, 2}, {2, 3}, {1, 2, 2, 2, 3});
    verificar("todos de a menores que b", {1, 2}, {10, 20, 30}, {1, 2, 10, 20, 30});
    verificar("todos de b menores que a", {10, 20}, {1, 2, 3}, {1, 2, 3, 10, 20});
    verificar("valores negativos e zero", {-5, -1}, {-3, 0, 4}, {-5, -3, -1, 0, 4});
    verificar("todos iguais", {4, 4}, {4, 4, 4}, {4, 4, 4, 4, 4});

    std::vector<int> a_p(1000), b_p(1000);
    for (int i = 0; i < 1000; ++i) {
        a_p[i] = i * 2;
        b_p[i] = i * 2 + 1;
    }
    std::vector<int> a_g(10000), b_g(10000);
    for (int i = 0; i < 10000; ++i) {
        a_g[i] = i * 2;
        b_g[i] = i * 2 + 1;
    }
    beremiz::escala("n=2000", 2000, [&]() { return mesclar_ordenados(a_p, b_p); });
    beremiz::escala("n=20000", 20000, [&]() { return mesclar_ordenados(a_g, b_g); });

    beremiz::finalizar();
    return 0;
}
