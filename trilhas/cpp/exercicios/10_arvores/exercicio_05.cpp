/*
Exercício 05 — Invert Binary Tree (LeetCode 226)

Enunciado:
Dada a raiz de uma árvore binária, implemente a função inverter_arvore(raiz)
que espelha a árvore in-place trocando os filhos esquerdo e direito de todos os
nós recursivamente, retornando a raiz da árvore invertida.

Exemplos:
    inverter_arvore(nullptr)                 -> nullptr
    inverter_arvore([4, 2, 7, 1, 3, 6, 9])   -> [4, 7, 2, 9, 6, 3, 1]
    inverter_arvore([2, 1, 3])               -> [2, 3, 1]

Restrições:
    0 <= número de nós <= 50_000
    -1_000_000_000 <= val <= 1_000_000_000
    Inverta os próprios ponteiros dos nós existentes sem alocar novos nós.
    Modo fundamentos: sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — troca os ponteiros de cada nó uma única vez.
    Espaço extra: O(h) na pilha de recursão.
*/

#include <utility>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v, TreeNode* esq = nullptr, TreeNode* dir = nullptr)
        : val(v), left(esq), right(dir) {}
};

TreeNode* inverter_arvore(TreeNode* raiz) {
    if (raiz == nullptr) {
        return nullptr;
    }
    std::swap(raiz->left, raiz->right);
    inverter_arvore(raiz->left);
    inverter_arvore(raiz->right);
    return raiz;
}
