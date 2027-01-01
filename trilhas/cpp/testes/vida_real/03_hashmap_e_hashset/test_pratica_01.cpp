#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/03_hashmap_e_hashset/pratica_01.cpp"

namespace {

std::string formatar_mapa(const std::map<std::string, long long>& mapa) {
    std::ostringstream oss;
    oss << "{";
    bool primeiro = true;
    for (const auto& [chave, valor] : mapa) {
        if (!primeiro) {
            oss << ", ";
        }
        primeiro = false;
        oss << chave << ":" << valor;
    }
    oss << "}";
    return oss.str();
}

void verificar(const std::string& caso,
               const std::vector<Pedido>& pedidos,
               const std::map<std::string, long long>& esperado) {
    const auto obtido = resumir_faturamento_pago(pedidos);
    beremiz::resultado(caso, formatar_mapa(esperado), formatar_mapa(obtido));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/03_hashmap_e_hashset/pratica_01.cpp",
        6,
        {"resumir_faturamento_pago"},
        "vida_real"
    );

    verificar("lista vazia", {}, {});
    verificar("unico pedido pago", {{"livros", "PAGO", 4500}}, {{"livros", 4500}});
    verificar("unico pedido cancelado", {{"livros", "CANCELADO", 4500}}, {});
    verificar("multiplas categorias ordenadas",
              {{"livros", "PAGO", 5000},
               {"eletronicos", "CANCELADO", 90000},
               {"livros", "PAGO", 3500},
               {"casa", "PAGO", 12000}},
              {{"casa", 12000}, {"livros", 8500}});
    verificar("apenas pendentes e cancelados",
              {{"moda", "PENDENTE", 1000}, {"casa", "CANCELADO", 2000}},
              {});
    verificar("estorno negativo reduz faturamento",
              {{"games", "PAGO", 10000}, {"games", "PAGO", -2500}},
              {{"games", 7500}});
    verificar("pedido pago com valor zero",
              {{"brindes", "PAGO", 0}},
              {{"brindes", 0}});
    verificar("valores grandes sem overflow",
              {{"imoveis", "PAGO", 2'000'000'000LL},
               {"imoveis", "PAGO", 3'000'000'000LL}},
              {{"imoveis", 5'000'000'000LL}});
    verificar("status sensivel a maiusculas",
              {{"livros", "pago", 1000}, {"livros", "PAGO", 2000}},
              {{"livros", 2000}});

    std::vector<Pedido> pequeno;
    pequeno.reserve(2000);
    for (int i = 0; i < 2000; ++i) {
        pequeno.push_back({"cat_" + std::to_string(i % 20),
                           (i % 3 == 0) ? "CANCELADO" : "PAGO",
                           1000 + i});
    }
    std::vector<Pedido> grande;
    grande.reserve(20000);
    for (int i = 0; i < 20000; ++i) {
        grande.push_back({"cat_" + std::to_string(i % 20),
                          (i % 3 == 0) ? "CANCELADO" : "PAGO",
                          1000 + i});
    }
    beremiz::escala("n=2000", 2000, [&]() { return resumir_faturamento_pago(pequeno); });
    beremiz::escala("n=20000", 20000, [&]() { return resumir_faturamento_pago(grande); });

    beremiz::finalizar();
    return 0;
}
