/*
Exercício 01 — Os Sinais do Escriba

Enunciado:
Um escriba de Bagdá revisa inscrições antigas em alfabeto latino e precisa
contar quantas vogais ASCII (a, e, i, o, u — tanto minúsculas quanto
maiúsculas) aparecem em cada trecho. Dígitos, espaços, sinais de pontuação e
consoantes devem ser ignorados. Implemente a função contar_vogais(texto), que
devolve a quantidade total de vogais encontradas. Para uma string vazia,
devolva 0. Trate a string recebida como somente leitura (não modifique a
entrada).

Exemplos:
    contar_vogais("")                        -> 0
    contar_vogais("a")                       -> 1
    contar_vogais("xyz")                     -> 0
    contar_vogais("Beremiz")                 -> 3
    contar_vogais("AEIOUaeiou")              -> 10
    contar_vogais("   123 !@#   ")           -> 0
    contar_vogais("O Homem que Calculava!")  -> 9

Restrições:
    0 <= texto.size() <= 100_000
    Todos os caracteres pertencem à tabela ASCII (0..127).
    Considere apenas as vogais sem acento: a, e, i, o, u, A, E, I, O, U.
    Não modifique a string recebida.
    Modo fundamentos: use laço manual (for/while). Proibido std::count_if,
    std::accumulate, std::transform, std::copy_if, std::max_element,
    std::min_element, std::sort, std::stable_sort, std::unordered_map,
    std::unordered_set, std::map, std::set, <regex> e bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada sobre os caracteres de texto.
    Espaço extra: O(1) — apenas o contador de vogais.
*/

#include <string>
#include <string_view>

namespace {

bool eh_vogal_ascii(char c) {
    constexpr std::string_view vogais = "aeiouAEIOU";
    for (char vogal : vogais) {
        if (c == vogal) {
            return true;
        }
    }
    return false;
}

}  // namespace

int contar_vogais(const std::string& texto) {
    int total = 0;

    for (char c : texto) {
        if (eh_vogal_ascii(c)) {
            ++total;
        }
    }

    return total;
}
