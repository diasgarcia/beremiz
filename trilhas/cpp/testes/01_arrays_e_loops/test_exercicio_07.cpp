#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_07.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<long long>& registros,
               int esperado) {
    const int obtido = contar_mudancas(registros);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_07.cpp",
        4,
        {"contar_mudancas"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0);
    verificar("um elemento", {42}, 0);
    verificar("dois elementos iguais", {7, 7}, 0);
    verificar("dois elementos diferentes", {7, -7}, 1);
    verificar("todos iguais", {7, 7, 7, 7}, 0);
    verificar("todos diferentes em ordem crescente", {1, 2, 3, 4, 5}, 4);
    verificar("todos diferentes fora de ordem", {9, 3, 5, 1, 8}, 4);
    verificar("mudanca apenas no inicio", {1, 2, 2, 2}, 1);
    verificar("mudanca apenas no fim", {2, 2, 2, 1}, 1);
    verificar("pico isolado no meio gera duas mudancas", {4, 4, 9, 4, 4}, 2);
    verificar("mudancas nas duas pontas", {1, 2, 2, 2, 3}, 2);
    verificar("bloco de duplicados no meio", {1, 5, 5, 5, 2}, 2);
    verificar("alternancia total", {1, 2, 1, 2, 1, 2}, 5);
    verificar("onda sobe e desce", {1, 2, 3, 2, 1}, 4);
    verificar("todos negativos com mudancas", {-5, -2, -8, -1, -1}, 3);
    verificar("todos negativos iguais", {-3, -3, -3}, 0);
    verificar("todos zeros", {0, 0, 0, 0}, 0);
    verificar("zeros e nao zeros alternando", {0, 1, 0, -1, 0}, 4);
    verificar("negativos iguais separados por positivo", {-3, -3, 5, -3, -3}, 2);
    verificar("valores grandes alternando",
              {2'000'000'000'000LL, -2'000'000'000'000LL, 2'000'000'000'000LL}, 2);
    verificar("valores grandes com um bloco igual",
              {1'000'000'000'000LL, 1'000'000'000'000LL, 900'000'000'000LL, 900'000'000'000LL},
              1);
    verificar("valores nos limites de int alternando",
              {2'147'483'647LL, -2'147'483'648LL, 2'147'483'647LL}, 2);

    const std::vector<long long> original = {4, -2, -2, 7, 7, 4};
    std::vector<long long> entrada = original;
    const int mudancas = contar_mudancas(entrada);
    const std::string texto_obtido =
        std::to_string(mudancas) + " | vetor: " + beremiz::formatar(entrada);
    const std::string texto_esperado =
        "3 | vetor: " + beremiz::formatar(original);
    beremiz::resultado("entrada preservada", texto_esperado, texto_obtido);

    std::vector<long long> pequeno(2000);
    std::vector<long long> grande(20000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = (i % 7) - 3;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = (i % 7) - 3;
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return contar_mudancas(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return contar_mudancas(grande); });

    beremiz::finalizar();
    return 0;
}
