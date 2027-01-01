#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_04.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<std::string>& palavras,
               const std::string& esperado) {
    const std::string obtido = palavra_mais_frequente(palavras);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_04.cpp",
        7,
        {"palavra_mais_frequente"},
        "fundamentos"
    );

    verificar("lista vazia", {}, "");
    verificar("unico elemento", {"cardamomo"}, "cardamomo");
    verificar("vencedor claro", {"canela", "cravo", "canela"}, "canela");
    verificar("empate escolhe primeira ocorrencia",
              {"noz", "anis", "noz", "anis"}, "noz");
    verificar("todos distintos escolhe primeiro",
              {"pimenta", "gengibre", "cominho"}, "pimenta");
    verificar("todos iguais", {"mirra", "mirra", "mirra"}, "mirra");
    verificar("vencedor aparece no final",
              {"a", "b", "c", "b", "a", "b"}, "b");
    verificar("diferencia maiusculas e minusculas",
              {"Rosa", "rosa", "rosa"}, "rosa");
    verificar("strings vazias como chaves", {"", "x", ""}, "");
    verificar("empate entre segunda e terceira",
              {"primeiro", "beta", "alfa", "alfa", "beta"}, "beta");

    std::vector<std::string> pequeno(2000);
    std::vector<std::string> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = "item_" + std::to_string(i % 50);
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = "item_" + std::to_string(i % 500);
    }
    beremiz::escala("n=2000", 2000, [&]() { return palavra_mais_frequente(pequeno); });
    beremiz::escala("n=20000", 20000, [&]() { return palavra_mais_frequente(grande); });

    beremiz::finalizar();
    return 0;
}
