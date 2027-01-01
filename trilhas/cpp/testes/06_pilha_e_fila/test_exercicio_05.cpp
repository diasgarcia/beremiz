#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/06_pilha_e_fila/exercicio_05.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<std::string>& tokens,
               long long esperado) {
    const long long obtido = avaliar_rpn(tokens);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/06_pilha_e_fila/exercicio_05.cpp",
        7,
        {"avaliar_rpn"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 0);
    verificar("unico numero positivo", {"42"}, 42);
    verificar("unico numero negativo", {"-17"}, -17);
    verificar("exemplo leetcode 1", {"2", "1", "+", "3", "*"}, 9);
    verificar("exemplo leetcode 2", {"4", "13", "5", "/", "+"}, 6);
    verificar("exemplo leetcode 3",
              {"10", "6", "9", "3", "+", "-11", "*", "/", "*", "17", "+", "5", "+"},
              22);
    verificar("ordem da subtracao esquerda menos direita", {"10", "3", "-"}, 7);
    verificar("subtracao com resultado negativo", {"3", "10", "-"}, -7);
    verificar("divisao truncada para zero com negativo", {"-7", "2", "/"}, -3);
    verificar("divisao de positivo por negativo maior", {"6", "-132", "/"}, 0);
    verificar("multiplicacao em long long",
              {"1000000", "1000000", "*", "5", "+"}, 1'000'000'000'005LL);

    std::vector<std::string> pequeno;
    pequeno.reserve(4001);
    pequeno.push_back("1");
    for (int i = 0; i < 2000; ++i) {
        pequeno.push_back("2");
        pequeno.push_back("+");
    }
    std::vector<std::string> grande;
    grande.reserve(40001);
    grande.push_back("1");
    for (int i = 0; i < 20000; ++i) {
        grande.push_back("2");
        grande.push_back("+");
    }
    beremiz::escala("n=4001", 4001, [&pequeno]() {
        return avaliar_rpn(pequeno);
    });
    beremiz::escala("n=40001", 40001, [&grande]() {
        return avaliar_rpn(grande);
    });

    beremiz::finalizar();
    return 0;
}
