#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/02_strings/exercicio_02.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& texto,
               int vezes,
               char separador,
               const std::string& esperado) {
    const std::string obtido = repetir_com_separador(texto, vezes, separador);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/02_strings/exercicio_02.cpp",
        6,
        {"repetir_com_separador"},
        "fundamentos"
    );

    verificar("vezes zero devolve vazio", "ab", 0, '-', "");
    verificar("vezes negativo devolve vazio", "ab", -5, '-', "");
    verificar("uma repeticao sem separador", "beremiz", 1, '-', "beremiz");
    verificar("tres repeticoes com hifen", "ab", 3, '-', "ab-ab-ab");
    verificar("unico caractere repetido", "x", 4, ',', "x,x,x,x");
    verificar("texto vazio com uma repeticao", "", 1, '|', "");
    verificar("texto vazio com tres repeticoes", "", 3, '|', "||");
    verificar("apenas espacos repetidos", "  ", 2, '_', "  _  ");
    verificar("maiusculas e minusculas preservadas", "AbC", 2, ' ', "AbC AbC");
    verificar("pontuacao e simbolos", "a!?", 3, '/', "a!?/a!?/a!?");

    const std::string original = "selo";
    std::string entrada = original;
    const std::string res = repetir_com_separador(entrada, 2, ':');
    beremiz::resultado(
        "entrada preservada",
        "\"selo:selo\" | texto: " + beremiz::formatar(original),
        beremiz::formatar(res) + " | texto: " + beremiz::formatar(entrada)
    );

    const std::string bloco = "abcde";
    beremiz::escala("n=2000", 2000, [&bloco]() { return repetir_com_separador(bloco, 400, '-'); });
    beremiz::escala("n=20000", 20000, [&bloco]() { return repetir_com_separador(bloco, 4000, '-'); });

    beremiz::finalizar();
    return 0;
}
