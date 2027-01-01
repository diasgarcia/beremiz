#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_09.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& texto,
               const std::string& esperado) {
    const std::string obtido = aparar_e_normalizar_espacos(texto);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_09.cpp",
        7,
        {"aparar_e_normalizar_espacos"},
        "fundamentos"
    );

    verificar("string vazia", "", "");
    verificar("unico caractere espaco", " ", "");
    verificar("unico caractere letra", "a", "a");
    verificar("apenas espacos tabs e quebras", "  \t \n  \t ", "");
    verificar("sem espacos extras", "beremiz", "beremiz");
    verificar("espacos nas bordas", "   bagda   ", "bagda");
    verificar("espacos multiplos internos e bordas", "  ola    mundo  ", "ola mundo");
    verificar("tabs e newlines colapsados em espaco", "um\t\tdois\n  tres\n", "um dois tres");
    verificar("pontuacao e maiusculas preservadas", "  A,   B!   C?  ", "A, B! C?");
    verificar("todos caracteres iguais sem espaco", "zzzz", "zzzz");
    verificar("uma letra separada por muitos espacos", " a   b   c ", "a b c");

    const std::string original = "  texto   sujo  ";
    std::string entrada = original;
    const std::string res = aparar_e_normalizar_espacos(entrada);
    beremiz::resultado(
        "entrada preservada",
        "\"texto sujo\" | texto: " + beremiz::formatar(original),
        beremiz::formatar(res) + " | texto: " + beremiz::formatar(entrada)
    );

    std::string pequeno;
    pequeno.reserve(2000);
    for (int i = 0; i < 250; ++i) {
        pequeno.append("  abc   ");
    }
    std::string grande;
    grande.reserve(20000);
    for (int i = 0; i < 2500; ++i) {
        grande.append("  abc   ");
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return aparar_e_normalizar_espacos(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return aparar_e_normalizar_espacos(grande); });

    beremiz::finalizar();
    return 0;
}
