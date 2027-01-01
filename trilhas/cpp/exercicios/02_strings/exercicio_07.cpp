/*
Exercício 07 — A Raiz das Tribos

Enunciado:
Um linguista compara dois nomes antigos para identificar a maior raiz inicial
compartilhada entre eles. Implemente a função
prefixo_comum_duas_palavras(a, b), que compara as duas strings posição a
posição a partir do índice 0 até o limite da menor string ou até encontrar o
primeiro caractere divergente, devolvendo o maior prefixo comum. Se alguma das
strings for vazia ou se elas já divergirem no primeiro caractere, devolva "".
Trate ambas as strings como somente leitura (não modifique as entradas).

Exemplos:
    prefixo_comum_duas_palavras("", "abc")           -> ""
    prefixo_comum_duas_palavras("flor", "floresta")  -> "flor"
    prefixo_comum_duas_palavras("caravana", "carta") -> "car"
    prefixo_comum_duas_palavras("sol", "lua")        -> ""
    prefixo_comum_duas_palavras("Bagda", "bagda")    -> ""
    prefixo_comum_duas_palavras("igual", "igual")    -> "igual"

Restrições:
    0 <= a.size(), b.size() <= 100_000
    Comparação exata caractere a caractere (case-sensitive).
    Não acesse índices além do tamanho da menor string.
    Não modifique as strings recebidas.
    Modo fundamentos: use laço manual (for/while). Proibido std::mismatch,
    std::accumulate, std::transform, std::copy_if, std::count_if,
    std::max_element, std::min_element, std::sort, std::stable_sort,
    std::unordered_map, std::unordered_set, std::map, std::set, <regex> e
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(min(|a|, |b|)) — percorre apenas até o primeiro caractere
    diferente ou o fim da menor string.
    Espaço extra: O(k) — tamanho k do prefixo devolvido.
*/

#include <cstddef>
#include <string>

std::string prefixo_comum_duas_palavras(const std::string& a, const std::string& b) {
    const std::size_t limite = a.size() < b.size() ? a.size() : b.size();
    std::string prefixo;
    prefixo.reserve(limite);

    std::size_t i = 0;
    while (i < limite && a[i] == b[i]) {
        prefixo.push_back(a[i]);
        ++i;
    }

    return prefixo;
}
