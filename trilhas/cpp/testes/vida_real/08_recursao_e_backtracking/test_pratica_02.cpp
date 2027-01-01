#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/08_recursao_e_backtracking/pratica_02.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/08_recursao_e_backtracking/pratica_02.cpp",
        6,
        {"expandir_camada", "gerar_variantes_produto"},
        "vida_real"
    );

    beremiz::resultado("atributos vazios",
                       std::vector<std::string>{},
                       gerar_variantes_produto({}));
    beremiz::resultado("grupo interno vazio",
                       std::vector<std::string>{},
                       gerar_variantes_produto({{"azul", "preto"}, {}}));
    beremiz::resultado("primeiro grupo vazio",
                       std::vector<std::string>{},
                       gerar_variantes_produto({{}, {"P", "M"}}));
    beremiz::resultado("um grupo uma opcao",
                       std::vector<std::string>{"unico"},
                       gerar_variantes_produto({{"unico"}}));
    beremiz::resultado("um grupo varias opcoes",
                       std::vector<std::string>{"110V", "220V"},
                       gerar_variantes_produto({{"110V", "220V"}}));
    beremiz::resultado("dois grupos",
                       std::vector<std::string>{"azul-P", "azul-M", "preto-P", "preto-M"},
                       gerar_variantes_produto({{"azul", "preto"}, {"P", "M"}}));
    beremiz::resultado("tres grupos",
                       std::vector<std::string>{
                           "azul-P-110V", "azul-P-220V",
                           "azul-M-110V", "azul-M-220V",
                           "verde-P-110V", "verde-P-220V",
                           "verde-M-110V", "verde-M-220V"
                       },
                       gerar_variantes_produto({{"azul", "verde"}, {"P", "M"}, {"110V", "220V"}}));
    beremiz::resultado("grupos unitarios encadeados",
                       std::vector<std::string>{"A-B-C-D"},
                       gerar_variantes_produto({{"A"}, {"B"}, {"C"}, {"D"}}));
    beremiz::resultado("total de variantes 3x4x2 = 24",
                       24,
                       static_cast<int>(gerar_variantes_produto({
                           {"C1", "C2", "C3"},
                           {"P", "M", "G", "GG"},
                           {"110V", "220V"}
                       }).size()));

    const std::vector<std::vector<std::string>> pequeno = {
        {"A", "B", "C", "D"}, {"1", "2", "3", "4"}, {"X", "Y", "Z", "W"}
    };
    const std::vector<std::vector<std::string>> grande = {
        {"A", "B", "C", "D", "E"}, {"1", "2", "3", "4", "5"},
        {"X", "Y", "Z", "W", "V"}, {"P", "M", "G", "GG", "XG"}
    };
    beremiz::escala("variantes=64", 64, [&pequeno]() {
        return gerar_variantes_produto(pequeno).size();
    });
    beremiz::escala("variantes=625", 625, [&grande]() {
        return gerar_variantes_produto(grande).size();
    });

    beremiz::finalizar();
    return 0;
}
