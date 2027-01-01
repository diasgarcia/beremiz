#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_12.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& nums,
               long long k,
               long long esperado) {
    const long long obtido = contar_subarrays_soma_k(nums, k);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_12.cpp",
        6,
        {"contar_subarrays_soma_k"},
        "fundamentos"
    );

    verificar("vetor vazio com k zero", {}, 0, 0);
    verificar("unico elemento igual a k", {5}, 5, 1);
    verificar("unico elemento diferente de k", {5}, 3, 0);
    verificar("caso classico uns", {1, 1, 1}, 2, 2);
    verificar("dois subarrays distintos", {1, 2, 3}, 3, 2);
    verificar("zeros multiplos com k zero", {0, 0, 0}, 0, 6);
    verificar("zeros e negativos com k zero", {1, -1, 0}, 0, 3);
    verificar("negativos com k zero", {-1, -1, 1}, 0, 1);
    verificar("todos negativos com k negativo", {-2, -3, -2}, -5, 2);
    verificar("subarray completo igual a k", {2, 4, 6}, 12, 1);
    verificar("sem solucao", {2, 4, 6}, 5, 0);
    verificar("valores grandes sem overflow",
              {1'000'000'000, 1'000'000'000, 1'000'000'000},
              3'000'000'000LL,
              1);

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = (i % 5) - 2;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = (i % 5) - 2;
    }
    beremiz::escala("n=2000", 2000, [&]() {
        return contar_subarrays_soma_k(pequeno, 3);
    });
    beremiz::escala("n=20000", 20000, [&]() {
        return contar_subarrays_soma_k(grande, 3);
    });

    beremiz::finalizar();
    return 0;
}
