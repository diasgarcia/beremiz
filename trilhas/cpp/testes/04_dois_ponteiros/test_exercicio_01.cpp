#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/04_dois_ponteiros/exercicio_01.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& texto,
               bool esperado) {
    const bool obtido = eh_palindromo_alfanumerico(texto);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/04_dois_ponteiros/exercicio_01.cpp",
        9,
        {"eh_alfanumerico", "para_minuscula", "eh_palindromo_alfanumerico"},
        "fundamentos"
    );

    verificar("string vazia", "", true);
    verificar("apenas espacos e pontuacao", " ,.!?:; ", true);
    verificar("unico caractere alfanumerico", "a", true);
    verificar("dois caracteres iguais", "aa", true);
    verificar("dois caracteres diferentes", "ab", false);
    verificar("palindromo classico com pontuacao",
              "A man, a plan, a canal: Panama", true);
    verificar("nao palindromo com espacos", "race a car", false);
    verificar("digito e letra distintos", "0P", false);
    verificar("palindromo com digitos", "12a21", true);
    verificar("todos iguais", "zzzzz", true);
    verificar("pontuacao nas extremidades", "...Arara!!!", true);
    verificar("falha no centro", "abccda", false);

    std::string pequeno(2000, 'a');
    std::string grande(20000, 'a');
    for (int i = 0; i < 1000; ++i) {
        const char c = static_cast<char>('a' + (i % 26));
        pequeno[static_cast<std::size_t>(i)] = c;
        pequeno[static_cast<std::size_t>(1999 - i)] = c;
    }
    for (int i = 0; i < 10000; ++i) {
        const char c = static_cast<char>('a' + (i % 26));
        grande[static_cast<std::size_t>(i)] = c;
        grande[static_cast<std::size_t>(19999 - i)] = c;
    }
    beremiz::escala("n=2000", 2000, [&]() { return eh_palindromo_alfanumerico(pequeno); });
    beremiz::escala("n=20000", 20000, [&]() { return eh_palindromo_alfanumerico(grande); });

    beremiz::finalizar();
    return 0;
}
