/*
Prática 01 — Consolidação de Carrinho de Compras

Enunciado:
Em um serviço de checkout de e-commerce, um carrinho de compras é representado
por uma lista de itens (ItemCarrinho), onde cada item possui preco_centavos
(valor unitário em centavos), quantidade e elegivel_desconto (indica se o item
participa da campanha promocional). Implemente a função
calcular_total_carrinho(itens, desconto_percentual), que devolve o valor total
líquido do carrinho em centavos (long long). Para cada item, o subtotal bruto é
preco_centavos * quantidade; se o item for elegivel_desconto e
desconto_percentual > 0, aplica-se o desconto inteiro truncado
(subtotal * desconto_percentual) / 100, cobrando subtotal - desconto.
Se o carrinho estiver vazio, devolva 0. Trate a lista recebida como somente
leitura (não modifique a entrada).

Exemplos:
    calcular_total_carrinho({}, 10)                                            -> 0
    calcular_total_carrinho({{1000, 2, true}}, 10)                             -> 1800
    calcular_total_carrinho({{1000, 2, false}}, 10)                            -> 2000
    calcular_total_carrinho({{1999, 1, true}, {500, 3, false}}, 15)            -> 3200
    calcular_total_carrinho({{2500, 4, true}}, 0)                              -> 10000
    calcular_total_carrinho({{1000, 2, true}}, 100)                            -> 0

Restrições:
    0 <= itens.size() <= 100_000
    0 <= preco_centavos <= 10_000_000
    0 <= quantidade <= 10_000
    0 <= desconto_percentual <= 100
    Os subtotais e o valor final cabem em long long.
    Não modifique o vetor recebido.
    Modo vida_real: recomenda-se o uso idiomático da STL C++20 (<numeric>,
    <algorithm>, <ranges>), como std::accumulate com valor inicial 0LL.

Complexidade esperada:
    Tempo: O(n) — uma passada pelos itens via std::accumulate.
    Espaço extra: O(1) — sem alocação de vetores intermediários.
*/

#include <numeric>
#include <vector>

struct ItemCarrinho {
    long long preco_centavos;
    int quantidade;
    bool elegivel_desconto;
};

long long calcular_total_carrinho(const std::vector<ItemCarrinho>& itens,
                                  int desconto_percentual) {
    return std::accumulate(
        itens.begin(),
        itens.end(),
        0LL,
        [desconto_percentual](long long acumulado, const ItemCarrinho& item) {
            const long long bruto = item.preco_centavos * item.quantidade;
            const long long desconto =
                item.elegivel_desconto ? (bruto * desconto_percentual) / 100 : 0LL;
            return acumulado + (bruto - desconto);
        }
    );
}
