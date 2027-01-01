/*
Exercício 02 — Soma das Folhas da Floresta

Enunciado:
Dada a raiz de uma árvore binária de inteiros, implemente a função
somar_folhas(raiz) que calcula e retorna a soma dos valores de todos os nós
folha da árvore. Um nó é folha se, e somente se, não possui filho à esquerda
nem filho à direita. Para árvore vazia, retorne 0.

Exemplos:
    somar_folhas(nullptr)                 -> 0
    somar_folhas([7])                     -> 7
    somar_folhas([1, 2, 3, 4, 5])         -> 12  (folhas: 4, 5, 3)
    somar_folhas([10, 5, null, -3])       -> -3  (apenas -3 é folha)

Restrições:
    0 <= número de nós <= 50_000
    -1_000_000_000 <= val <= 1_000_000_000
    Use long long para evitar overflow na soma.
    Não confunda nó com apenas um filho com folha.
    Modo fundamentos: sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — visita cada nó exatamente uma vez.
    Espaço extra: O(h) na pilha de recursão.
*/

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v, TreeNode* esq = nullptr, TreeNode* dir = nullptr)
        : val(v), left(esq), right(dir) {}
};

long long somar_folhas(const TreeNode* raiz) {
    if (raiz == nullptr) {
        return 0;
    }
    if (raiz->left == nullptr && raiz->right == nullptr) {
        return raiz->val;
    }
    return somar_folhas(raiz->left) + somar_folhas(raiz->right);
}
