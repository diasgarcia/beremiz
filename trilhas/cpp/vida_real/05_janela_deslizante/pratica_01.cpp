/*
Prática 01 — Média Móvel de Séries Temporais

Enunciado:
Um painel de telemetria recebe uma série temporal de leituras diárias de
vendas (ou uso de CPU) e precisa calcular a média móvel simples para janelas
consecutivas de tamanho fixo janela. Implemente a função
calcular_media_movel(serie, janela), que recebe uma visão somente leitura
std::span<const double> e devolve um std::vector<double> contendo a média
aritmética de cada janela contígua de tamanho janela, na ordem em que aparece
na série. Caso janela seja 0 ou maior que serie.size(), devolva um vetor vazio.

Exemplos:
    calcular_media_movel({10.0, 20.0, 30.0, 40.0}, 2) -> {15.0, 25.0, 35.0}
    calcular_media_movel({10.0, 20.0, 30.0}, 3)       -> {20.0}
    calcular_media_movel({4.0, 8.0, 12.0}, 1)         -> {4.0, 8.0, 12.0}
    calcular_media_movel({10.0, 20.0}, 5)             -> {}
    calcular_media_movel({}, 3)                       -> {}

Restrições:
    0 <= serie.size() <= 100_000
    0 <= janela <= 100_000
    Modo vida_real: use recursos idiomáticos da STL C++20 como std::span,
    std::accumulate (para a janela inicial) e atualização incremental em O(n).

Complexidade esperada:
    Tempo: O(n), onde n = serie.size().
    Espaço extra: O(1) além do vetor de saída.
*/

#include <cstddef>
#include <numeric>
#include <span>
#include <vector>

std::vector<double> calcular_media_movel(std::span<const double> serie,
                                         std::size_t janela) {
    std::vector<double> medias;
    if (janela == 0 || janela > serie.size()) {
        return medias;
    }

    const std::size_t total_janelas = serie.size() - janela + 1;
    medias.reserve(total_janelas);

    const auto primeira = serie.subspan(0, janela);
    double soma_janela = std::accumulate(primeira.begin(), primeira.end(), 0.0);
    const double divisor = static_cast<double>(janela);
    medias.push_back(soma_janela / divisor);

    for (std::size_t direita = janela; direita < serie.size(); ++direita) {
        soma_janela += serie[direita] - serie[direita - janela];
        medias.push_back(soma_janela / divisor);
    }

    return medias;
}
