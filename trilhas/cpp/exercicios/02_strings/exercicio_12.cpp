/*
Exercício 12 — Longest Common Prefix (LeetCode 14)

Enunciado:
Escreva uma função para encontrar o maior prefixo comum entre um vetor de
strings strs. Se não houver prefixo comum (ou se o vetor estiver vazio),
devolva uma string vazia "". Implemente a função longest_common_prefix(strs),
comparando as strings coluna a coluna até o limite da menor ou até a primeira
divergência. Trate o vetor recebido como somente leitura (não modifique a
entrada).

Exemplos:
    longest_common_prefix({})                                 -> ""
    longest_common_prefix({"unico"})                          -> "unico"
    longest_common_prefix({"flower", "flow", "flight"})       -> "fl"
    longest_common_prefix({"dog", "racecar", "car"})          -> ""
    longest_common_prefix({"ab", "a"})                        -> "a"
    longest_common_prefix({"igual", "igual", "igual"})        -> "igual"
    longest_common_prefix({"abc", "", "ab"})                  -> ""

Restrições:
    0 <= strs.size() <= 10_000
    0 <= strs[i].size() <= 1_000
    Comparação exata (maiúsculas e minúsculas são distintas).
    Não modifique o vetor nem as strings recebidas.
    Modo fundamentos: use laços manuais (for/while). Proibido std::sort,
    std::stable_sort, std::accumulate, std::transform, std::copy_if,
    std::count_if, std::max_element, std::min_element, std::unordered_map,
    std::unordered_set, std::map, std::set, <regex> e bibliotecas externas.

Complexidade esperada:
    Tempo: O(S) — onde S é a soma dos comprimentos comparados (no pior caso,
    k * m com k strings e prefixo comum de tamanho m).
    Espaço extra: O(m) — buffer para o prefixo devolvido.
*/

#include <cstddef>
#include <string>
#include <vector>

std::string longest_common_prefix(const std::vector<std::string>& strs) {
    if (strs.empty()) {
        return "";
    }

    const std::string& referencia = strs[0];
    std::string prefixo;
    prefixo.reserve(referencia.size());

    for (std::size_t col = 0; col < referencia.size(); ++col) {
        const char esperado = referencia[col];
        for (std::size_t linha = 1; linha < strs.size(); ++linha) {
            if (col >= strs[linha].size() || strs[linha][col] != esperado) {
                return prefixo;
            }
        }
        prefixo.push_back(esperado);
    }

    return prefixo;
}
