/*
Exercício 08 — Longest Repeating Character Replacement (LeetCode 424)

Enunciado:
Dada uma string texto composta apenas por letras maiúsculas de A até Z e um
inteiro não negativo k, você pode escolher qualquer caractere da string e
substituí-lo por qualquer outra letra maiúscula, realizando no máximo k
substituições no total. Implemente a função
maior_substring_apos_substituicoes(texto, k), que devolve o comprimento da
maior substring contígua composta por letras idênticas que pode ser obtida
após realizar no máximo k substituições. Se texto estiver vazia, devolva 0.

Exemplos:
    maior_substring_apos_substituicoes("ABAB", 2)    -> 4
    maior_substring_apos_substituicoes("AABABBA", 1) -> 4
    maior_substring_apos_substituicoes("AAAA", 0)    -> 4
    maior_substring_apos_substituicoes("ABCD", 0)    -> 1
    maior_substring_apos_substituicoes("", 2)        -> 0

Restrições:
    0 <= texto.size() <= 100_000
    0 <= k <= texto.size() (se k > texto.size(), toda a string pode ficar igual)
    texto contém apenas letras maiúsculas ('A'..'Z').
    Não modifique a string recebida.
    Modo fundamentos: use janela deslizante com contagem de frequências em
    std::array<int, 26> e controle da maior frequência da janela em O(n), sem
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = texto.size().
    Espaço extra: O(1) usando std::array<int, 26>.
*/

#include <array>
#include <cstddef>
#include <string>

int maior_substring_apos_substituicoes(const std::string& texto, int k) {
    if (texto.empty()) {
        return 0;
    }

    std::array<int, 26> freq{};
    int esquerda = 0;
    int freq_maxima = 0;
    int melhor = 0;
    const int n = static_cast<int>(texto.size());

    for (int direita = 0; direita < n; ++direita) {
        const auto idx_dir = static_cast<std::size_t>(
            texto[static_cast<std::size_t>(direita)] - 'A');
        ++freq[idx_dir];
        if (freq[idx_dir] > freq_maxima) {
            freq_maxima = freq[idx_dir];
        }

        while ((direita - esquerda + 1) - freq_maxima > k) {
            const auto idx_esq = static_cast<std::size_t>(
                texto[static_cast<std::size_t>(esquerda)] - 'A');
            --freq[idx_esq];
            ++esquerda;
        }

        const int comprimento = direita - esquerda + 1;
        if (comprimento > melhor) {
            melhor = comprimento;
        }
    }

    return melhor;
}
