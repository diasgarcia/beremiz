#include <string>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/01_arrays_e_loops/exercicio_05.cpp"

namespace {

std::string texto_par(int primeira, int ultima) {
    return "{" + std::to_string(primeira) + ", " + std::to_string(ultima) + "}";
}

void verificar(const std::string& caso, const std::vector<long long>& codigos,
               long long alvo, int primeira_esperada, int ultima_esperada) {
    const auto [primeira, ultima] = primeira_e_ultima_posicao(codigos, alvo);
    beremiz::resultado(caso, texto_par(primeira_esperada, ultima_esperada),
                       texto_par(primeira, ultima));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/01_arrays_e_loops/exercicio_05.cpp",
        6,
        {"primeira_e_ultima_posicao"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 7, -1, -1);
    verificar("um elemento igual ao alvo", {42}, 42, 0, 0);
    verificar("um elemento diferente do alvo", {42}, 7, -1, -1);
    verificar("alvo no inicio", {9, 3, 5, 1, 8}, 9, 0, 0);
    verificar("alvo no meio", {9, 3, 5, 1, 8}, 5, 2, 2);
    verificar("alvo no fim", {9, 3, 5, 1, 8}, 8, 4, 4);
    verificar("alvo ausente", {9, 3, 5, 1, 8}, 4, -1, -1);
    verificar("alvo repetido no inicio e no fim", {6, 2, 6, 2, 6}, 6, 0, 4);
    verificar("alvo repetido em duas posicoes internas", {6, 2, 6, 2, 6}, 2, 1, 3);
    verificar("alvo repetido em bloco no meio", {1, 4, 4, 4, 2}, 4, 1, 3);
    verificar("todos iguais ao alvo", {7, 7, 7, 7}, 7, 0, 3);
    verificar("todos iguais com alvo ausente", {7, 7, 7, 7}, 8, -1, -1);
    verificar("todos diferentes com alvo no inicio", {1, 2, 3, 4, 5}, 1, 0, 0);
    verificar("todos diferentes com alvo no fim", {1, 2, 3, 4, 5}, 5, 4, 4);
    verificar("todos diferentes com alvo ausente", {1, 2, 3, 4, 5}, 6, -1, -1);
    verificar("todos negativos com alvo repetido", {-5, -2, -8, -1, -2}, -2, 1, 4);
    verificar("todos negativos com alvo ausente", {-5, -2, -8, -1}, -4, -1, -1);
    verificar("todos zeros com alvo zero", {0, 0, 0}, 0, 0, 2);
    verificar("todos zeros com alvo ausente", {0, 0, 0}, 1, -1, -1);
    verificar("zero repetido entre negativos e positivos", {-3, 0, 5, 0, -1}, 0, 1, 3);
    verificar("alvo grande repetido alem de int",
              {-3'000'000'000LL, 1'000'000'000'000LL, -3'000'000'000LL, 3'000'000'000LL},
              -3'000'000'000LL, 0, 2);
    verificar("alvo grande ausente alem de int",
              {-3'000'000'000LL, 3'000'000'000LL}, 4'000'000'000LL, -1, -1);
    verificar("negativo grande repetido alem de int",
              {-9'000'000'000'000LL, -8'000'000'000'000LL, -9'000'000'000'000LL},
              -9'000'000'000'000LL, 0, 2);

    const std::vector<long long> original = {4, -2, 0, 7, -2};
    std::vector<long long> entrada = original;
    const auto [primeira, ultima] = primeira_e_ultima_posicao(entrada, -2);
    const std::string obtido =
        texto_par(primeira, ultima) + " | vetor: " + beremiz::formatar(entrada);
    const std::string esperado =
        texto_par(1, 4) + " | vetor: " + beremiz::formatar(original);
    beremiz::resultado("entrada preservada", esperado, obtido);

    std::vector<long long> pequeno(2000);
    std::vector<long long> grande(20000);
    for (int i = 0; i < static_cast<int>(pequeno.size()); ++i) {
        pequeno[i] = (i % 5) - 2;
    }
    for (int i = 0; i < static_cast<int>(grande.size()); ++i) {
        grande[i] = (i % 5) - 2;
    }
    pequeno[10] = 999'999;
    pequeno[1990] = 999'999;
    grande[10] = 999'999;
    grande[19990] = 999'999;
    beremiz::escala("n=2000 alvo repetido no inicio e perto do fim", 2000,
                    [&pequeno]() { return primeira_e_ultima_posicao(pequeno, 999'999); });
    beremiz::escala("n=20000 alvo repetido no inicio e perto do fim", 20000,
                    [&grande]() { return primeira_e_ultima_posicao(grande, 999'999); });
    beremiz::escala("n=2000 alvo ausente", 2000,
                    [&pequeno]() { return primeira_e_ultima_posicao(pequeno, 7); });
    beremiz::escala("n=20000 alvo ausente", 20000,
                    [&grande]() { return primeira_e_ultima_posicao(grande, 7); });

    beremiz::finalizar();
    return 0;
}
