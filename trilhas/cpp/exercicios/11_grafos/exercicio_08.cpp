/*
Exercício 08 — Course Schedule (LeetCode 207)

Enunciado:
Há um total de num_cursos disciplinas numeradas de 0 a num_cursos - 1. Você
recebe uma lista de pre_requisitos onde cada par {curso, pre} significa que
para cursar curso você precisa concluir pre primeiro (aresta pre -> curso).
Implemente a função pode_concluir_cursos(num_cursos, pre_requisitos) que
retorna true se for possível concluir todas as disciplinas e false se houver
dependência circular.

Exemplos:
    pode_concluir_cursos(2, {{1, 0}})          -> true
    pode_concluir_cursos(2, {{1, 0}, {0, 1}})  -> false
    pode_concluir_cursos(4, {{1, 0}, {2, 1}, {3, 2}}) -> true

Restrições:
    0 <= num_cursos <= 100_000
    0 <= curso, pre < num_cursos
    Auto-dependência {a, a} torna impossível concluir os cursos.
    Modo fundamentos: use algoritmo de Kahn ou DFS 3 estados; sem bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(V + E) — visita cada curso e cada pré-requisito uma vez.
    Espaço extra: O(V + E) para lista de adjacência, graus de entrada e fila.
*/

#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

bool pode_concluir_cursos(int num_cursos,
                          const std::vector<std::pair<int, int>>& pre_requisitos) {
    if (num_cursos <= 0) {
        return true;
    }

    const auto total = static_cast<std::size_t>(num_cursos);
    std::vector<std::vector<int>> adj(total);
    std::vector<int> grau_entrada(total, 0);

    for (const auto& [curso, pre] : pre_requisitos) {
        adj[static_cast<std::size_t>(pre)].push_back(curso);
        ++grau_entrada[static_cast<std::size_t>(curso)];
    }

    std::queue<int> fila;
    for (int i = 0; i < num_cursos; ++i) {
        if (grau_entrada[static_cast<std::size_t>(i)] == 0) {
            fila.push(i);
        }
    }

    int concluidos = 0;
    while (!fila.empty()) {
        const int u = fila.front();
        fila.pop();
        ++concluidos;
        for (int v : adj[static_cast<std::size_t>(u)]) {
            if (--grau_entrada[static_cast<std::size_t>(v)] == 0) {
                fila.push(v);
            }
        }
    }

    return concluidos == num_cursos;
}
