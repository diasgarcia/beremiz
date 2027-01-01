/*
Exercício 03 — Maximum Depth of Binary Tree (LeetCode 104)

Enunciado:
Dada a raiz de uma árvore binária, implemente a função
profundidade_maxima(raiz) que retorna a profundidade máxima da árvore, isto é,
o número de nós ao longo do caminho mais longo desde a raiz até o nó folha mais
distante. Para árvore vazia, retorne 0.

Exemplos:
    profundidade_maxima(nullptr)                          -> 0
    profundidade_maxima([1])                              -> 1
    profundidade_maxima([3, 9, 20, null, null, 15, 7])    -> 3
    profundidade_maxima([1, null, 2])                     -> 2

Restrições:
    0 <= número de nós <= 50_000
    -1_000_000_000 <= val <= 1_000_000_000
    Não modifique a árvore recebida.
    Modo fundamentos: sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — visita cada nó exatamente uma vez.
    Espaço extra: O(h) na pilha de recursão (O(log n) balanceada, O(n)
    degenerada).
*/

#include <algorithm>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v, TreeNode* esq = nullptr, TreeNode* dir = nullptr)
        : val(v), left(esq), right(dir) {}
};

int profundidade_maxima(const TreeNode* raiz) {
    if (raiz == nullptr) {
        return 0;
    }
    return 1 + std::max(profundidade_maxima(raiz->left),
                        profundidade_maxima(raiz->right));
}
