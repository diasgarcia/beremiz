#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_08.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& a,
               const std::string& b,
               bool esperado) {
    const bool obtido = sao_anagramas_minusculos(a, b);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_08.cpp",
        7,
        {"sao_anagramas_minusculos"},
        "fundamentos"
    );

    verificar("ambas vazias", "", "", true);
    verificar("uma vazia outra nao", "", "a", false);
    verificar("um caractere igual", "z", "z", true);
    verificar("um caractere diferente", "a", "z", false);
    verificar("anagrama classico curto", "roma", "amor", true);
    verificar("anagrama classico medio", "anagram", "nagaram", true);
    verificar("mesmo tamanho nao anagrama", "rat", "car", false);
    verificar("mesmo conjunto de letras frequencias diferentes", "aab", "abb", false);
    verificar("tamanhos diferentes", "abc", "abcd", false);
    verificar("todos caracteres iguais", "aaaaaa", "aaaaaa", true);
    verificar("alfabeto completo invertido",
              "abcdefghijklmnopqrstuvwxyz",
              "zyxwvutsrqponmlkjihgfedcba",
              true);

    const std::string orig_a = "listen";
    const std::string orig_b = "silent";
    std::string in_a = orig_a;
    std::string in_b = orig_b;
    const bool res = sao_anagramas_minusculos(in_a, in_b);
    beremiz::resultado(
        "entradas preservadas",
        "true | a: " + beremiz::formatar(orig_a) + " | b: " + beremiz::formatar(orig_b),
        beremiz::formatar(res) + " | a: " + beremiz::formatar(in_a) + " | b: " + beremiz::formatar(in_b)
    );

    std::string p1(2000, 'a');
    std::string p2(2000, 'a');
    for (std::size_t i = 0; i < 2000; ++i) {
        p1[i] = static_cast<char>('a' + (i % 26));
        p2[1999 - i] = p1[i];
    }
    std::string g1(20000, 'a');
    std::string g2(20000, 'a');
    for (std::size_t i = 0; i < 20000; ++i) {
        g1[i] = static_cast<char>('a' + (i % 26));
        g2[19999 - i] = g1[i];
    }
    beremiz::escala("n=2000", 2000, [&p1, &p2]() { return sao_anagramas_minusculos(p1, p2); });
    beremiz::escala("n=20000", 20000, [&g1, &g2]() { return sao_anagramas_minusculos(g1, g2); });

    beremiz::finalizar();
    return 0;
}
