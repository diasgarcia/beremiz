/*
Exercício 04 — Normalizar Caminho de Diretório Unix

Enunciado:
Dado um caminho absoluto estilo Unix (por exemplo, "/a/./b/../../c/"),
implemente a função normalizar_caminho(caminho), que devolve a forma canônica
simplificada do caminho seguindo estas regras:
1. O caminho canônico sempre começa com uma única barra '/'.
2. Um segmento "." representa o diretório atual e deve ser ignorado.
3. Um segmento ".." sobe um nível de diretório (desempilha o último diretório,
   se houver algum; na raiz, permanece na raiz).
4. Múltiplas barras consecutivas ("///") equivalem a uma única barra '/'.
5. Qualquer outro segmento (incluindo "..." ou "..hidden") é um nome válido de
   diretório.
6. O resultado não termina com '/' a menos que seja a própria raiz "/".
Se a entrada estiver vazia, devolva "/".

Exemplos:
    normalizar_caminho("/home/")                -> "/home"
    normalizar_caminho("/home//foo/")           -> "/home/foo"
    normalizar_caminho("/a/./b/../../c/")       -> "/c"
    normalizar_caminho("/../")                  -> "/"
    normalizar_caminho("/a/../../b/../c//.//")  -> "/c"
    normalizar_caminho("/.../a/../b/c/../d/./") -> "/.../b/d"

Restrições:
    0 <= caminho.size() <= 100_000
    Não modifique a string recebida.
    Modo fundamentos: use pilha de segmentos em O(n), sem regex nem bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n), onde n = caminho.size().
    Espaço extra: O(n).
*/

#include <cstddef>
#include <string>
#include <vector>

namespace {

void processar_segmento(const std::string& segmento,
                        std::vector<std::string>& pilha) {
    if (segmento.empty() || segmento == ".") {
        return;
    }
    if (segmento == "..") {
        if (!pilha.empty()) {
            pilha.pop_back();
        }
        return;
    }
    pilha.push_back(segmento);
}

}  // namespace

std::string normalizar_caminho(const std::string& caminho) {
    std::vector<std::string> pilha;
    std::size_t i = 0;
    const std::size_t n = caminho.size();

    while (i < n) {
        while (i < n && caminho[i] == '/') {
            ++i;
        }
        const std::size_t inicio = i;
        while (i < n && caminho[i] != '/') {
            ++i;
        }
        if (i > inicio) {
            processar_segmento(caminho.substr(inicio, i - inicio), pilha);
        }
    }

    if (pilha.empty()) {
        return "/";
    }

    std::string resultado;
    for (const std::string& dir : pilha) {
        resultado.push_back('/');
        resultado += dir;
    }
    return resultado;
}
