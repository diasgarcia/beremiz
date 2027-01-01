/*
Exercício 06 — Maior Substring com no Máximo K Caracteres Distintos

Enunciado:
Dada uma string ASCII texto e um inteiro k, implemente a função
maior_substring_com_k_distintos(texto, k), que devolve o comprimento da maior
substring contígua de texto que contém no máximo k caracteres distintos. Se
texto estiver vazia ou k <= 0, devolva 0.

Exemplos:
    maior_substring_com_k_distintos("eceba", 2)       -> 3
    maior_substring_com_k_distintos("aa", 1)          -> 2
    maior_substring_com_k_distintos("araaci", 2)      -> 4
    maior_substring_com_k_distintos("cbbebi", 3)      -> 5
    maior_substring_com_k_distintos("abcdef", 10)     -> 6
    maior_substring_com_k_distintos("", 2)            -> 0

Restrições:
    0 <= texto.size() <= 100_000
    -10 <= k <= 100_000
    texto contém apenas caracteres ASCII (0..127).
    Não modifique a string recebida.
    Modo fundamentos: use janela deslizante variável com tabela de frequências
    em O(n), sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = texto.size().
    Espaço extra: O(1) usando std::array<int, 256>.
*/

#include <array>
#include <cstddef>
#include <string>

int maior_substring_com_k_distintos(const std::string& texto, int k) {
    if (texto.empty() || k <= 0) {
        return 0;
    }

    std::array<int, 256> freq{};
    int distintos = 0;
    int esquerda = 0;
    int melhor = 0;
    const int n = static_cast<int>(texto.size());

    for (int direita = 0; direita < n; ++direita) {
        const auto c_dir = static_cast<unsigned char>(
            texto[static_cast<std::size_t>(direita)]);
        if (freq[c_dir] == 0) {
            ++distintos;
        }
        ++freq[c_dir];

        while (distintos > k) {
            const auto c_esq = static_cast<unsigned char>(
                texto[static_cast<std::size_t>(esquerda)]);
            --freq[c_esq];
            if (freq[c_esq] == 0) {
                --distintos;
            }
            ++esquerda;
        }

        const int comprimento = direita - esquerda + 1;
        if (comprimento > melhor) {
            melhor = comprimento;
        }
    }

    return melhor;
}
