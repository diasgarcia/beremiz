#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/11_grafos/pratica_02.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/11_grafos/pratica_02.cpp",
        12,
        {"menor_latencia"},
        "vida_real"
    );

    beremiz::resultado("sem rotas origem igual destino", 0LL,
                       menor_latencia({}, "gw", "gw"));
    beremiz::resultado("sem rotas destino inalcancavel", -1LL,
                       menor_latencia({}, "gw", "db"));

    {
        const std::vector<RotaServico> rotas = {
            {"gw", "auth", 5},
            {"auth", "db", 20},
            {"gw", "cache", 2},
            {"cache", "db", 4}
        };
        beremiz::resultado("caminho mais curto vence menos saltos", 6LL,
                           menor_latencia(rotas, "gw", "db"));
        beremiz::resultado("rota direcionada sentido inverso inalcancavel", -1LL,
                           menor_latencia(rotas, "db", "gw"));
    }

    {
        const std::vector<RotaServico> rotas = {
            {"a", "b", 10},
            {"a", "c", 1},
            {"c", "d", 1},
            {"d", "b", 1}
        };
        beremiz::resultado("multiplos saltos baratos vencem salto direto caro", 3LL,
                           menor_latencia(rotas, "a", "b"));
    }

    {
        const std::vector<RotaServico> rotas = {
            {"a", "b", 0},
            {"b", "c", 0},
            {"c", "a", 5}
        };
        beremiz::resultado("latencia zero com ciclo", 0LL,
                           menor_latencia(rotas, "a", "c"));
    }

    {
        const std::vector<RotaServico> rotas = {
            {"a", "b", 50},
            {"a", "b", 12},
            {"b", "c", 8}
        };
        beremiz::resultado("arestas paralelas escolhe menor peso", 20LL,
                           menor_latencia(rotas, "a", "c"));
    }

    {
        const std::vector<RotaServico> rotas = {
            {"a", "b", 1'500'000'000LL},
            {"b", "c", 1'500'000'000LL}
        };
        beremiz::resultado("latencias grandes sem overflow int", 3'000'000'000LL,
                           menor_latencia(rotas, "a", "c"));
    }

    auto gerar_malha = [](int n) {
        std::vector<RotaServico> rotas;
        rotas.reserve(static_cast<std::size_t>(n * 2));
        for (int i = 0; i + 1 < n; ++i) {
            rotas.push_back({"s" + std::to_string(i),
                             "s" + std::to_string(i + 1),
                             (i % 7) + 1});
            if (i + 2 < n) {
                rotas.push_back({"s" + std::to_string(i),
                                 "s" + std::to_string(i + 2),
                                 10});
            }
        }
        return rotas;
    };

    const auto r_peq = gerar_malha(500);
    const auto r_grd = gerar_malha(5000);

    beremiz::escala("n=500", 500, [&r_peq]() {
        return menor_latencia(r_peq, "s0", "s499");
    });
    beremiz::escala("n=5000", 5000, [&r_grd]() {
        return menor_latencia(r_grd, "s0", "s4999");
    });

    beremiz::finalizar();
    return 0;
}
