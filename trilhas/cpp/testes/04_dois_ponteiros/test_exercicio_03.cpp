#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/04_dois_ponteiros/exercicio_03.cpp"

namespace {

void verificar(const std::string& caso,
               std::vector<int> nums,
               int valor,
               const std::vector<int>& esperado) {
    const int k = remover_ocorrencias_in_place(nums, valor);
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
        "exercicios/04_dois_ponteiros/exercicio_03.cpp",
        5,
        {"remover_ocorrencias_in_place"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0, {});
    verificar("unico elemento removido", {5}, 5, {});
    verificar("unico elemento mantido", {5}, 3, {5});
    verificar("alvo nas extremidades", {3, 2, 2, 3}, 3, {2, 2});
    verificar("ordem relativa preservada",
              {0, 1, 2, 2, 3, 0, 4, 2}, 2, {0, 1, 3, 0, 4});
    verificar("todos iguais ao alvo", {7, 7, 7, 7}, 7, {});
    verificar("nenhum igual ao alvo", {1, 2, 3, 4}, 9, {1, 2, 3, 4});
    verificar("todos negativos removendo um", {-3, -1, -3, -2}, -3, {-1, -2});
    verificar("remover zeros", {0, 0, 4, 0, 5, 0}, 0, {4, 5});
    verificar("duplicados consecutivos no inicio e fim",
              {2, 2, 1, 3, 2, 2}, 2, {1, 3});

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = i % 3;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = i % 3;
    }
    beremiz::escala("n=2000", 2000, [&]() {
        auto copia = pequeno;
        return remover_ocorrencias_in_place(copia, 0);
    });
    beremiz::escala("n=20000", 20000, [&]() {
        auto copia = grande;
        return remover_ocorrencias_in_place(copia, 0);
    });

    beremiz::finalizar();
    return 0;
}
