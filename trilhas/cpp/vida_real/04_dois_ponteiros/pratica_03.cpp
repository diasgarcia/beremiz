/*
Prática 03 — Emparelhamento de Ofertas em Livro de Ordens (Vida Real)

Enunciado:
Um motor de precificação precisa combinar um item de uma lista de compras
(preços inteiros positivos ou negativos) e um item de uma lista de vendas para
executar um pacote dentro de um orçamento máximo (orcamento). Implemente a
função melhor_par_no_orcamento(compras, vendas, orcamento), que encontra um par
(compra, venda) cuja soma compra + venda seja a maior possível sem ultrapassar
orcamento (compra + venda <= orcamento). Em caso de empate na maior soma,
escolha o par com menor valor de compra. Se alguma lista estiver vazia ou
nenhum par couber no orçamento, devolva {0, 0, false}. Receba as listas via
std::span<const long long> (C++20) sem modificar as entradas.

Exemplos:
    compras = {20, 50, 30}, vendas = {40, 15, 60}, orcamento = 75
        -> {compra=30, venda=40, encontrado=true} (soma 70)
    compras = {10, 20}, vendas = {20, 30}, orcamento = 40
        -> {compra=10, venda=30, encontrado=true} (empate soma 40: menor compra)
    compras = {50, 60}, vendas = {50, 60}, orcamento = 80
        -> {0, 0, false}

Restrições:
    0 <= compras.size(), vendas.size() <= 100_000
    Use cópias ordenadas com std::sort e dois ponteiros opostos (i avançando em
    compras e j recuando em vendas) em O(n log n + m log m).
    Modo vida_real: use std::span e std::sort da STL C++20.

Complexidade esperada:
    Tempo: O(n log n + m log m), onde n = compras.size() e m = vendas.size().
    Espaço extra: O(n + m) para as cópias ordenadas.
*/

#include <algorithm>
#include <span>
#include <vector>

struct ParOfertas {
    long long compra;
    long long venda;
    bool encontrado;

    bool operator==(const ParOfertas&) const = default;
};

ParOfertas melhor_par_no_orcamento(std::span<const long long> compras,
                                   std::span<const long long> vendas,
                                   long long orcamento) {
    if (compras.empty() || vendas.empty()) {
        return {0, 0, false};
    }

    std::vector<long long> c_ord(compras.begin(), compras.end());
    std::vector<long long> v_ord(vendas.begin(), vendas.end());
    std::sort(c_ord.begin(), c_ord.end());
    std::sort(v_ord.begin(), v_ord.end());

    ParOfertas melhor{0, 0, false};
    long long melhor_soma = 0;

    int i = 0;
    int j = static_cast<int>(v_ord.size()) - 1;
    const int n = static_cast<int>(c_ord.size());

    while (i < n && j >= 0) {
        const long long c = c_ord[static_cast<std::size_t>(i)];
        const long long v = v_ord[static_cast<std::size_t>(j)];
        const long long soma = c + v;

        if (soma <= orcamento) {
            if (!melhor.encontrado || soma > melhor_soma) {
                melhor_soma = soma;
                melhor = {c, v, true};
            }
            ++i;
        } else {
            --j;
        }
    }

    return melhor;
}
