#include <sstream>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/04_dois_ponteiros/pratica_02.cpp"

namespace {

std::string formatar_lote(const std::vector<RegistroEtl>& lote) {
    std::ostringstream oss;
    oss << "[";
    for (std::size_t i = 0; i < lote.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << "(id=" << lote[i].id << ",v=" << lote[i].versao << ")";
    }
    oss << "]";
    return oss.str();
}

void verificar(const std::string& caso,
               const std::vector<RegistroEtl>& entrada,
               const std::vector<RegistroEtl>& esperado) {
    const auto obtido = limpar_e_deduplicar_lote(entrada);
    beremiz::resultado(caso, formatar_lote(esperado), formatar_lote(obtido));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/04_dois_ponteiros/pratica_02.cpp",
        5,
        {"limpar_e_deduplicar_lote"},
        "vida_real"
    );

    verificar("lote vazio", {}, {});
    verificar("todos invalidos",
              {{1, false, 1}, {2, false, 1}}, {});
    verificar("unico valido",
              {{42, true, 1}}, {{42, true, 1}});
    verificar("invalido antes de valido com mesmo id",
              {{10, false, 1}, {10, true, 2}, {10, true, 3}},
              {{10, true, 2}});
    verificar("filtra ordena e deduplica mantendo primeira versao",
              {{20, true, 1}, {10, false, 1}, {10, true, 2}, {20, true, 3}, {10, true, 4}},
              {{10, true, 2}, {20, true, 1}});
    verificar("ja limpo e ordenado",
              {{1, true, 1}, {2, true, 1}, {3, true, 1}},
              {{1, true, 1}, {2, true, 1}, {3, true, 1}});
    verificar("todos mesmo id validos",
              {{7, true, 5}, {7, true, 2}, {7, true, 9}},
              {{7, true, 5}});
    verificar("ids negativos e zero",
              {{0, true, 1}, {-5, true, 2}, {0, true, 3}, {-5, false, 1}},
              {{-5, true, 2}, {0, true, 1}});
    verificar("ids grandes em long long",
              {{5'000'000'000LL, true, 1}, {3'000'000'000LL, true, 2}, {5'000'000'000LL, true, 9}},
              {{3'000'000'000LL, true, 2}, {5'000'000'000LL, true, 1}});

    std::vector<RegistroEtl> pequeno;
    pequeno.reserve(2000);
    for (int i = 0; i < 2000; ++i) {
        pequeno.push_back({(i * 17) % 400, (i % 4 != 0), i});
    }
    std::vector<RegistroEtl> grande;
    grande.reserve(20000);
    for (int i = 0; i < 20000; ++i) {
        grande.push_back({(i * 17) % 4000, (i % 4 != 0), i});
    }
    beremiz::escala("n=2000", 2000, [&]() { return limpar_e_deduplicar_lote(pequeno); });
    beremiz::escala("n=20000", 20000, [&]() { return limpar_e_deduplicar_lote(grande); });

    beremiz::finalizar();
    return 0;
}
