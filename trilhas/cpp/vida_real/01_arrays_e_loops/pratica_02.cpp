/*
Prática 02 — Resumo de Transações Financeiras Mensais

Enunciado:
Um serviço de extrato bancário recebe a lista de lançamentos do mês em
centavos (valores positivos representam receitas, valores negativos representam
despesas e zeros representam lançamentos neutros). Implemente a função
resumir_transacoes(lancamentos), que devolve uma struct ResumoFinanceiro com:
    - total_receitas: soma de todos os valores estritamente positivos;
    - total_despesas: soma de todos os valores estritamente negativos (negativo
      ou 0 se não houver despesas);
    - saldo: soma líquida de todos os lançamentos (total_receitas + total_despesas);
    - maior_receita: maior valor positivo encontrado (0 se não houver receitas);
    - qtd_despesas: quantidade de lançamentos estritamente negativos.
Trate o vetor recebido como somente leitura (não modifique a entrada).

Exemplos:
    resumir_transacoes({})                         -> {0, 0, 0, 0, 0}
    resumir_transacoes({1000, -400, 2500, -100})   -> {3500, -500, 3000, 2500, 2}
    resumir_transacoes({-300, -700})               -> {0, -1000, -1000, 0, 2}
    resumir_transacoes({0, 0, 0})                  -> {0, 0, 0, 0, 0}

Restrições:
    0 <= lancamentos.size() <= 100_000
    -1'000'000'000'000 <= lancamentos[i] <= 1'000'000'000'000
    Todas as somas cabem em long long.
    Não modifique o vetor recebido.
    Modo vida_real: recomenda-se o uso idiomático da STL C++20 (<numeric>,
    <algorithm>, <ranges>), como std::accumulate, std::ranges::count_if e
    std::ranges::max_element.

Complexidade esperada:
    Tempo: O(n) — passadas lineares da STL sobre lancamentos.
    Espaço extra: O(1) — apenas acumuladores e iteradores.
*/

#include <algorithm>
#include <numeric>
#include <ostream>
#include <vector>

struct ResumoFinanceiro {
    long long total_receitas;
    long long total_despesas;
    long long saldo;
    long long maior_receita;
    int qtd_despesas;

    bool operator==(const ResumoFinanceiro&) const = default;
};

inline std::ostream& operator<<(std::ostream& os, const ResumoFinanceiro& r) {
    return os << "{receitas=" << r.total_receitas
              << ", despesas=" << r.total_despesas
              << ", saldo=" << r.saldo
              << ", maior_receita=" << r.maior_receita
              << ", qtd_despesas=" << r.qtd_despesas << "}";
}

ResumoFinanceiro resumir_transacoes(const std::vector<long long>& lancamentos) {
    const long long total_receitas = std::accumulate(
        lancamentos.begin(), lancamentos.end(), 0LL,
        [](long long acc, long long v) { return v > 0 ? acc + v : acc; }
    );
    const long long total_despesas = std::accumulate(
        lancamentos.begin(), lancamentos.end(), 0LL,
        [](long long acc, long long v) { return v < 0 ? acc + v : acc; }
    );
    const auto it_max = std::ranges::max_element(lancamentos);
    const long long maior_receita =
        (it_max != lancamentos.end() && *it_max > 0) ? *it_max : 0LL;
    const int qtd_despesas = static_cast<int>(
        std::ranges::count_if(lancamentos, [](long long v) { return v < 0; })
    );

    return ResumoFinanceiro{
        total_receitas,
        total_despesas,
        total_receitas + total_despesas,
        maior_receita,
        qtd_despesas
    };
}
