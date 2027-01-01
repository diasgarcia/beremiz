#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_03.cpp"

namespace {

void verificar(const std::string& caso, const std::string& texto, bool esperado) {
    const bool obtido = eh_palindromo_exato(texto);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_03.cpp",
        5,
        {"eh_palindromo_exato"},
        "fundamentos"
    );

    verificar("string vazia", "", true);
    verificar("um caractere", "k", true);
    verificar("dois caracteres iguais", "aa", true);
    verificar("dois caracteres diferentes", "ab", false);
    verificar("palindromo impar", "arara", true);
    verificar("palindromo par", "abba", true);
    verificar("maiuscula e minuscula diferem", "Abba", false);
    verificar("apenas espacos", "    ", true);
    verificar("espacos simetricos", "a b a", true);
    verificar("espacos assimetricos", "a  ba", false);
    verificar("pontuacao simetrica", "!@#a#@!", true);
    verificar("diferenca apenas no meio", "abxcba", false);
    verificar("todos caracteres iguais", "zzzzzzz", true);

    const std::string original = "radar";
    std::string entrada = original;
    const bool res = eh_palindromo_exato(entrada);
    beremiz::resultado(
        "entrada preservada",
        "true | texto: " + beremiz::formatar(original),
        beremiz::formatar(res) + " | texto: " + beremiz::formatar(entrada)
    );

    std::string pequeno(2000, 'a');
    std::string grande(20000, 'a');
    beremiz::escala("n=2000", 2000, [&pequeno]() { return eh_palindromo_exato(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return eh_palindromo_exato(grande); });

    beremiz::finalizar();
    return 0;
}
