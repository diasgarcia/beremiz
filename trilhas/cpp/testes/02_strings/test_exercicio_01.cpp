#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_01.cpp"

namespace {

void verificar(const std::string& caso, const std::string& texto, int esperado) {
    const int obtido = contar_vogais(texto);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_01.cpp",
        5,
        {"contar_vogais"},
        "fundamentos"
    );

    verificar("string vazia", "", 0);
    verificar("unico caractere vogal minuscula", "a", 1);
    verificar("unico caractere vogal maiuscula", "U", 1);
    verificar("unico caractere consoante", "z", 0);
    verificar("apenas espacos", "     ", 0);
    verificar("apenas digitos e pontuacao", "12345 !@#$%^&*()", 0);
    verificar("todas as vogais maiusculas e minusculas", "AEIOUaeiou", 10);
    verificar("sem vogais", "bcdfghjklmnpqrstvwxyzBCDFGH", 0);
    verificar("todos caracteres iguais vogal", "eeeeee", 6);
    verificar("frase mista com pontuacao", "O Homem que Calculava!", 9);
    verificar("espacos multiplos nas bordas", "  Beremiz   Samir  ", 5);

    const std::string original = "Bagda 2026!";
    std::string entrada = original;
    const int total = contar_vogais(entrada);
    beremiz::resultado(
        "entrada preservada",
        "2 | texto: " + beremiz::formatar(original),
        std::to_string(total) + " | texto: " + beremiz::formatar(entrada)
    );

    std::string pequeno(2000, 'b');
    std::string grande(20000, 'b');
    for (std::size_t i = 0; i < pequeno.size(); i += 5) {
        pequeno[i] = 'a';
    }
    for (std::size_t i = 0; i < grande.size(); i += 5) {
        grande[i] = 'a';
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return contar_vogais(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return contar_vogais(grande); });

    beremiz::finalizar();
    return 0;
}
