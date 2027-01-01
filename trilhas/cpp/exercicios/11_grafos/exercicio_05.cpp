/*
Exercício 05 — Rotting Oranges (LeetCode 994)

Enunciado:
Dada uma grade 2D onde cada célula contém:
- 0: célula vazia;
- 1: laranja fresca;
- 2: laranja podre.
A cada minuto, qualquer laranja fresca adjacente em 4 direções (cima, baixo,
esquerda, direita) a uma laranja podre também apodrece. Implemente a função
minutos_para_apodrecer(grade) que retorna o número mínimo de minutos até não
restar nenhuma laranja fresca, ou -1 se alguma laranja fresca for inalcançável.
Se já não houver laranjas frescas no início, retorne 0. Não modifique a grade
recebida.

Exemplos:
    minutos_para_apodrecer({{2,1,1},{1,1,0},{0,1,1}}) -> 4
    minutos_para_apodrecer({{2,1,1},{0,1,1},{1,0,1}}) -> -1
    minutos_para_apodrecer({{0,2}})                   -> 0

Restrições:
    0 <= linhas, colunas <= 1000
    grade[r][c] pertence a {0, 1, 2}.
    Não modifique a grade de entrada.
    Modo fundamentos: use BFS multi-origem; sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(L * C) — cada célula entra na fila no máximo uma vez.
    Espaço extra: O(L * C) para cópia do estado da grade e fila.
*/

#include <array>
#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

bool pode_contaminar(int r, int c, const std::vector<std::vector<int>>& estado) {
    const int linhas = static_cast<int>(estado.size());
    const int colunas = static_cast<int>(estado[0].size());
    if (r < 0 || r >= linhas || c < 0 || c >= colunas) {
        return false;
    }
    return estado[static_cast<std::size_t>(r)][static_cast<std::size_t>(c)] == 1;
}

int expandir_camada(std::vector<std::vector<int>>& estado,
                    std::queue<std::pair<int, int>>& fila) {
    constexpr std::array<int, 4> dr{-1, 1, 0, 0};
    constexpr std::array<int, 4> dc{0, 0, -1, 1};

    const std::size_t tamanho = fila.size();
    int contaminadas = 0;

    for (std::size_t i = 0; i < tamanho; ++i) {
        const auto [r, c] = fila.front();
        fila.pop();
        for (int d = 0; d < 4; ++d) {
            const int nr = r + dr[static_cast<std::size_t>(d)];
            const int nc = c + dc[static_cast<std::size_t>(d)];
            if (pode_contaminar(nr, nc, estado)) {
                estado[static_cast<std::size_t>(nr)][static_cast<std::size_t>(nc)] = 2;
                fila.emplace(nr, nc);
                ++contaminadas;
            }
        }
    }
    return contaminadas;
}

int minutos_para_apodrecer(const std::vector<std::vector<int>>& grade) {
    if (grade.empty() || grade[0].empty()) {
        return 0;
    }

    std::vector<std::vector<int>> estado = grade;
    std::queue<std::pair<int, int>> fila;
    int frescas = 0;

    for (std::size_t r = 0; r < estado.size(); ++r) {
        for (std::size_t c = 0; c < estado[r].size(); ++c) {
            if (estado[r][c] == 2) {
                fila.emplace(static_cast<int>(r), static_cast<int>(c));
            } else if (estado[r][c] == 1) {
                ++frescas;
            }
        }
    }

    int minutos = 0;
    while (!fila.empty() && frescas > 0) {
        const int novas = expandir_camada(estado, fila);
        frescas -= novas;
        ++minutos;
    }

    return frescas == 0 ? minutos : -1;
}
