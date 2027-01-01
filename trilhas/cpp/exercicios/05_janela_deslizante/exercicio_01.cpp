/*
Exercício 01 — Maior Soma em Janela Fixa

Enunciado:
Dado um vetor de valores inteiros (que podem ser positivos, negativos ou zero)
e um inteiro k representando o tamanho fixo da janela, implemente a função
maior_soma_janela_fixa(valores, k), que devolve a maior soma possível entre
todos os subarrays contíguos de tamanho exatamente k. Caso o vetor esteja
vazio, k seja menor ou igual a zero, ou k seja maior que o tamanho do vetor,
não existe janela válida e a função deve devolver 0.

Exemplos:
    maior_soma_janela_fixa({2, 1, 5, 1, 3, 2}, 3)         -> 9
    maior_soma_janela_fixa({2, 3, 4, 1, 5}, 2)            -> 7
    maior_soma_janela_fixa({-5, -2, -8, -1, -4}, 2)       -> -5
    maior_soma_janela_fixa({10, -3, 4, 2}, 4)             -> 13
    maior_soma_janela_fixa({1, 2}, 5)                     -> 0
    maior_soma_janela_fixa({}, 3)                         -> 0

Restrições:
    0 <= valores.size() <= 100_000
    -1'000'000'000 <= valores[i] <= 1'000'000'000
    -100_000 <= k <= 100_000
    Acumule a soma em long long para evitar overflow de int de 32 bits.
    Não modifique o vetor de entrada.
    Modo fundamentos: use janela deslizante manual em O(n), sem bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(n), onde n = valores.size().
    Espaço extra: O(1).
*/

#include <cstddef>
#include <vector>

long long maior_soma_janela_fixa(const std::vector<long long>& valores, int k) {
    const int n = static_cast<int>(valores.size());
    if (k <= 0 || k > n) {
        return 0;
    }

    long long soma_janela = 0;
    for (int i = 0; i < k; ++i) {
        soma_janela += valores[static_cast<std::size_t>(i)];
    }

    long long melhor_soma = soma_janela;
    for (int direita = k; direita < n; ++direita) {
        soma_janela += valores[static_cast<std::size_t>(direita)];
        soma_janela -= valores[static_cast<std::size_t>(direita - k)];
        if (soma_janela > melhor_soma) {
            melhor_soma = soma_janela;
        }
    }

    return melhor_soma;
}
