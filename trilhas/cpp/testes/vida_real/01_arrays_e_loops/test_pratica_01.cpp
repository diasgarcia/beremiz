#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/01_arrays_e_loops/pratica_01.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<ItemCarrinho>& itens,
               int desconto_percentual,
               long long esperado) {
    const long long obtido = calcular_total_carrinho(itens, desconto_percentual);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/01_arrays_e_loops/pratica_01.cpp",
        5,
        {"calcular_total_carrinho"},
        "vida_real"
    );

    verificar("carrinho vazio", {}, 15, 0);
    verificar("item unico elegivel com desconto", {{1000, 2, true}}, 10, 1800);
    verificar("item unico nao elegivel ignora desconto", {{1000, 2, false}}, 10, 2000);
    verificar("desconto zero mantem valor bruto", {{2500, 4, true}, {750, 2, false}}, 0, 11500);
    verificar("desconto cem por cento zera elegiveis", {{1000, 2, true}, {500, 1, false}}, 100, 500);
    verificar("mistura elegiveis e nao elegiveis com truncamento",
              {{1999, 1, true}, {500, 3, false}}, 15, 3200);
    verificar("item com quantidade zero", {{5000, 0, true}, {1200, 1, true}}, 25, 900);
    verificar("item com preco zero", {{0, 5, true}, {300, 2, false}}, 50, 600);
    verificar("valores grandes evitando overflow de int",
              {{10'000'000LL, 1000, true}, {10'000'000LL, 500, false}},
              20,
              13'000'000'000LL);

    const std::vector<ItemCarrinho> original = {{1500, 2, true}, {800, 1, false}};
    std::vector<ItemCarrinho> entrada = original;
    const long long total = calcular_total_carrinho(entrada, 10);
    beremiz::resultado(
        "entrada preservada",
        std::string("3500 | qtd0: 2"),
        std::to_string(total) + " | qtd0: " + std::to_string(entrada[0].quantidade)
    );

    std::vector<ItemCarrinho> pequeno(2000, ItemCarrinho{1299, 2, true});
    std::vector<ItemCarrinho> grande(20000, ItemCarrinho{1299, 2, true});
    beremiz::escala("n=2000", 2000, [&pequeno]() { return calcular_total_carrinho(pequeno, 15); });
    beremiz::escala("n=20000", 20000, [&grande]() { return calcular_total_carrinho(grande, 15); });

    beremiz::finalizar();
    return 0;
}
