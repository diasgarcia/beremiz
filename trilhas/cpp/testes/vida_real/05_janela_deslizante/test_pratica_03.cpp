#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/05_janela_deslizante/pratica_03.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<EventoLog>& eventos,
               long long janela_ms, int esperado) {
    const int obtido = maior_pico_de_erros(eventos, janela_ms);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/05_janela_deslizante/pratica_03.cpp",
        7,
        {"maior_pico_de_erros"},
        "vida_real"
    );

    verificar("stream vazio", {}, 1000, 0);
    verificar("janela negativa", {{100, true}}, -1, 0);
    verificar("sem nenhum erro", {{100, false}, {200, false}, {300, false}}, 500, 0);
    verificar("unico erro", {{100, true}}, 0, 1);
    verificar("pico no inicio",
              {{100, true}, {200, false}, {250, true}, {300, true}, {900, true}},
              200, 3);
    verificar("pico encostado no final",
              {{100, true}, {1000, false}, {2000, true}, {2050, true}, {2100, true}, {2150, true}},
              200, 4);
    verificar("fronteira inclusiva t - front == janela_ms conta",
              {{100, true}, {300, true}}, 200, 2);
    verificar("logo alem da fronteira expira",
              {{100, true}, {301, true}}, 200, 1);
    verificar("erros simultaneos no mesmo milissegundo com janela zero",
              {{500, true}, {500, true}, {500, true}, {501, true}}, 0, 3);
    verificar("janela ampla cobre todos os erros",
              {{10, true}, {50, false}, {100, true}, {200, true}, {500, true}},
              1000, 4);

    std::vector<EventoLog> pequeno;
    pequeno.reserve(4000);
    for (int i = 0; i < 4000; ++i) {
        pequeno.push_back({i * 5LL, (i % 3) == 0});
    }
    std::vector<EventoLog> grande;
    grande.reserve(40000);
    for (int i = 0; i < 40000; ++i) {
        grande.push_back({i * 5LL, (i % 3) == 0});
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return maior_pico_de_erros(pequeno, 200);
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return maior_pico_de_erros(grande, 200);
    });

    beremiz::finalizar();
    return 0;
}
