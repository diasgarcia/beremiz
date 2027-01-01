#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_09.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& origem,
               const std::string& destino,
               bool esperado) {
    const bool obtido = sao_isomorficas(origem, destino);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_09.cpp",
        9,
        {"sao_isomorficas"},
        "fundamentos"
    );

    verificar("ambas vazias", "", "", true);
    verificar("unico caractere", "a", "z", true);
    verificar("tamanhos diferentes", "abc", "ab", false);
    verificar("isomorficas simples", "egg", "add", true);
    verificar("um caractere mapeia para dois", "foo", "bar", false);
    verificar("dois caracteres mapeiam para o mesmo", "ab", "aa", false);
    verificar("reverso da colisao", "aa", "ab", false);
    verificar("isomorficas mais longas", "paper", "title", true);
    verificar("mapeamento identidade", "beremiz", "beremiz", true);
    verificar("troca de papeis entre letras", "abba", "baab", true);
    verificar("todos iguais em ambas", "xxxx", "yyyy", true);
    verificar("falha apenas no ultimo caractere", "badc", "baba", false);

    std::string a_p(2000, 'a'), b_p(2000, 'z');
    for (int i = 0; i < 2000; ++i) {
        a_p[i] = static_cast<char>('a' + (i % 26));
        b_p[i] = static_cast<char>('A' + (i % 26));
    }
    std::string a_g(20000, 'a'), b_g(20000, 'z');
    for (int i = 0; i < 20000; ++i) {
        a_g[i] = static_cast<char>('a' + (i % 26));
        b_g[i] = static_cast<char>('A' + (i % 26));
    }
    beremiz::escala("n=2000", 2000, [&]() { return sao_isomorficas(a_p, b_p); });
    beremiz::escala("n=20000", 20000, [&]() { return sao_isomorficas(a_g, b_g); });

    beremiz::finalizar();
    return 0;
}
