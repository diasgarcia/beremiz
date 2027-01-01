/*
Exercício 11 — Boss LeetCode 49: Group Anagrams

Enunciado:
Dada uma lista de palavras compostas apenas por letras minúsculas de 'a' a 'z',
agrupe todas as palavras que são anagramas entre si. Implemente a função
agrupar_anagramas(palavras), devolvendo um vetor de grupos. Para que a resposta
seja determinística sem necessidade de ordenação, os grupos devem aparecer na
ordem da primeira aparição de cada grupo na entrada, e as palavras dentro de
cada grupo devem manter a ordem original de entrada. Não modifique o vetor
recebido.

Exemplos:
    agrupar_anagramas({"eat", "tea", "tan", "ate", "nat", "bat"})
        -> {{"eat", "tea", "ate"}, {"tan", "nat"}, {"bat"}}
    agrupar_anagramas({""})             -> {{""}}
    agrupar_anagramas({"a"})            -> {{"a"}}
    agrupar_anagramas({})               -> {}

Restrições:
    0 <= palavras.size() <= 20_000
    Cada palavra contém apenas letras minúsculas 'a'..'z' (ou é vazia "").
    Evite colisões de chave usando delimitadores explícitos entre as 26
    contagens de frequência.
    Modo fundamentos: gere a chave canônica por contagem das 26 letras em O(k)
    e agrupe com std::unordered_map. Não use std::sort nem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n * k) médio, onde n = palavras.size() e k é o tamanho médio das
    palavras.
    Espaço extra: O(n * k) para armazenar grupos e chaves canônicas.
*/

#include <array>
#include <string>
#include <unordered_map>
#include <vector>

std::string chave_anagrama(const std::string& palavra) {
    std::array<int, 26> contagem{};
    for (char c : palavra) {
        ++contagem[static_cast<std::size_t>(c - 'a')];
    }

    std::string chave;
    chave.reserve(64);
    for (int qtd : contagem) {
        chave.push_back('#');
        chave += std::to_string(qtd);
    }
    return chave;
}

std::vector<std::vector<std::string>> agrupar_anagramas(
    const std::vector<std::string>& palavras) {
    std::vector<std::vector<std::string>> grupos;
    std::unordered_map<std::string, std::size_t> indice_por_chave;
    indice_por_chave.reserve(palavras.size());

    for (const std::string& palavra : palavras) {
        const std::string chave = chave_anagrama(palavra);
        auto [it, inserido] = indice_por_chave.try_emplace(chave, grupos.size());
        if (inserido) {
            grupos.emplace_back();
        }
        grupos[it->second].push_back(palavra);
    }

    return grupos;
}
