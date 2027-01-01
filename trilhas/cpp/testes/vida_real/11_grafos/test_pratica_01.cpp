#include <string>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/11_grafos/pratica_01.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/11_grafos/pratica_01.cpp",
        10,
        {"ordenar_build"},
        "vida_real"
    );

    beremiz::resultado("sem alvos", std::vector<std::string>{},
                       ordenar_build({}, {}));
    beremiz::resultado("unico alvo sem dependencias", std::vector<std::string>{"main"},
                       ordenar_build({"main"}, {}));
    beremiz::resultado("sem dependencias ordena alfabeticamente",
                       std::vector<std::string>{"alpha", "beta", "gamma"},
                       ordenar_build({"gamma", "alpha", "beta"}, {}));

    {
        const std::vector<std::string> alvos = {"app", "core", "net", "utils"};
        const std::vector<std::pair<std::string, std::string>> deps = {
            {"app", "net"}, {"app", "core"}, {"net", "utils"}, {"core", "utils"}
        };
        beremiz::resultado("diamante com desempate alfabetico",
                           std::vector<std::string>{"utils", "core", "net", "app"},
                           ordenar_build(alvos, deps));
    }

    {
        const std::vector<std::string> alvos = {"a", "b"};
        const std::vector<std::pair<std::string, std::string>> deps = {{"a", "b"}, {"b", "a"}};
        beremiz::resultado("ciclo direto retorna vazio",
                           std::vector<std::string>{},
                           ordenar_build(alvos, deps));
    }

    {
        const std::vector<std::string> alvos = {"a", "b"};
        const std::vector<std::pair<std::string, std::string>> deps = {{"a", "a"}};
        beremiz::resultado("auto dependencia retorna vazio",
                           std::vector<std::string>{},
                           ordenar_build(alvos, deps));
    }

    {
        const std::vector<std::string> alvos = {"ui", "api", "db", "auth", "logs"};
        const std::vector<std::pair<std::string, std::string>> deps = {
            {"ui", "api"}, {"api", "db"}, {"api", "auth"}
        };
        beremiz::resultado("componentes independentes intercalam alfabeticamente",
                           std::vector<std::string>{"auth", "db", "api", "logs", "ui"},
                           ordenar_build(alvos, deps));
    }

    {
        const std::vector<std::string> alvos = {"a", "b", "c", "d"};
        const std::vector<std::pair<std::string, std::string>> deps = {
            {"b", "c"}, {"c", "d"}, {"d", "b"}
        };
        beremiz::resultado("ciclo em subconjunto invalida build",
                           std::vector<std::string>{},
                           ordenar_build(alvos, deps));
    }

    auto gerar = [](int n) {
        std::vector<std::string> alvos;
        std::vector<std::pair<std::string, std::string>> deps;
        alvos.reserve(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) {
            alvos.push_back("pkg_" + std::to_string(i));
            if (i > 0) {
                deps.emplace_back("pkg_" + std::to_string(i),
                                  "pkg_" + std::to_string(i - 1));
            }
        }
        return std::make_pair(std::move(alvos), std::move(deps));
    };

    const auto [a_peq, d_peq] = gerar(500);
    const auto [a_grd, d_grd] = gerar(5000);

    beremiz::escala("n=500", 500, [&a_peq, &d_peq]() {
        return ordenar_build(a_peq, d_peq).size();
    });
    beremiz::escala("n=5000", 5000, [&a_grd, &d_grd]() {
        return ordenar_build(a_grd, d_grd).size();
    });

    beremiz::finalizar();
    return 0;
}
