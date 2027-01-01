#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/06_pilha_e_fila/pratica_01.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<std::string>& comandos,
               const std::string& esperado) {
    const std::string obtido = processar_historico_editor(comandos);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/06_pilha_e_fila/pratica_01.cpp",
        7,
        {"processar_historico_editor"},
        "vida_real"
    );

    verificar("sem comandos", {}, "");
    verificar("undo e redo em historico vazio", {"undo", "redo", "undo"}, "");
    verificar("apenas escritas sequenciais",
              {"escrever:ola", "escrever: ", "escrever:beremiz"}, "ola beremiz");
    verificar("um undo simples",
              {"escrever:ola", "escrever: mundo", "undo"}, "ola");
    verificar("undo seguido de redo",
              {"escrever:ola", "escrever: mundo", "undo", "redo"}, "ola mundo");
    verificar("nova escrita limpa pilha de redo",
              {"escrever:a", "escrever:b", "undo", "escrever:c", "redo"}, "ac");
    verificar("multiplos undos ate voltar ao vazio",
              {"escrever:1", "escrever:2", "undo", "undo", "undo"}, "");
    verificar("multiplos redos alem do limite nao falham",
              {"escrever:x", "undo", "redo", "redo", "redo"}, "x");
    verificar("comandos desconhecidos sao ignorados",
              {"escrever:ok", "salvar", "escrever:!", "limpar"}, "ok!");
    verificar("escrita de trecho vazio conta como operacao",
              {"escrever:abc", "escrever:", "undo"}, "abc");

    std::vector<std::string> pequeno;
    pequeno.reserve(2000);
    for (int i = 0; i < 1000; ++i) {
        pequeno.push_back("escrever:a");
        pequeno.push_back("undo");
    }
    std::vector<std::string> grande;
    grande.reserve(20000);
    for (int i = 0; i < 10000; ++i) {
        grande.push_back("escrever:a");
        grande.push_back("undo");
    }
    beremiz::escala("n=2000 comandos", 2000, [&pequeno]() {
        return processar_historico_editor(pequeno).size();
    });
    beremiz::escala("n=20000 comandos", 20000, [&grande]() {
        return processar_historico_editor(grande).size();
    });

    beremiz::finalizar();
    return 0;
}
