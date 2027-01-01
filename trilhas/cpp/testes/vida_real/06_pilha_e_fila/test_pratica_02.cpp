#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/06_pilha_e_fila/pratica_02.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<std::string>& tokens, bool esperado) {
    const bool obtido = validar_tags_aninhadas(tokens);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/06_pilha_e_fila/pratica_02.cpp",
        7,
        {"validar_tags_aninhadas"},
        "vida_real"
    );

    verificar("lista vazia", {}, true);
    verificar("apenas texto comum", {"ola", "mundo"}, true);
    verificar("aninhamento valido com texto",
              {"<div>", "<p>", "ola", "</p>", "</div>"}, true);
    verificar("tags auto-fechadas validas",
              {"<div>", "<br/>", "<img/>", "</div>"}, true);
    verificar("fechamento sem abertura", {"</p>"}, false);
    verificar("abertura nao fechada", {"<div>", "<p>", "</p>"}, false);
    verificar("ordem cruzada invalida", {"<div>", "<p>", "</div>", "</p>"}, false);
    verificar("tag vazia invalida", {"<>"}, false);
    verificar("tag de fechamento vazia invalida", {"</>"}, false);
    verificar("tag malformada sem fechar colchete angular", {"<div"}, false);
    verificar("multiplos blocos irmaos validos",
              {"<section>", "<h1>", "Titulo", "</h1>", "<hr/>",
               "<p>", "Texto", "</p>", "</section>"}, true);

    std::vector<std::string> pequeno;
    pequeno.reserve(4000);
    for (int i = 0; i < 2000; ++i) {
        pequeno.push_back("<div>");
    }
    for (int i = 0; i < 2000; ++i) {
        pequeno.push_back("</div>");
    }
    std::vector<std::string> grande;
    grande.reserve(40000);
    for (int i = 0; i < 20000; ++i) {
        grande.push_back("<div>");
    }
    for (int i = 0; i < 20000; ++i) {
        grande.push_back("</div>");
    }
    beremiz::escala("n=4000 tokens", 4000, [&pequeno]() {
        return validar_tags_aninhadas(pequeno);
    });
    beremiz::escala("n=40000 tokens", 40000, [&grande]() {
        return validar_tags_aninhadas(grande);
    });

    beremiz::finalizar();
    return 0;
}
