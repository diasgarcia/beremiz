/*
Exercício 08 — O Inventário de Letras

Enunciado:
Dois pergaminhos contêm palavras formadas exclusivamente por letras minúsculas
ASCII ('a' até 'z'). Eles são considerados anagramas quando possuem exatamente
as mesmas letras com exatamente as mesmas quantidades, independentemente da
ordem. Implemente a função sao_anagramas_minusculos(a, b), que devolve true
se a e b forem anagramas e false caso contrário. Utilize um array de contagem
de tamanho fixo (26 posições) indexado por (c - 'a'), sem ordenar as strings e
sem usar mapas/hash. Duas strings vazias são anagramas. Trate ambas as strings
como somente leitura (não modifique as entradas).

Exemplos:
    sao_anagramas_minusculos("", "")               -> true
    sao_anagramas_minusculos("a", "a")             -> true
    sao_anagramas_minusculos("a", "b")             -> false
    sao_anagramas_minusculos("roma", "amor")       -> true
    sao_anagramas_minusculos("anagram", "nagaram") -> true
    sao_anagramas_minusculos("rat", "car")         -> false
    sao_anagramas_minusculos("aab", "abb")         -> false
    sao_anagramas_minusculos("abc", "ab")          -> false

Restrições:
    0 <= a.size(), b.size() <= 100_000
    Todos os caracteres de a e b pertencem ao intervalo 'a'..'z'.
    Não modifique as strings recebidas.
    Modo fundamentos: use std::array<int, 26> e laços manuais (for/while).
    Proibido std::sort, std::stable_sort, std::unordered_map,
    std::unordered_set, std::map, std::set, std::accumulate, std::transform,
    std::copy_if, std::count_if, std::max_element, std::min_element, <regex> e
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma passada pelas strings e verificação fixa das 26 letras.
    Espaço extra: O(1) — array fixo de 26 inteiros.
*/

#include <array>
#include <cstddef>
#include <string>

bool sao_anagramas_minusculos(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) {
        return false;
    }

    std::array<int, 26> frequencia{};
    for (std::size_t i = 0; i < a.size(); ++i) {
        ++frequencia[static_cast<std::size_t>(a[i] - 'a')];
        --frequencia[static_cast<std::size_t>(b[i] - 'a')];
    }

    for (int saldo : frequencia) {
        if (saldo != 0) {
            return false;
        }
    }

    return true;
}
