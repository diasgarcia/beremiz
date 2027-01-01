#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_12.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<std::string>& strs,
               const std::string& esperado) {
    const std::string obtido = longest_common_prefix(strs);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_12.cpp",
        8,
        {"longest_common_prefix"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, "");
    verificar("unica string", {"beremiz"}, "beremiz");
    verificar("unica string vazia", {""}, "");
    verificar("exemplo classico flower flow flight", {"flower", "flow", "flight"}, "fl");
    verificar("sem prefixo comum", {"dog", "racecar", "car"}, "");
    verificar("string menor no fim", {"ab", "a"}, "a");
    verificar("string vazia no meio zera prefixo", {"abc", "", "ab"}, "");
    verificar("todas strings identicas", {"igual", "igual", "igual"}, "igual");
    verificar("maiuscula e minuscula diferem", {"Bagda", "bagda"}, "");
    verificar("apenas espacos em comum", {"   a", "   b", "  c"}, "  ");
    verificar("divergencia apenas no ultimo caractere",
              {"pref_1", "pref_2", "pref_3"}, "pref_");

    const std::vector<std::string> original = {"carta", "caravana", "carro"};
    std::vector<std::string> entrada = original;
    const std::string res = longest_common_prefix(entrada);
    beremiz::resultado(
        "entrada preservada",
        "\"car\" | vetor: " + beremiz::formatar(original),
        beremiz::formatar(res) + " | vetor: " + beremiz::formatar(entrada)
    );

    const std::string base(20, 'a');
    std::vector<std::string> pequeno(100, base);
    std::vector<std::string> grande(1000, base);
    beremiz::escala("n=2000", 2000, [&pequeno]() { return longest_common_prefix(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return longest_common_prefix(grande); });

    beremiz::finalizar();
    return 0;
}
