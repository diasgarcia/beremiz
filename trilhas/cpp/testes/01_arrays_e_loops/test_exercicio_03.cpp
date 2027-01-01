#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_03.cpp"

namespace {

std::string texto_par(long long menor, long long maior) {
    return "{" + std::to_string(menor) + ", " + std::to_string(maior) + "}";
}

void verificar(const std::string& caso, const std::vector<long long>& leituras,
               long long menor_esperado, long long maior_esperado) {
    const auto [menor, maior] = menor_e_maior(leituras);
    beremiz::resultado(caso, texto_par(menor_esperado, maior_esperado),
                       texto_par(menor, maior));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_03.cpp",
        6,
        {"menor_e_maior"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0, 0);
    verificar("um elemento positivo", {42}, 42, 42);
    verificar("um elemento negativo", {-42}, -42, -42);
    verificar("um elemento zero", {0}, 0, 0);
    verificar("todos negativos", {-5, -2, -8, -1}, -8, -1);
    verificar("todos negativos de inverno rigoroso", {-12, -30, -4, -18, -27}, -30, -4);
    verificar("todos zeros", {0, 0, 0, 0}, 0, 0);
    verificar("todos iguais positivos", {7, 7, 7, 7}, 7, 7);
    verificar("todos iguais negativos", {-3, -3, -3}, -3, -3);
    verificar("misto com zeros", {-2, 0, 5, 0, -1, 9}, -2, 9);
    verificar("minimo no inicio e maximo no fim", {-10, 3, 7, 20}, -10, 20);
    verificar("maximo no inicio e minimo no fim", {20, 7, 3, -10}, -10, 20);
    verificar("extremos no meio", {4, -9, 15, 2, -4}, -9, 15);
    verificar("duplicados nos extremos", {-5, 9, -5, 9, 0}, -5, 9);
    verificar("valores grandes alem de int",
              {-3'000'000'000LL, 3'000'000'000LL, -1'000'000'000'000LL, 1'000'000'000'000LL},
              -1'000'000'000'000LL, 1'000'000'000'000LL);
    verificar("extremos negativos alem de int",
              {-3'000'000'000LL, -2'999'999'999LL, -4'000'000'000LL},
              -4'000'000'000LL, -2'999'999'999LL);

    const std::vector<long long> original = {4, -2, 0, 7, -9};
    std::vector<long long> entrada = original;
    const auto [menor, maior] = menor_e_maior(entrada);
    const std::string obtido =
        texto_par(menor, maior) + " | vetor: " + beremiz::formatar(entrada);
    const std::string esperado =
        texto_par(-9, 7) + " | vetor: " + beremiz::formatar(original);
    beremiz::resultado("entrada preservada", esperado, obtido);

    std::vector<long long> pequeno(2000);
    std::vector<long long> grande(20000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = static_cast<long long>(i % 7) * 1000 - 3000;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = static_cast<long long>(i % 7) * 1000 - 3000;
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return menor_e_maior(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return menor_e_maior(grande); });

    beremiz::finalizar();
    return 0;
}
