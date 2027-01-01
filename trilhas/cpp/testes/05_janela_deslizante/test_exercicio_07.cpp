#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/05_janela_deslizante/exercicio_07.cpp"

namespace {

void verificar(const std::string& caso, const std::string& texto,
               int esperado) {
    const int obtido = maior_substring_sem_repeticao(texto);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/05_janela_deslizante/exercicio_07.cpp",
        6,
        {"maior_substring_sem_repeticao"},
        "fundamentos"
    );

    verificar("string vazia", "", 0);
    verificar("unico caractere", "z", 1);
    verificar("todos caracteres iguais", "bbbbb", 1);
    verificar("todos caracteres unicos", "abcdefg", 7);
    verificar("exemplo abcabcbb", "abcabcbb", 3);
    verificar("exemplo pwwkew", "pwwkew", 3);
    verificar("armadilha abba sem retroceder esquerda", "abba", 2);
    verificar("resposta no inicio", "abcdbbbb", 4);
    verificar("resposta encostada no final", "aaabcdef", 6);
    verificar("espacos e simbolos ascii", "a b!c@a b", 6);
    verificar("repeticao distante dvdf", "dvdf", 3);

    std::string pequeno(4000, 'a');
    std::string grande(40000, 'a');
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = static_cast<char>('a' + (i % 26));
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = static_cast<char>('a' + (i % 26));
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return maior_substring_sem_repeticao(pequeno);
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return maior_substring_sem_repeticao(grande);
    });

    beremiz::finalizar();
    return 0;
}
