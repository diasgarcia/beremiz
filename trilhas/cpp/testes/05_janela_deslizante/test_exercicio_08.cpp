#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/05_janela_deslizante/exercicio_08.cpp"

namespace {

void verificar(const std::string& caso, const std::string& texto, int k,
               int esperado) {
    const int obtido = maior_substring_apos_substituicoes(texto, k);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/05_janela_deslizante/exercicio_08.cpp",
        7,
        {"maior_substring_apos_substituicoes"},
        "fundamentos"
    );

    verificar("string vazia", "", 2, 0);
    verificar("unico caractere com k zero", "A", 0, 1);
    verificar("exemplo classico ABAB k=2", "ABAB", 2, 4);
    verificar("exemplo classico AABABBA k=1", "AABABBA", 1, 4);
    verificar("todos iguais com k zero", "AAAAA", 0, 5);
    verificar("todos unicos com k zero", "ABCDEF", 0, 1);
    verificar("todos unicos com k=2", "ABCDEF", 2, 3);
    verificar("k maior que tamanho", "ABCDE", 10, 5);
    verificar("k igual a tamanho", "ABCA", 4, 4);
    verificar("resposta no inicio", "AAABCCC", 1, 4);
    verificar("resposta encostada no final", "XYZBBBABB", 1, 6);

    std::string pequeno(4000, 'A');
    std::string grande(40000, 'A');
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = static_cast<char>('A' + (i % 5));
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = static_cast<char>('A' + (i % 5));
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return maior_substring_apos_substituicoes(pequeno, 50);
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return maior_substring_apos_substituicoes(grande, 50);
    });

    beremiz::finalizar();
    return 0;
}
