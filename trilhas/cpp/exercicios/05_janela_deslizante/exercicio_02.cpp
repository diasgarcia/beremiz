/*
Exercício 02 — Janelas Fixas com Média Acima do Limiar

Enunciado:
Dado um vetor de inteiros valores, um tamanho de janela k e um valor inteiro
limiar, implemente a função contar_janelas_acima_do_limiar(valores, k, limiar),
que devolve quantos subarrays contíguos de tamanho exatamente k possuem média
aritmética maior ou igual a limiar. Para evitar erros de ponto flutuante, use
aritmética inteira comparando a soma da janela contra limiar * k em long long.
Se o vetor estiver vazio, k <= 0 ou k > valores.size(), devolva 0.

Exemplos:
    contar_janelas_acima_do_limiar({2, 2, 2, 2, 5, 5, 5, 8}, 3, 4) -> 3
    contar_janelas_acima_do_limiar({11, 13, 17, 23, 29, 31, 7, 5, 2, 3}, 3, 5) -> 6
    contar_janelas_acima_do_limiar({1, 1, 1}, 3, 2)               -> 0
    contar_janelas_acima_do_limiar({5}, 1, 5)                     -> 1
    contar_janelas_acima_do_limiar({}, 2, 1)                      -> 0

Restrições:
    0 <= valores.size() <= 100_000
    -1'000'000'000 <= valores[i] <= 1'000'000'000
    -1'000'000'000 <= limiar <= 1'000'000'000
    Não modifique o vetor de entrada.
    Modo fundamentos: use janela deslizante de tamanho fixo em O(n), sem
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = valores.size().
    Espaço extra: O(1).
*/

#include <cstddef>
#include <vector>

int contar_janelas_acima_do_limiar(const std::vector<int>& valores, int k,
                                   int limiar) {
    const int n = static_cast<int>(valores.size());
    if (k <= 0 || k > n) {
        return 0;
    }

    const long long soma_alvo =
        static_cast<long long>(limiar) * static_cast<long long>(k);
    long long soma_janela = 0;
    for (int i = 0; i < k; ++i) {
        soma_janela += valores[static_cast<std::size_t>(i)];
    }

    int total = (soma_janela >= soma_alvo) ? 1 : 0;
    for (int direita = k; direita < n; ++direita) {
        soma_janela += valores[static_cast<std::size_t>(direita)];
        soma_janela -= valores[static_cast<std::size_t>(direita - k)];
        if (soma_janela >= soma_alvo) {
            ++total;
        }
    }

    return total;
}
