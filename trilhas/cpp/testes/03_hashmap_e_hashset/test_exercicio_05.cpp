#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_05.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& s,
               const std::string& t,
               bool esperado) {
    const bool obtido = eh_anagrama(s, t);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_05.cpp",
        7,
        {"eh_anagrama"},
        "fundamentos"
    );

    verificar("ambas vazias", "", "", true);
    verificar("uma vazia outra nao", "", "a", false);
    verificar("unico caractere igual", "z", "z", true);
    verificar("unico caractere diferente", "z", "y", false);
    verificar("anagrama classico", "anagram", "nagaram", true);
    verificar("nao anagrama mesmo tamanho", "rat", "car", false);
    verificar("tamanhos diferentes", "ab", "a", false);
    verificar("mesmas letras frequencias diferentes", "aacc", "ccac", false);
    verificar("todos caracteres iguais", "aaaa", "aaaa", true);
    verificar("sensivel a maiusculas", "Amor", "roma", false);
    verificar("caracteres diversos e simbolos", "123!a b", "b a!321", true);

    std::string s_p(2000, 'a');
    std::string t_p(2000, 'a');
    for (int i = 0; i < 2000; ++i) {
        s_p[i] = static_cast<char>('a' + (i % 26));
        t_p[1999 - i] = s_p[i];
    }
    std::string s_g(20000, 'a');
    std::string t_g(20000, 'a');
    for (int i = 0; i < 20000; ++i) {
        s_g[i] = static_cast<char>('a' + (i % 26));
        t_g[19999 - i] = s_g[i];
    }
    beremiz::escala("n=2000", 2000, [&]() { return eh_anagrama(s_p, t_p); });
    beremiz::escala("n=20000", 20000, [&]() { return eh_anagrama(s_g, t_g); });

    beremiz::finalizar();
    return 0;
}
