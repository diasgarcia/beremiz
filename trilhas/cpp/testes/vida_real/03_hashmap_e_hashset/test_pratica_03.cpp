#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/03_hashmap_e_hashset/pratica_03.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<Documento>& catalogo,
               const std::vector<std::string>& tags_consulta,
               const std::vector<int>& esperado) {
    const std::vector<int> obtido = buscar_documentos_por_tags(catalogo, tags_consulta);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/03_hashmap_e_hashset/pratica_03.cpp",
        9,
        {"construir_indice", "buscar_documentos_por_tags"},
        "vida_real"
    );

    const std::vector<Documento> catalogo = {
        {30, {"cpp", "hash", "stl"}},
        {10, {"cpp", "hash", "backend"}},
        {20, {"cpp", "stl"}},
        {40, {"rust", "backend"}}
    };

    verificar("catalogo vazio", {}, {"cpp"}, {});
    verificar("consulta vazia", catalogo, {}, {});
    verificar("uma tag existente ordenada por id", catalogo, {"cpp"}, {10, 20, 30});
    verificar("duas tags intersecao", catalogo, {"cpp", "hash"}, {10, 30});
    verificar("tres tags unico resultado", catalogo, {"cpp", "hash", "stl"}, {30});
    verificar("tag inexistente", catalogo, {"cpp", "go"}, {});
    verificar("intersecao vazia entre tags existentes", catalogo, {"stl", "rust"}, {});
    verificar("tag duplicada na consulta", catalogo, {"hash", "hash"}, {10, 30});
    verificar("documento com tag repetida",
              {{5, {"api", "api"}}, {2, {"api"}}},
              {"api"},
              {2, 5});

    std::vector<Documento> cat_p;
    cat_p.reserve(1000);
    for (int i = 0; i < 1000; ++i) {
        cat_p.push_back({i, {"tag_a", (i % 2 == 0) ? "par" : "impar"}});
    }
    std::vector<Documento> cat_g;
    cat_g.reserve(10000);
    for (int i = 0; i < 10000; ++i) {
        cat_g.push_back({i, {"tag_a", (i % 2 == 0) ? "par" : "impar"}});
    }
    beremiz::escala("n=1000", 1000, [&]() {
        return buscar_documentos_por_tags(cat_p, {"tag_a", "par"});
    });
    beremiz::escala("n=10000", 10000, [&]() {
        return buscar_documentos_por_tags(cat_g, {"tag_a", "par"});
    });

    beremiz::finalizar();
    return 0;
}
