#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/03_hashmap_e_hashset/pratica_02.cpp"

namespace {

std::string formatar_resultado(const ResultadoReconciliacao& r) {
    return "dup=" + beremiz::formatar(r.duplicadas_no_banco) +
           " | banco=" + beremiz::formatar(r.apenas_no_banco) +
           " | gw=" + beremiz::formatar(r.apenas_no_gateway);
}

void verificar(const std::string& caso,
               const std::vector<std::string>& banco,
               const std::vector<std::string>& gateway,
               const ResultadoReconciliacao& esperado) {
    const auto obtido = reconciliar_transacoes(banco, gateway);
    beremiz::resultado(caso, formatar_resultado(esperado), formatar_resultado(obtido));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/03_hashmap_e_hashset/pratica_02.cpp",
        9,
        {"reconciliar_transacoes"},
        "vida_real"
    );

    verificar("ambas vazias", {}, {}, {{}, {}, {}});
    verificar("somente banco preenchido",
              {"tx-2", "tx-1"}, {},
              {{}, {"tx-1", "tx-2"}, {}});
    verificar("somente gateway preenchido",
              {}, {"tx-2", "tx-1"},
              {{}, {}, {"tx-1", "tx-2"}});
    verificar("conciliacao perfeita sem duplicatas",
              {"tx-1", "tx-2", "tx-3"}, {"tx-3", "tx-1", "tx-2"},
              {{}, {}, {}});
    verificar("duplicata no banco e divergencias nos dois lados",
              {"tx-1", "tx-2", "tx-1", "tx-3"}, {"tx-2", "tx-3", "tx-4"},
              {{"tx-1"}, {"tx-1"}, {"tx-4"}});
    verificar("multiplas retentativas da mesma chave no banco",
              {"tx-a", "tx-a", "tx-a"}, {"tx-a"},
              {{"tx-a"}, {}, {}});
    verificar("duplicata no gateway nao entra em duplicadas_no_banco",
              {"tx-1"}, {"tx-1", "tx-2", "tx-2"},
              {{}, {}, {"tx-2"}});
    verificar("conjuntos totalmente disjuntos",
              {"b2", "b1"}, {"g2", "g1"},
              {{}, {"b1", "b2"}, {"g1", "g2"}});
    verificar("varias duplicatas ordenadas",
              {"k3", "k1", "k3", "k2", "k1"}, {"k1", "k2", "k3"},
              {{"k1", "k3"}, {}, {}});

    std::vector<std::string> b_p(2000), g_p(2000);
    for (int i = 0; i < 2000; ++i) {
        b_p[i] = "tx_" + std::to_string(i);
        g_p[i] = "tx_" + std::to_string(i + 500);
    }
    std::vector<std::string> b_g(20000), g_g(20000);
    for (int i = 0; i < 20000; ++i) {
        b_g[i] = "tx_" + std::to_string(i);
        g_g[i] = "tx_" + std::to_string(i + 5000);
    }
    beremiz::escala("n=2000", 2000, [&]() { return reconciliar_transacoes(b_p, g_p); });
    beremiz::escala("n=20000", 20000, [&]() { return reconciliar_transacoes(b_g, g_g); });

    beremiz::finalizar();
    return 0;
}
