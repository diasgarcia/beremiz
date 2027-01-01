#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_11.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<std::string>& palavras,
               const std::vector<std::vector<std::string>>& esperado) {
    const auto obtido = agrupar_anagramas(palavras);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_11.cpp",
        7,
        {"chave_anagrama", "agrupar_anagramas"},
        "fundamentos"
    );

    verificar("lista vazia", {}, {});
    verificar("unica string vazia", {""}, {{""}});
    verificar("multiplas strings vazias", {"", "a", ""}, {{"", ""}, {"a"}});
    verificar("unica palavra", {"a"}, {{"a"}});
    verificar("exemplo classico leetcode",
              {"eat", "tea", "tan", "ate", "nat", "bat"},
              {{"eat", "tea", "ate"}, {"tan", "nat"}, {"bat"}});
    verificar("todos anagramas entre si",
              {"roma", "amor", "ramo", "mora"},
              {{"roma", "amor", "ramo", "mora"}});
    verificar("palavras repetidas identicas",
              {"ab", "ba", "ab"},
              {{"ab", "ba", "ab"}});
    verificar("sem anagramas",
              {"sol", "lua", "mar"},
              {{"sol"}, {"lua"}, {"mar"}});
    verificar("evita colisao entre contagens >= 10",
              {"bbbbbbbbbbc", "bdddddddddd"},
              {{"bbbbbbbbbbc"}, {"bdddddddddd"}});
    verificar("mesmas letras frequencias distintas",
              {"aab", "abb", "baa", "bba"},
              {{"aab", "baa"}, {"abb", "bba"}});

    std::vector<std::string> pequeno(1000);
    std::vector<std::string> grande(10000);
    const std::vector<std::string> base = {"eat", "tea", "tan", "ate", "nat", "bat"};
    for (int i = 0; i < 1000; ++i) {
        pequeno[i] = base[static_cast<std::size_t>(i % 6)];
    }
    for (int i = 0; i < 10000; ++i) {
        grande[i] = base[static_cast<std::size_t>(i % 6)];
    }
    beremiz::escala("n=1000", 1000, [&]() { return agrupar_anagramas(pequeno); });
    beremiz::escala("n=10000", 10000, [&]() { return agrupar_anagramas(grande); });

    beremiz::finalizar();
    return 0;
}
