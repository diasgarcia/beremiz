/*
Exercício 08 — Boss LeetCode 1: Two Sum

Enunciado:
Dado um vetor de inteiros nums e um inteiro alvo, encontre dois índices
distintos i e j (com i < j) tais que nums[i] + nums[j] == alvo. Implemente a
função dois_elementos_soma(nums, alvo), devolvendo {i, j}. Se não existir
nenhum par válido, devolva {}. Caso exista mais de um par possível, devolva o
primeiro encontrado em uma passagem da esquerda para a direita (com i sendo o
índice do complemento visto anteriormente). O mesmo índice nunca pode ser
reutilizado duas vezes. Não modifique o vetor recebido.

Exemplos:
    dois_elementos_soma({2, 7, 11, 15}, 9)      -> {0, 1}
    dois_elementos_soma({3, 2, 4}, 6)           -> {1, 2}
    dois_elementos_soma({3, 3}, 6)              -> {0, 1}
    dois_elementos_soma({3, 1, 4}, 6)           -> {}
    dois_elementos_soma({-3, 4, 3, 90}, 0)      -> {0, 2}
    dois_elementos_soma({}, 5)                  -> {}

Restrições:
    0 <= nums.size() <= 100_000
    -1'000'000'000 <= nums[i], alvo <= 1'000'000'000
    Calcule o complemento em long long para evitar overflow em valores extremos.
    Não modifique o vetor recebido.
    Modo fundamentos: use std::unordered_map em passagem única, consultando o
    complemento antes de armazenar o índice atual. Não use std::sort nem
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) médio, onde n = nums.size().
    Espaço extra: O(n) para armazenar valor -> índice já visto.
*/

#include <unordered_map>
#include <vector>

std::vector<int> dois_elementos_soma(const std::vector<int>& nums, int alvo) {
    std::unordered_map<long long, int> indices_vistos;
    indices_vistos.reserve(nums.size());

    for (std::size_t i = 0; i < nums.size(); ++i) {
        const long long atual = static_cast<long long>(nums[i]);
        const long long complemento = static_cast<long long>(alvo) - atual;
        if (auto it = indices_vistos.find(complemento); it != indices_vistos.end()) {
            return {it->second, static_cast<int>(i)};
        }
        indices_vistos.try_emplace(atual, static_cast<int>(i));
    }

    return {};
}
