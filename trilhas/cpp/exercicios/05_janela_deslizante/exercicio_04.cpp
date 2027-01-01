/*
Exercício 04 — Best Time to Buy and Sell Stock (LeetCode 121)

Enunciado:
Dado um vetor precos onde precos[i] representa o preço de uma ação no dia i,
implemente a função melhor_lucro_acao(precos), que devolve o lucro máximo
possível escolhendo um único dia para comprar a ação e um dia posterior para
vendê-la. Se não for possível obter lucro positivo (ou se houver menos de dois
dias), devolva 0.

Exemplos:
    melhor_lucro_acao({7, 1, 5, 3, 6, 4}) -> 5
    melhor_lucro_acao({7, 6, 4, 3, 1})    -> 0
    melhor_lucro_acao({2, 4, 1})          -> 2
    melhor_lucro_acao({1, 2})             -> 1
    melhor_lucro_acao({5})                -> 0
    melhor_lucro_acao({})                 -> 0

Restrições:
    0 <= precos.size() <= 100_000
    0 <= precos[i] <= 100_000
    A venda deve ocorrer estritamente depois da compra (compra < venda).
    Não modifique o vetor de entrada.
    Modo fundamentos: use janela deslizante de dois ponteiros (compra à
    esquerda e venda à direita) em O(n), sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = precos.size().
    Espaço extra: O(1).
*/

#include <cstddef>
#include <vector>

int melhor_lucro_acao(const std::vector<int>& precos) {
    if (precos.size() < 2) {
        return 0;
    }

    std::size_t compra = 0;
    int melhor_lucro = 0;

    for (std::size_t venda = 1; venda < precos.size(); ++venda) {
        if (precos[venda] < precos[compra]) {
            compra = venda;
        } else {
            const int lucro_atual = precos[venda] - precos[compra];
            if (lucro_atual > melhor_lucro) {
                melhor_lucro = lucro_atual;
            }
        }
    }

    return melhor_lucro;
}
