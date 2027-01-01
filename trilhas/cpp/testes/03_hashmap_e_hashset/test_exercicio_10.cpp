#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/03_hashmap_e_hashset/exercicio_10.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<std::string>& codigos,
               const std::vector<std::vector<std::string>>& esperado) {
    const auto obtido = agrupar_por_assinatura_digitos(codigos);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/03_hashmap_e_hashset/exercicio_10.cpp",
        7,
        {"assinatura_digitos", "agrupar_por_assinatura_digitos"},
        "fundamentos"
    );

    verificar("lista vazia", {}, {});
    verificar("unico codigo", {"007"}, {{"007"}});
    verificar("dois grupos intercalados",
              {"120", "34", "021", "43", "210"},
              {{"120", "021", "210"}, {"34", "43"}});
    verificar("todos iguais", {"55", "55", "55"}, {{"55", "55", "55"}});
    verificar("todos distintos", {"1", "2", "3"}, {{"1"}, {"2"}, {"3"}});
    verificar("zeros multiplos", {"0", "00", "000", "00"}, {{"0"}, {"00", "00"}, {"000"}});
    verificar("strings vazias", {"", "1", ""}, {{"", ""}, {"1"}});
    verificar("evita colisao de contagem com dois digitos",
              {"000000000001", "011111111111"},
              {{"000000000001"}, {"011111111111"}});
    verificar("tamanhos diferentes mesmos digitos",
              {"12", "112", "21", "211"},
              {{"12", "21"}, {"112", "211"}});

    std::vector<std::string> pequeno(1000);
    std::vector<std::string> grande(10000);
    for (int i = 0; i < 1000; ++i) {
        pequeno[i] = std::to_string(10000 + (i % 200));
    }
    for (int i = 0; i < 10000; ++i) {
        grande[i] = std::to_string(10000 + (i % 200));
    }
    beremiz::escala("n=1000", 1000, [&]() {
        return agrupar_por_assinatura_digitos(pequeno);
    });
    beremiz::escala("n=10000", 10000, [&]() {
        return agrupar_por_assinatura_digitos(grande);
    });

    beremiz::finalizar();
    return 0;
}
