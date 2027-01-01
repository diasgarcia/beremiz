#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_07.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& a,
               const std::string& b,
               const std::string& esperado) {
    const std::string obtido = prefixo_comum_duas_palavras(a, b);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_07.cpp",
        6,
        {"prefixo_comum_duas_palavras"},
        "fundamentos"
    );

    verificar("ambas vazias", "", "", "");
    verificar("primeira vazia", "", "abc", "");
    verificar("segunda vazia", "abc", "", "");
    verificar("um caractere igual", "a", "a", "a");
    verificar("um caractere diferente", "a", "b", "");
    verificar("primeira eh prefixo da segunda", "flor", "floresta", "flor");
    verificar("segunda eh prefixo da primeira", "floresta", "flor", "flor");
    verificar("prefixo parcial", "caravana", "carta", "car");
    verificar("sem prefixo comum", "sol", "lua", "");
    verificar("maiuscula e minuscula diferem", "Bagda", "bagda", "");
    verificar("strings identicas", "beremiz", "beremiz", "beremiz");
    verificar("espacos e pontuacao no prefixo", "  a, b!", "  a, c?", "  a, ");

    const std::string orig_a = "algebrista";
    const std::string orig_b = "algoritmo";
    std::string in_a = orig_a;
    std::string in_b = orig_b;
    const std::string res = prefixo_comum_duas_palavras(in_a, in_b);
    beremiz::resultado(
        "entradas preservadas",
        "\"alg\" | a: " + beremiz::formatar(orig_a) + " | b: " + beremiz::formatar(orig_b),
        beremiz::formatar(res) + " | a: " + beremiz::formatar(in_a) + " | b: " + beremiz::formatar(in_b)
    );

    std::string p1(2000, 'x');
    std::string p2(2000, 'x');
    p2[1999] = 'y';
    std::string g1(20000, 'x');
    std::string g2(20000, 'x');
    g2[19999] = 'y';
    beremiz::escala("n=2000", 2000, [&p1, &p2]() { return prefixo_comum_duas_palavras(p1, p2); });
    beremiz::escala("n=20000", 20000, [&g1, &g2]() { return prefixo_comum_duas_palavras(g1, g2); });

    beremiz::finalizar();
    return 0;
}
