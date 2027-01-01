#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/01_arrays_e_loops/pratica_03.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<int>& latencias_ms,
               int limite_sla_ms,
               const MetricasSla& esperado) {
    const MetricasSla obtido = calcular_metricas_sla(latencias_ms, limite_sla_ms);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/01_arrays_e_loops/pratica_03.cpp",
        4,
        {"calcular_metricas_sla"},
        "vida_real"
    );

    verificar("lote vazio", {}, 200, {0, 0, 0, 0, 0});
    verificar("unica requisicao dentro do sla", {120}, 200, {120, 120, 120, 0, 0});
    verificar("unica requisicao exatamente no limite", {200}, 200, {200, 200, 200, 0, 0});
    verificar("unica requisicao acima do limite", {201}, 200, {201, 201, 201, 1, 100});
    verificar("metade violando sla", {100, 200, 250, 350}, 200, {100, 350, 225, 2, 50});
    verificar("nenhuma violacao", {50, 60, 70}, 100, {50, 70, 60, 0, 0});
    verificar("todas violando sla", {300, 400, 500}, 200, {300, 500, 400, 3, 100});
    verificar("truncamento de media e percentual", {10, 20, 310}, 100, {10, 310, 113, 1, 33});
    verificar("todas latencias zero", {0, 0, 0, 0}, 0, {0, 0, 0, 0, 0});
    verificar("latencias altas sem overflow de soma",
              {1'000'000, 1'000'000, 1'000'000, 1'000'000},
              500'000,
              {1'000'000, 1'000'000, 1'000'000, 4, 100});

    const std::vector<int> original = {120, 250, 180};
    std::vector<int> entrada = original;
    const MetricasSla res = calcular_metricas_sla(entrada, 200);
    beremiz::resultado(
        "entrada preservada",
        "1 | vetor: " + beremiz::formatar(original),
        std::to_string(res.violacoes_sla) + " | vetor: " + beremiz::formatar(entrada)
    );

    std::vector<int> pequeno(2000);
    std::vector<int> grande(20000);
    for (int i = 0; i < 2000; ++i) {
        pequeno[i] = 50 + (i % 300);
    }
    for (int i = 0; i < 20000; ++i) {
        grande[i] = 50 + (i % 300);
    }
    beremiz::escala("n=2000", 2000, [&pequeno]() { return calcular_metricas_sla(pequeno, 200); });
    beremiz::escala("n=20000", 20000, [&grande]() { return calcular_metricas_sla(grande, 200); });

    beremiz::finalizar();
    return 0;
}
