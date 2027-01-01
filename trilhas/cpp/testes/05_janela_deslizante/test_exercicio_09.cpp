#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/05_janela_deslizante/exercicio_09.cpp"

namespace {

void verificar(const std::string& caso, const std::string& texto,
               const std::string& padrao, const std::vector<int>& esperado) {
    const std::vector<int> obtido = encontrar_anagramas(texto, padrao);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/05_janela_deslizante/exercicio_09.cpp",
        10,
        {"encontrar_anagramas"},
        "fundamentos"
    );

    verificar("texto vazio", "", "abc", {});
    verificar("padrao vazio", "abc", "", {});
    verificar("padrao maior que texto", "ab", "abc", {});
    verificar("exemplo classico cbaebabacd", "cbaebabacd", "abc", {0, 6});
    verificar("sobreposicoes abab", "abab", "ab", {0, 1, 2});
    verificar("todos caracteres iguais", "aaaa", "aa", {0, 1, 2});
    verificar("todos caracteres unicos sem anagrama", "abcdef", "xyz", {});
    verificar("padrao igual ao tamanho do texto", "cab", "abc", {0});
    verificar("padrao de tamanho 1", "abacada", "a", {0, 2, 4, 6});
    verificar("unico anagrama encostado no final", "xxxxcba", "abc", {4});
    verificar("frequencias repetidas no padrao", "baaab", "aab", {0, 2});

    std::string pequeno(4000, 'a');
    std::string grande(40000, 'a');
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = static_cast<char>('a' + (i % 4));
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = static_cast<char>('a' + (i % 4));
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return encontrar_anagramas(pequeno, "abcd").size();
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return encontrar_anagramas(grande, "abcd").size();
    });

    beremiz::finalizar();
    return 0;
}
