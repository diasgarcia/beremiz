#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/06_pilha_e_fila/exercicio_03.cpp"

namespace {

void verificar(const std::string& caso, const std::string& expressao,
               bool esperado) {
    const bool obtido = parenteses_validos(expressao);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/06_pilha_e_fila/exercicio_03.cpp",
        7,
        {"parenteses_validos"},
        "fundamentos"
    );

    verificar("string vazia", "", true);
    verificar("par simples valido", "()", true);
    verificar("pares consecutivos validos", "()[]{}", true);
    verificar("aninhamento profundo valido", "{[()]}", true);
    verificar("fechamento sem abertura", ")", false);
    verificar("fechamento sem abertura no meio", "()]", false);
    verificar("abertura nao fechada unica", "(", false);
    verificar("multiplas aberturas nao fechadas", "(([", false);
    verificar("ordem cruzada invalida", "([)]", false);
    verificar("tipo incompatível", "(]", false);
    verificar("combinacao complexa valida", "({[]})([]{})", true);
    verificar("sobra abertura no final", "()[]{}(", false);

    std::string pequeno;
    pequeno.reserve(4000);
    for (int i = 0; i < 2000; ++i) {
        pequeno.push_back('(');
    }
    for (int i = 0; i < 2000; ++i) {
        pequeno.push_back(')');
    }
    std::string grande;
    grande.reserve(40000);
    for (int i = 0; i < 20000; ++i) {
        grande.push_back('(');
    }
    for (int i = 0; i < 20000; ++i) {
        grande.push_back(')');
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return parenteses_validos(pequeno);
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return parenteses_validos(grande);
    });

    beremiz::finalizar();
    return 0;
}
