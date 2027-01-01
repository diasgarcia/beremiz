#include <string>

#include "beremiz_sdk.hpp"
#include "exercicios/06_pilha_e_fila/exercicio_04.cpp"

namespace {

void verificar(const std::string& caso, const std::string& caminho,
               const std::string& esperado) {
    const std::string obtido = normalizar_caminho(caminho);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/06_pilha_e_fila/exercicio_04.cpp",
        9,
        {"normalizar_caminho"},
        "fundamentos"
    );

    verificar("entrada vazia", "", "/");
    verificar("apenas raiz", "/", "/");
    verificar("barras repetidas na raiz", "/////", "/");
    verificar("barra final removida", "/home/", "/home");
    verificar("barras duplas no meio", "/home//foo/", "/home/foo");
    verificar("subir alem da raiz", "/../", "/");
    verificar("multiplos dois pontos alem da raiz", "/a/../../../", "/");
    verificar("diretorio atual ponto", "/a/./b/./c/.", "/a/b/c");
    verificar("caminho misto classico", "/a/./b/../../c/", "/c");
    verificar("tres pontos sao nome valido", "/.../a/../b/c/../d/./", "/.../b/d");
    verificar("diretorio oculto com dois pontos", "/..hidden/dir/..", "/..hidden");

    std::string pequeno;
    for (int i = 0; i < 1000; ++i) {
        pequeno += "/dir/sub/..";
    }
    std::string grande;
    for (int i = 0; i < 10000; ++i) {
        grande += "/dir/sub/..";
    }
    beremiz::escala("n=1000 blocos", 1000, [&pequeno]() {
        return normalizar_caminho(pequeno).size();
    });
    beremiz::escala("n=10000 blocos", 10000, [&grande]() {
        return normalizar_caminho(grande).size();
    });

    beremiz::finalizar();
    return 0;
}
