/*
Exercício 08 — Validate Binary Search Tree (LeetCode 98)

Enunciado:
Dada a raiz de uma árvore binária, implemente a função validar_bst(raiz) que
retorna true se a árvore for uma Árvore Binária de Busca (BST) válida e false
caso contrário. Em uma BST válida:
- Todos os nós da subárvore esquerda possuem valor estritamente menor que o nó.
- Todos os nós da subárvore direita possuem valor estritamente maior que o nó.
- Ambas as subárvores também são BSTs válidas.
Propague limites (minimo, maximo) usando long long para suportar INT_MIN e
INT_MAX sem overflow.

Exemplos:
    validar_bst(nullptr)                         -> true
    validar_bst([2, 1, 3])                       -> true
    validar_bst([5, 1, 4, null, null, 3, 6])     -> false
    validar_bst([10, 5, 15, null, null, 6, 20])  -> false (neto 6 < 10)

Restrições:
    0 <= número de nós <= 50_000
    INT_MIN <= val <= INT_MAX
    Valores duplicados tornam a BST inválida.
    Não modifique a árvore recebida.
    Modo fundamentos: sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — visita cada nó no máximo uma vez.
    Espaço extra: O(h) na pilha de recursão.
*/

#include <limits>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v, TreeNode* esq = nullptr, TreeNode* dir = nullptr)
        : val(v), left(esq), right(dir) {}
};

bool validar_intervalo(const TreeNode* no, long long minimo, long long maximo) {
    if (no == nullptr) {
        return true;
    }
    if (no->val <= minimo || no->val >= maximo) {
        return false;
    }
    return validar_intervalo(no->left, minimo, no->val) &&
           validar_intervalo(no->right, no->val, maximo);
}

bool validar_bst(const TreeNode* raiz) {
    return validar_intervalo(raiz,
                             std::numeric_limits<long long>::lowest(),
                             std::numeric_limits<long long>::max());
}
