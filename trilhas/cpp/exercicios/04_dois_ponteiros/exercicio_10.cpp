/*
Exercício 10 — Boss LeetCode 15: 3Sum

Enunciado:
Dado um vetor de inteiros nums (não necessariamente ordenado), encontre todas
as triplas distintas {a, b, c} (com a <= b <= c) formadas por três posições
distintas i, j, k tais que nums[i] + nums[j] + nums[k] == 0. Implemente a
função tres_somas_zero(nums), devolvendo todas as triplas únicas em ordem
lexicográfica crescente. A solução não deve conter triplas duplicadas e não
deve modificar o vetor recebido.

Exemplos:
    tres_somas_zero({-1, 0, 1, 2, -1, -4}) -> {{-1, -1, 2}, {-1, 0, 1}}
    tres_somas_zero({0, 1, 1})             -> {}
    tres_somas_zero({0, 0, 0})             -> {{0, 0, 0}}
    tres_somas_zero({0, 0, 0, 0})          -> {{0, 0, 0}}
    tres_somas_zero({})                    -> {}

Restrições:
    0 <= nums.size() <= 5_000
    -1'000'000'000 <= nums[i] <= 1'000'000'000
    Ordene uma cópia do vetor, fixe o primeiro elemento pulando duplicados e
    aplique dois ponteiros no restante (redução 3Sum -> 2Sum) sem usar HashSet.
    Use long long nas somas para evitar overflow.
    Não modifique o vetor recebido. Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n²), onde n = nums.size().
    Espaço extra: O(n) para a cópia ordenada (além da saída).
*/

#include <algorithm>
#include <vector>

void buscar_pares_para_fixo(const std::vector<int>& ordenados,
                            int indice_fixo,
                            std::vector<std::vector<int>>& triplas) {
    const int fixo = ordenados[static_cast<std::size_t>(indice_fixo)];
    int esq = indice_fixo + 1;
    int dir = static_cast<int>(ordenados.size()) - 1;

    while (esq < dir) {
        const int val_esq = ordenados[static_cast<std::size_t>(esq)];
        const int val_dir = ordenados[static_cast<std::size_t>(dir)];
        const long long soma =
            static_cast<long long>(fixo) + val_esq + val_dir;

        if (soma == 0) {
            triplas.push_back({fixo, val_esq, val_dir});
            ++esq;
            --dir;
            while (esq < dir && ordenados[static_cast<std::size_t>(esq)] == val_esq) {
                ++esq;
            }
            while (esq < dir && ordenados[static_cast<std::size_t>(dir)] == val_dir) {
                --dir;
            }
        } else if (soma < 0) {
            ++esq;
        } else {
            --dir;
        }
    }
}

std::vector<std::vector<int>> tres_somas_zero(const std::vector<int>& nums) {
    std::vector<std::vector<int>> triplas;
    if (nums.size() < 3) {
        return triplas;
    }

    std::vector<int> ordenados = nums;
    std::sort(ordenados.begin(), ordenados.end());

    const int n = static_cast<int>(ordenados.size());
    for (int i = 0; i < n - 2; ++i) {
        const int atual = ordenados[static_cast<std::size_t>(i)];
        if (atual > 0) {
            break;
        }
        if (i > 0 && atual == ordenados[static_cast<std::size_t>(i - 1)]) {
            continue;
        }
        buscar_pares_para_fixo(ordenados, i, triplas);
    }

    return triplas;
}
