#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/06_pilha_e_fila/exercicio_02.cpp"

namespace {

void verificar(const std::string& caso, const std::string& texto,
               const std::string& esperado) {
    const std::string obtido = remover_duplicatas_adjacentes(texto);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/06_pilha_e_fila/exercicio_02.cpp",
        5,
        {"remover_duplicatas_adjacentes"},
        "fundamentos"
    );

    verificar("string vazia", "", "");
    verificar("unico caractere", "x", "x");
    verificar("sem duplicatas adjacentes", "abcdef", "abcdef");
    verificar("exemplo abbaca", "abbaca", "ca");
    verificar("exemplo azxxzy", "azxxzy", "ay");
    verificar("cancelamento total em cascata", "abccba", "");
    verificar("quantidade par de caracteres iguais", "aaaa", "");
    verificar("quantidade impar de caracteres iguais", "aaaaa", "a");
    verificar("duplicata apenas no inicio", "zzabc", "abc");
    verificar("duplicata apenas no final", "abczz", "abc");

    std::string pequeno(4000, 'a');
    std::string grande(40000, 'a');
    for (int i = 0; i < 2000; ++i) {
        const char ch = static_cast<char>('a' + (i % 26));
        pequeno[static_cast<std::size_t>(i)] = ch;
        pequeno[static_cast<std::size_t>(3999 - i)] = ch;
    }
    for (int i = 0; i < 20000; ++i) {
        const char ch = static_cast<char>('a' + (i % 26));
        grande[static_cast<std::size_t>(i)] = ch;
        grande[static_cast<std::size_t>(39999 - i)] = ch;
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return remover_duplicatas_adjacentes(pequeno).size();
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return remover_duplicatas_adjacentes(grande).size();
    });

    beremiz::finalizar();
    return 0;
}
