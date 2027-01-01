#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/07_busca_binaria/pratica_03.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/07_busca_binaria/pratica_03.cpp",
        6,
        {"filtrar_eventos_por_janela"},
        "vida_real"
    );

    const std::vector<std::pair<long long, int>> logs = {
        {1000LL, 10},
        {2000LL, 20},
        {2000LL, 21},
        {3500LL, 35},
        {5000LL, 50}
    };

    beremiz::resultado("logs vazios", std::vector<int>{},
                       filtrar_eventos_por_janela({}, 1000LL, 5000LL));
    beremiz::resultado("janela invertida", std::vector<int>{},
                       filtrar_eventos_por_janela(logs, 4000LL, 2000LL));
    beremiz::resultado("janela com duplicados na borda esquerda", std::vector<int>{20, 21, 35},
                       filtrar_eventos_por_janela(logs, 2000LL, 4000LL));
    beremiz::resultado("janela pontual com duplicados", std::vector<int>{20, 21},
                       filtrar_eventos_por_janela(logs, 2000LL, 2000LL));
    beremiz::resultado("janela cobre todos os eventos", std::vector<int>{10, 20, 21, 35, 50},
                       filtrar_eventos_por_janela(logs, 0LL, 9999LL));
    beremiz::resultado("janela antes de todos", std::vector<int>{},
                       filtrar_eventos_por_janela(logs, 100LL, 999LL));
    beremiz::resultado("janela depois de todos", std::vector<int>{},
                       filtrar_eventos_por_janela(logs, 5001LL, 9000LL));
    beremiz::resultado("janela entre eventos", std::vector<int>{},
                       filtrar_eventos_por_janela(logs, 2001LL, 3499LL));
    beremiz::resultado("timestamps grandes", std::vector<int>{77, 88},
                       filtrar_eventos_por_janela(
                           {{1'700'000'000'000LL, 77}, {1'700'000'000'500LL, 88}, {1'700'000'009'000LL, 99}},
                           1'700'000'000'000LL, 1'700'000'001'000LL));

    std::vector<std::pair<long long, int>> pequeno(5000);
    std::vector<std::pair<long long, int>> grande(500000);
    for (int i = 0; i < 5000; ++i) {
        pequeno[i] = {static_cast<long long>(i) * 10LL, i};
    }
    for (int i = 0; i < 500000; ++i) {
        grande[i] = {static_cast<long long>(i) * 10LL, i};
    }
    beremiz::escala("n=5000", 5000, [&pequeno]() {
        return filtrar_eventos_por_janela(pequeno, 25000LL, 25100LL);
    });
    beremiz::escala("n=500000", 500000, [&grande]() {
        return filtrar_eventos_por_janela(grande, 2500000LL, 2500100LL);
    });

    beremiz::finalizar();
    return 0;
}
