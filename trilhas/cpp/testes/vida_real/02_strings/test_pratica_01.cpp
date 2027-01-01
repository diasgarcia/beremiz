#include <string>

#include "beremiz_sdk.hpp"
#include "vida_real/02_strings/pratica_01.cpp"

namespace {

void verificar(const std::string& caso,
               const std::string& titulo,
               const std::string& esperado) {
    const std::string obtido = gerar_slug_url(titulo);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/02_strings/pratica_01.cpp",
        4,
        {"gerar_slug_url"},
        "vida_real"
    );

    verificar("string vazia", "", "");
    verificar("apenas espacos", "     ", "");
    verificar("apenas pontuacao e simbolos", "!!!@@@###---", "");
    verificar("unico caractere maiusculo", "A", "a");
    verificar("palavra simples com maiuscula", "Beremiz", "beremiz");
    verificar("titulo tecnico com simbolos",
              "Guia C++20: Strings & Views!", "guia-c-20-strings-views");
    verificar("espacos multiplos e pontuacao nas bordas",
              "  Ola,   Mundo!!  ", "ola-mundo");
    verificar("hifens repetidos nas bordas e digitos", "---123---", "123");
    verificar("underscores e hifens colapsados", "a_b__c---d", "a-b-c-d");
    verificar("ja em formato slug", "algoritmos-em-cpp20", "algoritmos-em-cpp20");

    const std::string original = "Novo Artigo 2026!";
    std::string entrada = original;
    const std::string slug = gerar_slug_url(entrada);
    beremiz::resultado(
        "entrada preservada",
        "\"novo-artigo-2026\" | titulo: " + beremiz::formatar(original),
        beremiz::formatar(slug) + " | titulo: " + beremiz::formatar(entrada)
    );

    std::string pequeno;
    pequeno.reserve(1000);
    for (int i = 0; i < 100; ++i) {
        pequeno.append("Titulo!! ");
    }
    std::string grande;
    grande.reserve(10000);
    for (int i = 0; i < 1000; ++i) {
        grande.append("Titulo!! ");
    }
    beremiz::escala("n=1000", 1000, [&pequeno]() { return gerar_slug_url(pequeno); });
    beremiz::escala("n=10000", 10000, [&grande]() { return gerar_slug_url(grande); });

    beremiz::finalizar();
    return 0;
}
