/*
Exercício 07 — Busca em Árvore Binária de Busca (BST)

Enunciado:
Dada a raiz de uma Árvore Binária de Busca (BST) válida e um inteiro alvo,
implemente a função buscar_em_bst(raiz, alvo) que retorna o ponteiro para o nó
cujo valor é igual a alvo, ou nullptr caso o valor não exista na árvore.
Aproveite a propriedade de ordenação da BST para descartar metade da busca a
cada passo em espaço O(1).

Exemplos:
    buscar_em_bst(nullptr, 5)                -> nullptr
    buscar_em_bst([4, 2, 7, 1, 3], 2)        -> nó 2
    buscar_em_bst([4, 2, 7, 1, 3], 5)        -> nullptr

Restrições:
    0 <= número de nós <= 50_000
    -1_000_000_000 <= val, alvo <= 1_000_000_000
    Não modifique a árvore recebida.
    Modo fundamentos: sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(h), onde h é a altura da árvore (O(log n) balanceada, O(n)
    degenerada).
    Espaço extra: O(1) — busca iterativa com ponteiro cursor.
*/

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v, TreeNode* esq = nullptr, TreeNode* dir = nullptr)
        : val(v), left(esq), right(dir) {}
};

const TreeNode* buscar_em_bst(const TreeNode* raiz, int alvo) {
    const TreeNode* atual = raiz;
    while (atual != nullptr) {
        if (atual->val == alvo) {
            return atual;
        }
        atual = (alvo < atual->val) ? atual->left : atual->right;
    }
    return nullptr;
}
