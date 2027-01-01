#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_06.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& texto,
               const std::string& esperado) {
    const std::string obtido = compactar_duplicados_consecutivos(texto);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_06.cpp",
        6,
        {"compactar_duplicados_consecutivos"},
        "fundamentos"
    );

    verificar("string vazia", "", "");
    verificar("um caractere", "x", "x");
    verificar("todos caracteres iguais", "aaaaaa", "a");
    verificar("sem duplicados consecutivos", "abcdef", "abcdef");
    verificar("trechos repetidos com retorno de letra", "aaabbccca", "abca");
    verificar("maiusculas e minusculas sao distintas", "AAaaBBbb", "AaBb");
    verificar("apenas espacos", "     ", " ");
    verificar("espacos multiplos e pontuacao", "  ola   mundo!!  ", " ola mundo! ");
    verificar("duplicados no inicio e no fim", "zzabcdd", "zabcd");
    verificar("alternados sem repeticao adjacente", "ababab", "ababab");

    const std::string original = "mmississippi";
    std::string entrada = original;
    const std::string res = compactar_duplicados_consecutivos(entrada);
    beremiz::resultado(
        "entrada preservada",
        "\"misisipi\" | texto: " + beremiz::formatar(original),
        beremiz::formatar(res) + " | texto: " + beremiz::formatar(entrada)
    );

    std::string pequeno(2000, 'a');
    std::string grande(20000, 'a');
    for (std::size_t i = 0; i < pequeno.size(); ++i) {
        pequeno[i] = static_cast<char>('a' + ((i / 3) % 26));
    }
    for (std::size_t i = 0; i < grande.size(); ++i) {
        grande[i] = static_cast<char>('a' + ((i / 3) % 26));
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return compactar_duplicados_consecutivos(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return compactar_duplicados_consecutivos(grande); });

    beremiz::finalizar();
    return 0;
}
