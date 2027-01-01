#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/01_arrays_e_loops/pratica_02.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<long long>& lancamentos,
               const ResumoFinanceiro& esperado) {
    const ResumoFinanceiro obtido = resumir_transacoes(lancamentos);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/01_arrays_e_loops/pratica_02.cpp",
        7,
        {"resumir_transacoes"},
        "vida_real"
    );

    verificar("lista vazia", {}, {0, 0, 0, 0, 0});
    verificar("unica receita", {1500}, {1500, 0, 1500, 1500, 0});
    verificar("unica despesa", {-800}, {0, -800, -800, 0, 1});
    verificar("todos zeros", {0, 0, 0}, {0, 0, 0, 0, 0});
    verificar("extrato misto", {1000, -400, 2500, -100, 0}, {3500, -500, 3000, 2500, 2});
    verificar("apenas despesas", {-300, -700, -50}, {0, -1050, -1050, 0, 3});
    verificar("apenas receitas", {200, 900, 450}, {1550, 0, 1550, 900, 0});
    verificar("saldo exatamente zero", {500, -200, -300}, {500, -500, 0, 500, 2});
    verificar("valores grandes sem overflow",
              {2'000'000'000'000LL, -500'000'000'000LL, 3'000'000'000'000LL},
              {5'000'000'000'000LL, -500'000'000'000LL, 4'500'000'000'000LL,
               3'000'000'000'000LL, 1});

    const std::vector<long long> original = {100, -50, 200};
    std::vector<long long> entrada = original;
    const ResumoFinanceiro res = resumir_transacoes(entrada);
    beremiz::resultado(
        "entrada preservada",
        "250 | vetor: " + beremiz::formatar(original),
        std::to_string(res.saldo) + " | vetor: " + beremiz::formatar(entrada)
    );

    std::vector<long long> pequeno(2000);
    std::vector<long long> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = (i % 3 == 0) ? -100 : 250;
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = (i % 3 == 0) ? -100 : 250;
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return resumir_transacoes(pequeno); });
    beremiz::escala("n=20000", 20000, [&grande]() { return resumir_transacoes(grande); });

    beremiz::finalizar();
    return 0;
}
