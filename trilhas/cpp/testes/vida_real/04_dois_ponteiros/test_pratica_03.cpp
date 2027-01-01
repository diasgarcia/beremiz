#include <sstream>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/04_dois_ponteiros/pratica_03.cpp"

namespace {

std::string formatar_par(const ParOfertas& p) {
    if (!p.encontrado) {
        return "nenhum";
    }
    std::ostringstream oss;
    oss << "(" << p.compra << ", " << p.venda << ")";
    return oss.str();
}

void verificar(const std::string& caso,
               const std::vector<long long>& compras,
               const std::vector<long long>& vendas,
               long long orcamento,
               const ParOfertas& esperado) {
    const auto obtido = melhor_par_no_orcamento(compras, vendas, orcamento);
    beremiz::resultado(caso, formatar_par(esperado), formatar_par(obtido));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/04_dois_ponteiros/pratica_03.cpp",
        9,
        {"melhor_par_no_orcamento"},
        "vida_real"
    );

    verificar("ambas vazias", {}, {}, 100, {0, 0, false});
    verificar("compras vazia", {}, {10, 20}, 100, {0, 0, false});
    verificar("vendas vazia", {10, 20}, {}, 100, {0, 0, false});
    verificar("nenhum par cabe no orcamento", {50, 60}, {50, 60}, 80, {0, 0, false});
    verificar("soma exata igual ao orcamento",
              {25, 10, 40}, {35, 15, 50}, 75, {25, 50, true});
    verificar("melhor soma abaixo do orcamento",
              {20, 50, 30}, {40, 15, 60}, 75, {30, 40, true});
    verificar("empate na soma escolhe menor compra",
              {10, 20}, {20, 30}, 40, {10, 30, true});
    verificar("unico elemento em cada lista dentro do orcamento",
              {15}, {25}, 40, {15, 25, true});
    verificar("valores negativos e orcamento negativo",
              {-50, -10}, {-30, -5}, -20, {-10, -30, true});
    verificar("valores grandes em long long",
              {2'000'000'000LL, 3'000'000'000LL},
              {1'000'000'000LL, 4'000'000'000LL},
              5'500'000'000LL,
              {3'000'000'000LL, 1'000'000'000LL, true});

    std::vector<long long> c_p(1000), v_p(1000);
    for (int i = 0; i < 1000; ++i) {
        c_p[i] = (i * 31) % 5000;
        v_p[i] = (i * 17) % 5000;
    }
    std::vector<long long> c_g(10000), v_g(10000);
    for (int i = 0; i < 10000; ++i) {
        c_g[i] = (i * 31) % 50000;
        v_g[i] = (i * 17) % 50000;
    }
    beremiz::escala("n=2000", 2000, [&]() {
        return melhor_par_no_orcamento(c_p, v_p, 7500);
    });
    beremiz::escala("n=20000", 20000, [&]() {
        return melhor_par_no_orcamento(c_g, v_g, 75000);
    });

    beremiz::finalizar();
    return 0;
}
