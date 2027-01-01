#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/04_dois_ponteiros/exercicio_06.cpp"

namespace {

void verificar(const std::string& caso,
               std::vector<int> nums,
               const std::vector<int>& esperado) {
    const int k = remover_duplicados_ordenado(nums);
    std::vector<int> prefixo;
    if (k >= 0 && static_cast<std::size_t>(k) <= nums.size()) {
        prefixo.assign(nums.begin(), nums.begin() + k);
    }
    const std::string esp_str =
        std::to_string(esperado.size()) + " | " + beremiz::formatar(esperado);
    const std::string obt_str =
        std::to_string(k) + " | " + beremiz::formatar(prefixo);
    beremiz::resultado(caso, esp_str, obt_str);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/04_dois_ponteiros/exercicio_06.cpp",
        6,
        {"remover_duplicados_ordenado"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, {});
    verificar("unico elemento", {7}, {7});
    verificar("dois elementos iguais", {3, 3}, {3});
    verificar("dois elementos distintos", {3, 5}, {3, 5});
    verificar("duplicados no inicio", {1, 1, 2}, {1, 2});
    verificar("exemplo classico com varios grupos",
              {0, 0, 1, 1, 1, 2, 2, 3, 3, 4}, {0, 1, 2, 3, 4});
    verificar("todos iguais", {5, 5, 5, 5}, {5});
    verificar("todos distintos", {1, 2, 3, 4, 5}, {1, 2, 3, 4, 5});
    verificar("negativos e zeros repetidos",
              {-5, -5, -2, 0, 0, 0, 4, 4}, {-5, -2, 0, 4});
    verificar("duplicados apenas no final", {1, 2, 3, 9, 9, 9}, {1, 2, 3, 9});

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = i / 3;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = i / 3;
    }
    beremiz::escala("n=2000", 2000, [&]() {
        auto copia = pequeno;
        return remover_duplicados_ordenado(copia);
    });
    beremiz::escala("n=20000", 20000, [&]() {
        auto copia = grande;
        return remover_duplicados_ordenado(copia);
    });

    beremiz::finalizar();
    return 0;
}
