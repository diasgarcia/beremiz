#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/11_grafos/pratica_03.cpp"

namespace {

std::string formatar_mapa(const std::map<std::string, int>& m) {
    std::ostringstream oss;
    oss << "{";
    bool primeiro = true;
    for (const auto& [k, v] : m) {
        if (!primeiro) oss << ", ";
        primeiro = false;
        oss << k << ":" << v;
    }
    oss << "}";
    return oss.str();
}

void verificar(const std::string& caso,
               const std::vector<std::pair<std::string, std::string>>& deps,
               const std::vector<std::string>& falhas,
               const std::map<std::string, int>& esperado) {
    const auto obtido = servicos_impactados(deps, falhas);
    beremiz::resultado(caso, formatar_mapa(esperado), formatar_mapa(obtido));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/11_grafos/pratica_03.cpp",
        10,
        {"servicos_impactados"},
        "vida_real"
    );

    verificar("sem falhas impacto vazio", {{"api", "db"}}, {}, {});
    verificar("servico isolado sem dependentes", {}, {"db"}, {{"db", 0}});
    verificar("falha duplicada nao altera resultado",
              {{"api", "db"}}, {"db", "db"}, {{"api", 1}, {"db", 0}});
    verificar("efeito cascata linear ignora nao relacionados",
              {{"api", "auth"}, {"checkout", "api"}, {"web", "checkout"}, {"docs", "cdn"}},
              {"auth"},
              {{"api", 1}, {"auth", 0}, {"checkout", 2}, {"web", 3}});
    verificar("multiplas falhas simultaneas menor distancia",
              {{"b", "a"}, {"c", "b"}, {"d", "c"}, {"d", "e"}},
              {"a", "e"},
              {{"a", 0}, {"b", 1}, {"c", 2}, {"d", 1}, {"e", 0}});
    verificar("ciclo de dependencias nao entra em loop",
              {{"a", "b"}, {"b", "c"}, {"c", "a"}},
              {"a"},
              {{"a", 0}, {"b", 2}, {"c", 1}});
    verificar("diamante registra menor numero de saltos",
              {{"mid1", "db"}, {"mid2", "db"}, {"app", "mid1"}, {"app", "mid2"}, {"app", "db"}},
              {"db"},
              {{"app", 1}, {"db", 0}, {"mid1", 1}, {"mid2", 1}});
    verificar("falha em servico folha nao sobe para dependencias",
              {{"web", "api"}, {"api", "db"}},
              {"web"},
              {{"web", 0}});

    auto gerar = [](int n) {
        std::vector<std::pair<std::string, std::string>> deps;
        deps.reserve(static_cast<std::size_t>(n));
        for (int i = 1; i < n; ++i) {
            deps.emplace_back("svc_" + std::to_string(i),
                              "svc_" + std::to_string(i - 1));
        }
        return deps;
    };

    const auto d_peq = gerar(500);
    const auto d_grd = gerar(5000);
    const std::vector<std::string> f = {"svc_0"};

    beremiz::escala("n=500", 500, [&d_peq, &f]() {
        return servicos_impactados(d_peq, f).size();
    });
    beremiz::escala("n=5000", 5000, [&d_grd, &f]() {
        return servicos_impactados(d_grd, f).size();
    });

    beremiz::finalizar();
    return 0;
}
