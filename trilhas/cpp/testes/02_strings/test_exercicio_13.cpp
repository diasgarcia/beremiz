#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_13.cpp"

namespace {

void verificar(const std::string& caso, const std::string& s, bool esperado) {
    const bool obtido = is_palindrome(s);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_13.cpp",
        7,
        {"is_palindrome"},
        "fundamentos"
    );

    verificar("string vazia", "", true);
    verificar("apenas um espaco", " ", true);
    verificar("apenas pontuacao e simbolos", ".,!?;:-_", true);
    verificar("um caractere letra", "A", true);
    verificar("frase classica Panama", "A man, a plan, a canal: Panama", true);
    verificar("nao palindromo race a car", "race a car", false);
    verificar("digito conta como alfanumerico 0P", "0P", false);
    verificar("digitos e letras palindromo", "1a2b2a1", true);
    verificar("maiusculas e minusculas misturadas", "AbBa", true);
    verificar("espacos multiplos nas bordas", "   No 'x' in Nixon!   ", true);
    verificar("todos caracteres iguais com pontuacao", "a!a?a,a", true);
    verificar("diferenca escondida apos simbolos", "a...b", false);

    const std::string original = "Madam, I'm Adam";
    std::string entrada = original;
    const bool res = is_palindrome(entrada);
    beremiz::resultado(
        "entrada preservada",
        "true | texto: " + beremiz::formatar(original),
        beremiz::formatar(res) + " | texto: " + beremiz::formatar(entrada)
    );

    std::string pequeno(2000, 'a');
    std::string grande(20000, 'a');
    for (std::size_t i = 0; i < pequeno.size(); i += 10) {
        pequeno[i] = ' ';
    }
    for (std::size_t i = 0; i < grande.size(); i += 10) {
        grande[i] = ' ';
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return is_palindrome(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return is_palindrome(grande); });

    beremiz::finalizar();
    return 0;
}
