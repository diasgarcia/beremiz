#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/05_janela_deslizante/pratica_02.cpp"

namespace {

void verificar(const std::string& caso,
               const std::vector<RequisicaoApi>& requisicoes,
               long long janela_ms, std::size_t limite,
               const std::vector<bool>& esperado) {
    const std::vector<bool> obtido =
        filtrar_requisicoes_permitidas(requisicoes, janela_ms, limite);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/05_janela_deslizante/pratica_02.cpp",
        7,
        {"filtrar_requisicoes_permitidas"},
        "vida_real"
    );

    verificar("lista vazia", {}, 1000, 2, {});
    verificar("limite zero bloqueia tudo",
              {{"ana", 10}, {"bia", 20}}, 1000, 0, {false, false});
    verificar("requisicao unica aceita",
              {{"ana", 100}}, 1000, 1, {true});
    verificar("bloqueia excesso e libera apos janela expirar",
              {{"ana", 100}, {"ana", 200}, {"ana", 300}, {"ana", 1100}},
              1000, 2, {true, true, false, true});
    verificar("rejeitada nao consome cota da janela",
              {{"ana", 0}, {"ana", 500}, {"ana", 999}, {"ana", 1000}},
              1000, 2, {true, true, false, true});
    verificar("fronteira exata da janela t - front == janela_ms expira",
              {{"ana", 0}, {"ana", 1000}}, 1000, 1, {true, true});
    verificar("usuarios independentes compartilham fluxo",
              {{"ana", 10}, {"bia", 10}, {"ana", 20}, {"bia", 20}, {"ana", 30}},
              1000, 2, {true, true, true, true, false});
    verificar("timestamps identicos no limite",
              {{"ana", 50}, {"ana", 50}, {"ana", 50}}, 500, 2,
              {true, true, false});
    verificar("janela zero permite todas com limite positivo",
              {{"ana", 10}, {"ana", 10}, {"ana", 10}}, 0, 1,
              {true, true, true});

    std::vector<RequisicaoApi> pequeno;
    pequeno.reserve(4000);
    for (int i = 0; i < 4000; ++i) {
        pequeno.push_back({"user_" + std::to_string(i % 10), i * 10LL});
    }
    std::vector<RequisicaoApi> grande;
    grande.reserve(40000);
    for (int i = 0; i < 40000; ++i) {
        grande.push_back({"user_" + std::to_string(i % 10), i * 10LL});
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return filtrar_requisicoes_permitidas(pequeno, 500, 3).size();
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return filtrar_requisicoes_permitidas(grande, 500, 3).size();
    });

    beremiz::finalizar();
    return 0;
}
