/*
Exercício 03 — Number of Islands (LeetCode 200)

Enunciado:
Dada uma matriz 2D binária grade formada por caracteres '1' (terra) e '0'
(água), implemente a função contar_ilhas(grade) que retorna a quantidade de
ilhas. Uma ilha é cercada por água e formada pela conexão de terras adjacentes
horizontal ou verticalmente (4 direções). Trate a matriz recebida como somente
leitura (não a modifique).

Exemplos:
    grade = {
        {'1','1','0','0','0'},
        {'1','1','0','0','0'},
        {'0','0','1','0','0'},
        {'0','0','0','1','1'}
    }
    contar_ilhas(grade) -> 3

Restrições:
    0 <= linhas, colunas <= 1000
    grade[r][c] é '0' ou '1'.
    Não modifique a grade de entrada.
    Modo fundamentos: modele a grade como grafo implícito com deslocamentos
    dr/dc e BFS/DFS com controle de visitados; sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(L * C) — cada célula é visitada um número constante de vezes.
    Espaço extra: O(L * C) para matriz de visitados e fila da BFS.
*/

#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

bool terra_nao_visitada(int r,
                        int c,
                        const std::vector<std::vector<char>>& grade,
                        const std::vector<std::vector<bool>>& visitado) {
    const int linhas = static_cast<int>(grade.size());
    const int colunas = static_cast<int>(grade[0].size());
    if (r < 0 || r >= linhas || c < 0 || c >= colunas) {
        return false;
    }
    const auto ru = static_cast<std::size_t>(r);
    const auto cu = static_cast<std::size_t>(c);
    return grade[ru][cu] == '1' && !visitado[ru][cu];
}

void marcar_ilha(int r0,
                 int c0,
                 const std::vector<std::vector<char>>& grade,
                 std::vector<std::vector<bool>>& visitado) {
    constexpr std::array<int, 4> dr{-1, 1, 0, 0};
    constexpr std::array<int, 4> dc{0, 0, -1, 1};

    std::queue<std::pair<int, int>> fila;
    visitado[static_cast<std::size_t>(r0)][static_cast<std::size_t>(c0)] = true;
    fila.emplace(r0, c0);

    while (!fila.empty()) {
        const auto [r, c] = fila.front();
        fila.pop();
        for (int d = 0; d < 4; ++d) {
            const int nr = r + dr[static_cast<std::size_t>(d)];
            const int nc = c + dc[static_cast<std::size_t>(d)];
            if (terra_nao_visitada(nr, nc, grade, visitado)) {
                visitado[static_cast<std::size_t>(nr)][static_cast<std::size_t>(nc)] = true;
                fila.emplace(nr, nc);
            }
        }
    }
}

int contar_ilhas(const std::vector<std::vector<char>>& grade) {
    if (grade.empty() || grade[0].empty()) {
        return 0;
    }
    const int linhas = static_cast<int>(grade.size());
    const int colunas = static_cast<int>(grade[0].size());
    std::vector<std::vector<bool>> visitado(
        static_cast<std::size_t>(linhas),
        std::vector<bool>(static_cast<std::size_t>(colunas), false));

    int ilhas = 0;
    for (int r = 0; r < linhas; ++r) {
        for (int c = 0; c < colunas; ++c) {
            if (terra_nao_visitada(r, c, grade, visitado)) {
                marcar_ilha(r, c, grade, visitado);
                ++ilhas;
            }
        }
    }
    return ilhas;
}
