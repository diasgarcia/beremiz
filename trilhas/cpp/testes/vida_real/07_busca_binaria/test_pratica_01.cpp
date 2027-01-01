#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/07_busca_binaria/pratica_01.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/07_busca_binaria/pratica_01.cpp",
        5,
        {"calcular_tarifa_frete"},
        "vida_real"
    );

    const std::vector<std::pair<int, int>> tabela = {
        {500, 1200},
        {2000, 1850},
        {5000, 2900},
        {10000, 4500}
    };

    beremiz::resultado("tabela vazia", -1, calcular_tarifa_frete({}, 300));
    beremiz::resultado("peso zero", 0, calcular_tarifa_frete(tabela, 0));
    beremiz::resultado("peso negativo", 0, calcular_tarifa_frete(tabela, -50));
    beremiz::resultado("primeira faixa interior", 1200, calcular_tarifa_frete(tabela, 300));
    beremiz::resultado("exatamente no limite da primeira faixa", 1200, calcular_tarifa_frete(tabela, 500));
    beremiz::resultado("logo apos primeira faixa", 1850, calcular_tarifa_frete(tabela, 501));
    beremiz::resultado("faixa intermediaria", 2900, calcular_tarifa_frete(tabela, 3500));
    beremiz::resultado("limite exato da ultima faixa", 4500, calcular_tarifa_frete(tabela, 10000));
    beremiz::resultado("acima do limite maximo", -1, calcular_tarifa_frete(tabela, 10001));
    beremiz::resultado("tabela com uma faixa atendida", 990, calcular_tarifa_frete({{1000, 990}}, 750));
    beremiz::resultado("tabela com uma faixa excedida", -1, calcular_tarifa_frete({{1000, 990}}, 1500));

    std::vector<std::pair<int, int>> pequena(2000);
    std::vector<std::pair<int, int>> grande(200000);
    for (int i = 0; i < 2000; ++i) {
        pequena[i] = {(i + 1) * 100, (i + 1) * 50};
    }
    for (int i = 0; i < 200000; ++i) {
        grande[i] = {(i + 1) * 100, (i + 1) * 50};
    }
    beremiz::escala("n=2000", 2000, [&pequena]() { return calcular_tarifa_frete(pequena, 150050); });
    beremiz::escala("n=200000", 200000, [&grande]() { return calcular_tarifa_frete(grande, 15000050); });

    beremiz::finalizar();
    return 0;
}
