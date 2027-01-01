#include <array>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/05_janela_deslizante/pratica_01.cpp"

namespace {

std::string formatar_serie(const std::vector<double>& valores) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << "[";
    for (std::size_t i = 0; i < valores.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << valores[i];
    }
    oss << "]";
    return oss.str();
}

void verificar(const std::string& caso, const std::vector<double>& serie,
               std::size_t janela, const std::vector<double>& esperado) {
    const std::vector<double> obtido = calcular_media_movel(serie, janela);
    bool equivalente = (obtido.size() == esperado.size());
    for (std::size_t i = 0; equivalente && i < esperado.size(); ++i) {
        if (std::fabs(obtido[i] - esperado[i]) > 1e-6) {
            equivalente = false;
        }
    }
    if (equivalente) {
        beremiz::resultado(caso, formatar_serie(esperado), formatar_serie(esperado));
    } else {
        beremiz::resultado(caso, formatar_serie(esperado), formatar_serie(obtido));
    }
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/05_janela_deslizante/pratica_01.cpp",
        5,
        {"calcular_media_movel"},
        "vida_real"
    );

    verificar("serie vazia", {}, 3, {});
    verificar("janela zero", {10.0, 20.0}, 0, {});
    verificar("janela maior que serie", {10.0, 20.0}, 5, {});
    verificar("janela igual a 1", {4.0, 8.0, 12.0}, 1, {4.0, 8.0, 12.0});
    verificar("janela igual ao tamanho da serie", {10.0, 20.0, 30.0}, 3, {20.0});
    verificar("serie crescente janela 2", {10.0, 20.0, 30.0, 40.0}, 2, {15.0, 25.0, 35.0});
    verificar("media movel de 7 dias",
              {100.0, 120.0, 110.0, 130.0, 140.0, 150.0, 160.0, 170.0},
              7, {130.0, 140.0});
    verificar("valores negativos e positivos", {-10.0, 10.0, -20.0, 20.0}, 2, {0.0, -5.0, 0.0});
    verificar("todos valores iguais", {7.5, 7.5, 7.5, 7.5}, 3, {7.5, 7.5});

    const std::array<double, 4> fixo = {2.0, 6.0, 10.0, 14.0};
    const std::vector<double> obtido_array = calcular_media_movel(fixo, 2);
    beremiz::resultado("compatibilidade com std::array via span",
                       formatar_serie({4.0, 8.0, 12.0}),
                       formatar_serie(obtido_array));

    std::vector<double> pequeno(4000, 12.5);
    std::vector<double> grande(40000, 12.5);
    beremiz::escala("n=4000, janela=30", 4000, [&pequeno]() {
        return calcular_media_movel(pequeno, 30).back();
    });
    beremiz::escala("n=40000, janela=300", 40000, [&grande]() {
        return calcular_media_movel(grande, 300).back();
    });

    beremiz::finalizar();
    return 0;
}
