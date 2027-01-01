/*
Exercício 08 — Pares Únicos com Soma Alvo

Enunciado:
Dado um vetor de inteiros nums_ordenados já ordenado em ordem não decrescente
(podendo conter elementos duplicados, negativos e zeros) e um inteiro alvo,
encontre todos os pares distintos de valores {a, b} (com a <= b) que existem
em posições distintas do vetor e satisfazem a + b == alvo. Implemente a função
pares_unicos_soma(nums_ordenados, alvo), devolvendo os pares em ordem
lexicográfica crescente e sem repetições. Não use HashSet: pule os elementos
duplicados diretamente com dois ponteiros convergentes. Não modifique o vetor
recebido.

Exemplos:
    pares_unicos_soma({1, 1, 2, 2, 3, 4, 4, 5}, 6) -> {{1, 5}, {2, 4}}
    pares_unicos_soma({2, 2, 2, 2}, 4)             -> {{2, 2}}
    pares_unicos_soma({-3, -3, 0, 3, 3}, 0)        -> {{-3, 3}}
    pares_unicos_soma({1, 2, 3}, 10)               -> {}
    pares_unicos_soma({}, 0)                       -> {}

Restrições:
    0 <= nums_ordenados.size() <= 100_000
    nums_ordenados está garantidamente ordenado em ordem não decrescente.
    Calcule a soma em long long para evitar overflow.
    Cada par de valores {a, b} deve aparecer no máximo uma vez na saída.
    Não use std::unordered_set nem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = nums_ordenados.size().
    Espaço extra: O(1) auxiliar (além do vetor de saída).
*/

#include <vector>

std::vector<std::vector<int>> pares_unicos_soma(
    const std::vector<int>& nums_ordenados, int alvo) {
    std::vector<std::vector<int>> pares;
    int esq = 0;
    int dir = static_cast<int>(nums_ordenados.size()) - 1;
    const long long alvo_ll = static_cast<long long>(alvo);

    while (esq < dir) {
        const int val_esq = nums_ordenados[static_cast<std::size_t>(esq)];
        const int val_dir = nums_ordenados[static_cast<std::size_t>(dir)];
        const long long soma = static_cast<long long>(val_esq) + val_dir;

        if (soma == alvo_ll) {
            pares.push_back({val_esq, val_dir});
            ++esq;
            --dir;
            while (esq < dir && nums_ordenados[static_cast<std::size_t>(esq)] == val_esq) {
                ++esq;
            }
            while (esq < dir && nums_ordenados[static_cast<std::size_t>(dir)] == val_dir) {
                --dir;
            }
        } else if (soma < alvo_ll) {
            ++esq;
        } else {
            --dir;
        }
    }

    return pares;
}
