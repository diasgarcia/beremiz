#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/05_janela_deslizante/exercicio_06.cpp"

namespace {

void verificar(const std::string& caso, const std::string& texto, int k,
               int esperado) {
    const int obtido = maior_substring_com_k_distintos(texto, k);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/05_janela_deslizante/exercicio_06.cpp",
        9,
        {"maior_substring_com_k_distintos"},
        "fundamentos"
    );

    verificar("string vazia", "", 2, 0);
    verificar("k zero", "abc", 0, 0);
    verificar("k negativo", "abc", -1, 0);
    verificar("k maior que tamanho", "abcdef", 10, 6);
    verificar("k igual a 1 todos iguais", "aaaaa", 1, 5);
    verificar("k igual a 1 todos unicos", "abcdef", 1, 1);
    verificar("exemplo classico eceba", "eceba", 2, 3);
    verificar("exemplo araaci", "araaci", 2, 4);
    verificar("exemplo cbbebi", "cbbebi", 3, 5);
    verificar("resposta encostada no final", "xyzabbbbbb", 2, 7);
    verificar("sensivel a maiusculas e espacos", "AaAa  !!", 2, 4);

    std::string pequeno(4000, 'a');
    std::string grande(40000, 'a');
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = static_cast<char>('a' + (i % 10));
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = static_cast<char>('a' + (i % 10));
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return maior_substring_com_k_distintos(pequeno, 4);
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return maior_substring_com_k_distintos(grande, 4);
    });

    beremiz::finalizar();
    return 0;
}
