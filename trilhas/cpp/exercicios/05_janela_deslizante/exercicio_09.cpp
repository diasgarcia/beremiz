/*
Exercício 09 — Índices de Todos os Anagramas em uma String

Enunciado:
Dadas duas strings texto e padrao compostas apenas por letras minúsculas de
a até z, implemente a função encontrar_anagramas(texto, padrao), que devolve
um vetor com todos os índices iniciais (base 0, em ordem crescente) das
substrings de texto que são anagramas de padrao. Se texto ou padrao estiverem
vazias, ou se padrao for maior que texto, devolva um vetor vazio.

Exemplos:
    encontrar_anagramas("cbaebabacd", "abc") -> {0, 6}
    encontrar_anagramas("abab", "ab")        -> {0, 1, 2}
    encontrar_anagramas("aaaa", "aa")        -> {0, 1, 2}
    encontrar_anagramas("abcdef", "xyz")     -> {}
    encontrar_anagramas("ab", "abc")         -> {}
    encontrar_anagramas("", "a")             -> {}

Restrições:
    0 <= texto.size(), padrao.size() <= 100_000
    texto e padrao contêm apenas letras minúsculas ('a'..'z').
    Não modifique as strings recebidas.
    Modo fundamentos: mantenha a contagem de caracteres exigidos vs atendidos
    em O(1) por passo usando janela deslizante, sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n + m), onde n = texto.size() e m = padrao.size().
    Espaço extra: O(1) além do vetor de resposta.
*/

#include <array>
#include <cstddef>
#include <string>
#include <vector>

std::vector<int> encontrar_anagramas(const std::string& texto,
                                     const std::string& padrao) {
    std::vector<int> indices;
    const int n = static_cast<int>(texto.size());
    const int m = static_cast<int>(padrao.size());
    if (m == 0 || m > n) {
        return indices;
    }

    std::array<int, 26> saldo{};
    for (char c : padrao) {
        ++saldo[static_cast<std::size_t>(c - 'a')];
    }

    int faltam = m;
    for (int direita = 0; direita < n; ++direita) {
        const auto idx_dir = static_cast<std::size_t>(
            texto[static_cast<std::size_t>(direita)] - 'a');
        if (saldo[idx_dir] > 0) {
            --faltam;
        }
        --saldo[idx_dir];

        if (direita >= m) {
            const auto idx_esq = static_cast<std::size_t>(
                texto[static_cast<std::size_t>(direita - m)] - 'a');
            ++saldo[idx_esq];
            if (saldo[idx_esq] > 0) {
                ++faltam;
            }
        }

        if (faltam == 0) {
            indices.push_back(direita - m + 1);
        }
    }

    return indices;
}
