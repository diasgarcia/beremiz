/*
Prática 03 — Métricas de SLA em Lote de Latências

Enunciado:
Um serviço de observabilidade recebe um lote de latências de requisições HTTP
em milissegundos (latencias_ms) e um limite de SLA (limite_sla_ms). Implemente
a função calcular_metricas_sla(latencias_ms, limite_sla_ms), que devolve uma
struct MetricasSla contendo:
    - minima_ms: menor latência do lote (0 se o lote estiver vazio);
    - maxima_ms: maior latência do lote (0 se o lote estiver vazio);
    - media_ms: média inteira truncada das latências (soma / n, ou 0 se vazio);
    - violacoes_sla: quantidade de requisições estritamente acima de limite_sla_ms;
    - percentual_violacao: percentual inteiro truncado ((violacoes_sla * 100) / n,
      ou 0 se o lote estiver vazio).
Trate o vetor recebido como somente leitura (não modifique a entrada).

Exemplos:
    calcular_metricas_sla({}, 200)                            -> {0, 0, 0, 0, 0}
    calcular_metricas_sla({120}, 200)                         -> {120, 120, 120, 0, 0}
    calcular_metricas_sla({100, 200, 250, 350}, 200)          -> {100, 350, 225, 2, 50}
    calcular_metricas_sla({50, 60, 70}, 100)                  -> {50, 70, 60, 0, 0}
    calcular_metricas_sla({300, 400, 500}, 200)               -> {300, 500, 400, 3, 100}

Restrições:
    0 <= latencias_ms.size() <= 100_000
    0 <= latencias_ms[i] <= 1_000_000
    0 <= limite_sla_ms <= 1_000_000
    Uma requisição exatamente igual a limite_sla_ms NÃO viola o SLA (apenas
    latencia > limite_sla_ms).
    Acumule a soma em long long para evitar overflow de int.
    Não modifique o vetor recebido.
    Modo vida_real: recomenda-se o uso idiomático da STL C++20 (<algorithm>,
    <numeric>, <ranges>), como std::ranges::minmax_element, std::accumulate e
    std::ranges::count_if.

Complexidade esperada:
    Tempo: O(n) — passadas lineares da STL sobre latencias_ms.
    Espaço extra: O(1) — apenas acumuladores e iteradores.
*/

#include <algorithm>
#include <numeric>
#include <ostream>
#include <vector>

struct MetricasSla {
    int minima_ms;
    int maxima_ms;
    long long media_ms;
    int violacoes_sla;
    int percentual_violacao;

    bool operator==(const MetricasSla&) const = default;
};

inline std::ostream& operator<<(std::ostream& os, const MetricasSla& m) {
    return os << "{min=" << m.minima_ms
              << ", max=" << m.maxima_ms
              << ", media=" << m.media_ms
              << ", violacoes=" << m.violacoes_sla
              << ", pct=" << m.percentual_violacao << "%}";
}

MetricasSla calcular_metricas_sla(const std::vector<int>& latencias_ms,
                                  int limite_sla_ms) {
    if (latencias_ms.empty()) {
        return MetricasSla{0, 0, 0, 0, 0};
    }

    const auto [it_min, it_max] = std::ranges::minmax_element(latencias_ms);
    const long long soma = std::accumulate(latencias_ms.begin(), latencias_ms.end(), 0LL);
    const long long n = static_cast<long long>(latencias_ms.size());
    const long long violacoes = std::ranges::count_if(
        latencias_ms,
        [limite_sla_ms](int ms) { return ms > limite_sla_ms; }
    );

    return MetricasSla{
        *it_min,
        *it_max,
        soma / n,
        static_cast<int>(violacoes),
        static_cast<int>((violacoes * 100LL) / n)
    };
}
