/*
Exercício 04 — Árvores Iguais e Espelho Simétrico

Enunciado:
Implemente duas funções de comparação estrutural sobre árvores binárias:
- arvores_iguais(a, b): retorna true se as duas árvores possuem exatamente a
  mesma estrutura e os mesmos valores em todos os nós correspondentes.
- arvore_simetrica(raiz): retorna true se a árvore é um espelho de si mesma em
  torno da raiz (uma árvore vazia ou com apenas a raiz é simétrica).

Exemplos:
    arvores_iguais([1, 2, 3], [1, 2, 3])     -> true
    arvores_iguais([1, 2], [1, null, 2])     -> false
    arvore_simetrica([1, 2, 2, 3, 4, 4, 3])  -> true
    arvore_simetrica([1, 2, 2, null, 3, null, 3]) -> false

Restrições:
    0 <= número de nós <= 50_000
    -1_000_000_000 <= val <= 1_000_000_000
    Não modifique as árvores recebidas.
    Modo fundamentos: sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — compara cada par de nós no máximo uma vez.
    Espaço extra: O(h) na pilha de recursão.
*/

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v, TreeNode* esq = nullptr, TreeNode* dir = nullptr)
        : val(v), left(esq), right(dir) {}
};

bool arvores_iguais(const TreeNode* a, const TreeNode* b) {
    if (a == nullptr || b == nullptr) {
        return a == b;
    }
    return a->val == b->val &&
           arvores_iguais(a->left, b->left) &&
           arvores_iguais(a->right, b->right);
}

bool sao_espelho(const TreeNode* a, const TreeNode* b) {
    if (a == nullptr || b == nullptr) {
        return a == b;
    }
    return a->val == b->val &&
           sao_espelho(a->left, b->right) &&
           sao_espelho(a->right, b->left);
}

bool arvore_simetrica(const TreeNode* raiz) {
    if (raiz == nullptr) {
        return true;
    }
    return sao_espelho(raiz->left, raiz->right);
}
