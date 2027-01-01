/*
Exercício 05 — Contagem na Caravana Ordenada

Enunciado:
Em uma caravana com pesos ordenados em ordem não decrescente, o mesmo peso pode
aparecer diversas vezes. Implemente buscar_limite_esquerdo(dados, alvo) (menor
índice com dados[i] >= alvo), buscar_limite_direito(dados, alvo) (menor índice
com dados[i] > alvo) e contar_ocorrencias(dados, alvo), que devolve quantas
vezes alvo ocorre no vetor em tempo estritamente O(log n).

Exemplos:
    contar_ocorrencias({}, 3)                      -> 0
    contar_ocorrencias({1, 2, 2, 2, 3, 4}, 2)      -> 3
    contar_ocorrencias({1, 2, 2, 2, 3, 4}, 5)      -> 0
    contar_ocorrencias({7, 7, 7, 7, 7}, 7)         -> 5

Restrições:
    0 <= dados.size() <= 200_000
    -1_000_000_000 <= dados[i], alvo <= 1_000_000_000
    O vetor está em ordem não decrescente.
    Não modifique o vetor recebido.
    Modo fundamentos: implemente os dois limites manualmente. Proibido usar
    std::binary_search, std::lower_bound, std::upper_bound e bibliotecas
    externas.

Complexidade esperada:
    Tempo: O(log n) — duas buscas binárias.
    Espaço extra: O(1).
*/

#include <vector>

int buscar_limite_esquerdo(const std::vector<int>& dados, int alvo) {
    int esq = 0;
    int dir = static_cast<int>(dados.size());

    while (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        if (dados[meio] < alvo) {
            esq = meio + 1;
        } else {
            dir = meio;
        }
    }

    return esq;
}

int buscar_limite_direito(const std::vector<int>& dados, int alvo) {
    int esq = 0;
    int dir = static_cast<int>(dados.size());

    while (esq < dir) {
        int meio = esq + (dir - esq) / 2;
        if (dados[meio] <= alvo) {
            esq = meio + 1;
        } else {
            dir = meio;
        }
    }

    return esq;
}

int contar_ocorrencias(const std::vector<int>& dados, int alvo) {
    return buscar_limite_direito(dados, alvo) - buscar_limite_esquerdo(dados, alvo);
}
