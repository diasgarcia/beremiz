/*
Exercício 12 — Boss LeetCode 560: Subarray Sum Equals K

Enunciado:
Dado um vetor de inteiros nums (que pode conter valores positivos, negativos e
zeros) e um inteiro k, conte quantos subarrays contíguos não vazios de nums
possuem soma exatamente igual a k. Implemente a função
contar_subarrays_soma_k(nums, k), devolvendo essa contagem em long long. Não
modifique o vetor recebido.

Exemplos:
    contar_subarrays_soma_k({1, 1, 1}, 2)              -> 2
    contar_subarrays_soma_k({1, 2, 3}, 3)              -> 2
    contar_subarrays_soma_k({0, 0, 0}, 0)              -> 6
    contar_subarrays_soma_k({1, -1, 0}, 0)             -> 3
    contar_subarrays_soma_k({-1, -1, 1}, 0)            -> 1
    contar_subarrays_soma_k({}, 0)                     -> 0
    contar_subarrays_soma_k({5}, 5)                    -> 1

Restrições:
    0 <= nums.size() <= 100_000
    -1'000'000'000 <= nums[i] <= 1'000'000'000
    -1'000'000'000'000 <= k <= 1'000'000'000'000
    Use long long para a soma acumulada e para o total de subarrays (evitando
    overflow quando todos os elementos são zero e k = 0).
    Não modifique o vetor recebido.
    Modo fundamentos: combine soma de prefixo acumulada com std::unordered_map
    de frequências de prefixos em passagem única. Não use bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio, onde n = nums.size().
    Espaço extra: O(n) para armazenar as frequências das somas de prefixo.
*/

#include <unordered_map>
#include <vector>

long long contar_subarrays_soma_k(const std::vector<int>& nums, long long k) {
    std::unordered_map<long long, long long> freq_prefixos;
    freq_prefixos.reserve(nums.size() + 1);
    freq_prefixos[0] = 1;

    long long soma_atual = 0;
    long long total = 0;

    for (int valor : nums) {
        soma_atual += static_cast<long long>(valor);
        if (auto it = freq_prefixos.find(soma_atual - k); it != freq_prefixos.end()) {
            total += it->second;
        }
        ++freq_prefixos[soma_atual];
    }

    return total;
}
