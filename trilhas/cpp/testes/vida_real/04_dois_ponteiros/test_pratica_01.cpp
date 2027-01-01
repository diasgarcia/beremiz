#include <sstream>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/04_dois_ponteiros/pratica_01.cpp"

namespace {

std::string formatar_logs(const std::vector<EventoLog>& logs) {
    std::ostringstream oss;
    oss << "[";
    for (std::size_t i = 0; i < logs.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << "(" << logs[i].timestamp_ms << ":" << logs[i].origem
            << ":" << logs[i].mensagem << ")";
    }
    oss << "]";
    return oss.str();
}

void verificar(const std::string& caso,
               const std::vector<EventoLog>& feed_a,
               const std::vector<EventoLog>& feed_b,
               const std::vector<EventoLog>& esperado) {
    const auto obtido = mesclar_logs_ordenados(feed_a, feed_b);
    beremiz::resultado(caso, formatar_logs(esperado), formatar_logs(obtido));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/04_dois_ponteiros/pratica_01.cpp",
        5,
        {"mesclar_logs_ordenados"},
        "vida_real"
    );

    verificar("ambos vazios", {}, {}, {});
    verificar("feed_a vazio", {}, {{100, "db", "ok"}}, {{100, "db", "ok"}});
    verificar("feed_b vazio", {{100, "api", "ok"}}, {}, {{100, "api", "ok"}});
    verificar("intercalacao simples",
              {{100, "api", "a1"}, {300, "api", "a2"}},
              {{200, "db", "b1"}, {400, "db", "b2"}},
              {{100, "api", "a1"}, {200, "db", "b1"}, {300, "api", "a2"}, {400, "db", "b2"}});
    verificar("estabilidade em empate favorece feed_a",
              {{100, "api", "req"}, {200, "api", "resp"}},
              {{100, "db", "query"}, {150, "db", "commit"}},
              {{100, "api", "req"}, {100, "db", "query"}, {150, "db", "commit"}, {200, "api", "resp"}});
    verificar("multiplos empates consecutivos",
              {{50, "a", "1"}, {50, "a", "2"}},
              {{50, "b", "1"}, {50, "b", "2"}},
              {{50, "a", "1"}, {50, "a", "2"}, {50, "b", "1"}, {50, "b", "2"}});
    verificar("timestamps grandes em milissegundos",
              {{1'700'000'000'100LL, "a", "x"}},
              {{1'700'000'000'050LL, "b", "y"}},
              {{1'700'000'000'050LL, "b", "y"}, {1'700'000'000'100LL, "a", "x"}});
    verificar("todos de feed_b anteriores a feed_a",
              {{500, "a", "fim"}},
              {{10, "b", "ini"}, {20, "b", "meio"}},
              {{10, "b", "ini"}, {20, "b", "meio"}, {500, "a", "fim"}});
    verificar("subspan de feed maior sem copia",
              {{10, "a", "1"}, {30, "a", "2"}},
              {{20, "b", "1"}},
              {{10, "a", "1"}, {20, "b", "1"}, {30, "a", "2"}});

    std::vector<EventoLog> a_p, b_p;
    a_p.reserve(1000);
    b_p.reserve(1000);
    for (int i = 0; i < 1000; ++i) {
        a_p.push_back({i * 2LL, "a", "m"});
        b_p.push_back({i * 2LL + 1, "b", "m"});
    }
    std::vector<EventoLog> a_g, b_g;
    a_g.reserve(10000);
    b_g.reserve(10000);
    for (int i = 0; i < 10000; ++i) {
        a_g.push_back({i * 2LL, "a", "m"});
        b_g.push_back({i * 2LL + 1, "b", "m"});
    }
    beremiz::escala("n=2000", 2000, [&]() { return mesclar_logs_ordenados(a_p, b_p); });
    beremiz::escala("n=20000", 20000, [&]() { return mesclar_logs_ordenados(a_g, b_g); });

    beremiz::finalizar();
    return 0;
}
