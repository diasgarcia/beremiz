/*
Exercício 05 — Minimum Size Subarray Sum (LeetCode 209)

Enunciado:
Dado um inteiro positivo alvo e um vetor de inteiros positivos numeros,
implemente a função menor_subarray_com_soma_alvo(alvo, numeros), que devolve
o menor comprimento possível de um subarray contíguo cuja soma seja maior ou
igual a alvo. Se não existir nenhum subarray com soma maior ou igual a alvo
(ou se a entrada estiver vazia / alvo <= 0), devolva 0.

Exemplos:
    menor_subarray_com_soma_alvo(7, {2, 3, 1, 2, 4, 3})       -> 2
    menor_subarray_com_soma_alvo(4, {1, 4, 4})                -> 1
    menor_subarray_com_soma_alvo(11, {1, 1, 1, 1, 1, 1, 1, 1}) -> 0
    menor_subarray_com_soma_alvo(15, {5, 1, 3, 5, 10, 7, 4, 9, 2, 8}) -> 2
    menor_subarray_com_soma_alvo(5, {})                       -> 0

Restrições:
    0 <= numeros.size() <= 100_000
    1 <= numeros[i] <= 1'000'000'000
    1 <= alvo <= 1'000'000'000'000
    Acumule a soma em long long para evitar overflow.
    Não modifique o vetor de entrada.
    Modo fundamentos: use janela deslizante variável com encolhimento em O(n),
    sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = numeros.size().
    Espaço extra: O(1).
*/

#include <cstddef>
#include <vector>

int menor_subarray_com_soma_alvo(long long alvo,
                                 const std::vector<int>& numeros) {
    if (alvo <= 0 || numeros.empty()) {
        return 0;
    }

    const int n = static_cast<int>(numeros.size());
    int esquerda = 0;
    int menor_comprimento = n + 1;
    long long soma_janela = 0;

    for (int direita = 0; direita < n; ++direita) {
        soma_janela += numeros[static_cast<std::size_t>(direita)];
        while (soma_janela >= alvo) {
            const int comprimento = direita - esquerda + 1;
            if (comprimento < menor_comprimento) {
                menor_comprimento = comprimento;
            }
            soma_janela -= numeros[static_cast<std::size_t>(esquerda)];
            ++esquerda;
        }
    }

    return menor_comprimento > n ? 0 : menor_comprimento;
}
