#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_05.cpp"

namespace {

void verificar(const std::string& caso, const std::string& texto, int esperado) {
    const int obtido = contar_palavras(texto);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_05.cpp",
        6,
        {"contar_palavras"},
        "fundamentos"
    );

    verificar("string vazia", "", 0);
    verificar("um caractere nao espaco", "a", 1);
    verificar("um caractere espaco", " ", 0);
    verificar("apenas espacos tabs e quebras", "   \t\n  \t ", 0);
    verificar("uma palavra sem bordas", "Beremiz", 1);
    verificar("espacos multiplos e bordas", "   ola   mundo   ", 2);
    verificar("separadores mistos tab e newline", "um\tdois\ntres\n\tquatro", 4);
    verificar("pontuacao conta como parte da palavra", "a, b! c?", 3);
    verificar("todos caracteres iguais sem espaco", "aaaaaa", 1);
    verificar("palavras de uma letra", "a b c d e", 5);
    verificar("maiusculas e minusculas misturadas", "O Homem Que Calculava", 4);

    const std::string original = "  dois   termos ";
    std::string entrada = original;
    const int qtd = contar_palavras(entrada);
    beremiz::resultado(
        "entrada preservada",
        "2 | texto: " + beremiz::formatar(original),
        std::to_string(qtd) + " | texto: " + beremiz::formatar(entrada)
    );

    std::string pequeno;
    pequeno.reserve(2000);
    for (int i = 0; i < 400; ++i) {
        pequeno.append("word ");
    }
    std::string grande;
    grande.reserve(20000);
    for (int i = 0; i < 4000; ++i) {
        grande.append("word ");
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return contar_palavras(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return contar_palavras(grande); });

    beremiz::finalizar();
    return 0;
}
