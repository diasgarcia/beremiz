#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_04.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<long long>& codigos,
               long long procurado, bool esperado) {
    const bool obtido = existe_no_manifesto(codigos, procurado);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_04.cpp",
        4,
        {"existe_no_manifesto"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 7, false);
    verificar("um elemento igual ao alvo", {42}, 42, true);
    verificar("um elemento diferente do alvo", {42}, 7, false);
    verificar("alvo no inicio", {9, 3, 5, 1, 8}, 9, true);
    verificar("alvo no meio", {9, 3, 5, 1, 8}, 5, true);
    verificar("alvo no fim", {9, 3, 5, 1, 8}, 8, true);
    verificar("alvo ausente", {9, 3, 5, 1, 8}, 4, false);
    verificar("alvo ausente entre presentes", {10, 20, 30}, 25, false);
    verificar("alvo duplicado em varias posicoes", {6, 2, 6, 2, 6}, 6, true);
    verificar("todos iguais ao alvo", {-4, -4, -4, -4}, -4, true);
    verificar("todos iguais com alvo diferente", {7, 7, 7}, 8, false);
    verificar("todos negativos com alvo presente", {-5, -2, -8, -1}, -8, true);
    verificar("todos negativos com alvo ausente", {-5, -2, -8, -1}, -4, false);
    verificar("todos zeros com alvo zero", {0, 0, 0, 0}, 0, true);
    verificar("todos zeros com alvo diferente", {0, 0, 0}, 1, false);
    verificar("zero ausente em vetor de negativos", {-3, -2, -1}, 0, false);
    verificar("alvo no inicio e repetido no fim", {12, 5, 5, 12}, 12, true);
    verificar("alvo presente entre valores grandes alem de int",
              {-3'000'000'000LL, 1'000'000'000'000LL, 3'000'000'000LL},
              1'000'000'000'000LL, true);
    verificar("alvo ausente entre valores grandes alem de int",
              {-3'000'000'000LL, 3'000'000'000LL}, 4'000'000'000LL, false);
    verificar("negativo grande ausente entre negativos grandes",
              {-9'000'000'000'000LL, -8'000'000'000'000LL}, -8'500'000'000'000LL, false);

    const std::vector<long long> original = {4, -2, 0, 7};
    std::vector<long long> entrada = original;
    const bool obtido = existe_no_manifesto(entrada, 0);
    const std::string texto_obtido =
        beremiz::formatar(obtido) + " | vetor: " + beremiz::formatar(entrada);
    const std::string texto_esperado =
        beremiz::formatar(true) + " | vetor: " + beremiz::formatar(original);
    beremiz::resultado("entrada preservada", texto_esperado, texto_obtido);

    std::vector<long long> pequeno(2000);
    std::vector<long long> grande(20000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = (i % 5) - 2;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = (i % 5) - 2;
    }
    pequeno[1000] = 999'999;
    grande[10000] = 999'999;
    beremiz::escala("n=2000 alvo no meio", 2000,
                    [&pequeno]() { return existe_no_manifesto(pequeno, 999'999); });
    beremiz::escala("n=20000 alvo no meio", 20000,
                    [&grande]() { return existe_no_manifesto(grande, 999'999); });
    beremiz::escala("n=2000 alvo ausente", 2000,
                    [&pequeno]() { return existe_no_manifesto(pequeno, 7); });
    beremiz::escala("n=20000 alvo ausente", 20000,
                    [&grande]() { return existe_no_manifesto(grande, 7); });

    beremiz::finalizar();
    return 0;
}
