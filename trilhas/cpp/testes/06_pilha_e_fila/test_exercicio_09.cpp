#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/06_pilha_e_fila/exercicio_09.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<int>& timestamps,
               int janela, const std::vector<int>& esperado) {
    const std::vector<int> obtido = contar_requisicoes_recentes(timestamps, janela);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/06_pilha_e_fila/exercicio_09.cpp",
        6,
        {"contar_requisicoes_recentes"},
        "fundamentos"
    );

    verificar("vetor vazio", {}, 3000, {});
    verificar("janela negativa", {1, 2, 3}, -5, {0, 0, 0});
    verificar("unico timestamp", {50}, 3000, {1});
    verificar("exemplo classico janela 3000", {1, 100, 3001, 3002}, 3000, {1, 2, 3, 3});
    verificar("janela zero conta apenas o instante atual", {10, 20, 30}, 0, {1, 1, 1});
    verificar("todos cabem na janela", {10, 20, 30, 40}, 100, {1, 2, 3, 4});
    verificar("saltos grandes esvaziam fila entre chamadas", {1, 5000, 10000, 15000}, 100, {1, 1, 1, 1});
    verificar("fronteira exata inclusiva t - front == janela", {100, 400, 401}, 300, {1, 2, 2});
    verificar("rajada seguida de pausa e nova rajada", {1, 2, 3, 1000, 1001}, 10, {1, 2, 3, 1, 2});
    verificar("timestamps altos proximos de 1 bilhao",
              {999'999'000, 999'999'500, 1'000'000'000}, 1000, {1, 2, 3});

    std::vector<int> pequeno(4000);
    std::vector<int> grande(40000);
    for (int i = 0; i < 4000; ++i) {
        pequeno[static_cast<std::size_t>(i)] = i * 5;
    }
    for (int i = 0; i < 40000; ++i) {
        grande[static_cast<std::size_t>(i)] = i * 5;
    }
    beremiz::escala("n=4000", 4000, [&pequeno]() {
        return contar_requisicoes_recentes(pequeno, 500).back();
    });
    beremiz::escala("n=40000", 40000, [&grande]() {
        return contar_requisicoes_recentes(grande, 500).back();
    });

    beremiz::finalizar();
    return 0;
}
