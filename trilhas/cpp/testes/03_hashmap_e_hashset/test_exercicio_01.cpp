#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_01.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& autorizados,
               const std::vector<int>& apresentados,
               int esperado) {
    const int obtido = contar_selos_autorizados(autorizados, apresentados);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_01.cpp",
        7,
        {"contar_selos_autorizados"},
        "fundamentos"
    );

    verificar("ambos vazios", {}, {}, 0);
    verificar("autorizados vazio", {}, {1, 2, 3}, 0);
    verificar("apresentados vazio", {1, 2, 3}, {}, 0);
    verificar("unico elemento presente", {42}, {42}, 1);
    verificar("unico elemento ausente", {42}, {7}, 0);
    verificar("caso comum com repeticoes", {10, 20, 30}, {20, 99, 10, 20}, 3);
    verificar("todos iguais e autorizados", {5, 5, 5}, {5, 5, 5, 5}, 4);
    verificar("valores negativos e zero", {-5, 0, 7}, {-5, 0, 12, -5}, 3);
    verificar("zeros multiplos", {0}, {0, 0, 0}, 3);
    verificar("nenhum correspondente", {1, 2, 3}, {4, 5, 6, 7}, 0);
    verificar("todos apresentados autorizados", {1, 2, 3, 4}, {4, 3, 2, 1}, 4);

    std::vector<int> aut_p(2000);
    std::vector<int> apr_p(2000);
    for (int i = 0; i < 2000; ++i) {
        aut_p[i] = i * 2;
        apr_p[i] = i;
    }
    std::vector<int> aut_g(20000);
    std::vector<int> apr_g(20000);
    for (int i = 0; i < 20000; ++i) {
        aut_g[i] = i * 2;
        apr_g[i] = i;
    }
    beremiz::escala("n=2000", 2000, [&]() {
        return contar_selos_autorizados(aut_p, apr_p);
    });
    beremiz::escala("n=20000", 20000, [&]() {
        return contar_selos_autorizados(aut_g, apr_g);
    });

    beremiz::finalizar();
    return 0;
}
