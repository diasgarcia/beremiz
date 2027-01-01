/*
Exercício 07 — Longest Substring Without Repeating Characters (LeetCode 3)

Enunciado:
Dada uma string ASCII texto, implemente a função
maior_substring_sem_repeticao(texto), que devolve o comprimento da maior
substring contígua sem nenhum caractere repetido. Se a string estiver vazia,
devolva 0.

Exemplos:
    maior_substring_sem_repeticao("abcabcbb") -> 3
    maior_substring_sem_repeticao("bbbbb")    -> 1
    maior_substring_sem_repeticao("pwwkew")   -> 3
    maior_substring_sem_repeticao("abba")     -> 2
    maior_substring_sem_repeticao("")         -> 0

Restrições:
    0 <= texto.size() <= 100_000
    texto pode conter letras, dígitos, espaços e símbolos ASCII.
    Não modifique a string recebida.
    Modo fundamentos: use janela deslizante com registro da última posição de
    cada caractere em O(n), sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = texto.size().
    Espaço extra: O(1) usando std::array<int, 256>.
*/

#include <array>
#include <cstddef>
#include <string>

int maior_substring_sem_repeticao(const std::string& texto) {
    std::array<int, 256> ultima_posicao;
    ultima_posicao.fill(-1);

    int esquerda = 0;
    int melhor = 0;
    const int n = static_cast<int>(texto.size());

    for (int direita = 0; direita < n; ++direita) {
        const auto c = static_cast<unsigned char>(
            texto[static_cast<std::size_t>(direita)]);
        if (ultima_posicao[c] >= esquerda) {
            esquerda = ultima_posicao[c] + 1;
        }
        ultima_posicao[c] = direita;

        const int comprimento = direita - esquerda + 1;
        if (comprimento > melhor) {
            melhor = comprimento;
        }
    }

    return melhor;
}
