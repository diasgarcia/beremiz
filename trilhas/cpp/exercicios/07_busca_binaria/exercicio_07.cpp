/*
Exercício 07 — O Mapa das Prateleiras

Enunciado:
Um depósito organiza caixas em uma matriz retangular de L linhas por C colunas.
Cada linha está ordenada de forma crescente da esquerda para a direita, e o
primeiro valor de cada linha é estritamente maior que o último valor da linha
anterior. Implemente buscar_em_matriz(matriz, alvo) para retornar true se alvo
existir na matriz e false caso contrário, mapeando um índice linear 1D para
coordenadas 2D em uma única busca binária O(log(L * C)).

Exemplos:
    buscar_em_matriz({{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}}, 3)   -> true
    buscar_em_matriz({{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}}, 13)  -> false
    buscar_em_matriz({}, 1)                                                   -> false
    buscar_em_matriz({{5}}, 5)                                                -> true

Restrições:
    0 <= L, C <= 10_000 (com L * C <= 1_000_000)
    -1_000_000_000 <= matriz[i][j], alvo <= 1_000_000_000
    Todas as linhas possuem a mesma quantidade de colunas.
    Não modifique a matriz recebida.
    Modo fundamentos: implemente a busca binária manualmente. Proibido usar
    std::binary_search, std::lower_bound, std::upper_bound e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(log(L * C)).
    Espaço extra: O(1).
*/

#include <vector>

bool buscar_em_matriz(const std::vector<std::vector<int>>& matriz, int alvo) {
    if (matriz.empty() || matriz[0].empty()) {
        return false;
    }

    const long long linhas = static_cast<long long>(matriz.size());
    const long long colunas = static_cast<long long>(matriz[0].size());
    long long esq = 0;
    long long dir = linhas * colunas - 1;

    while (esq <= dir) {
        const long long meio = esq + (dir - esq) / 2;
        const int valor = matriz[static_cast<std::size_t>(meio / colunas)]
                                [static_cast<std::size_t>(meio % colunas)];
        if (valor == alvo) {
            return true;
        }
        if (valor < alvo) {
            esq = meio + 1;
        } else {
            dir = meio - 1;
        }
    }

    return false;
}
