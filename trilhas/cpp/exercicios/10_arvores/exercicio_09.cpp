/*
Exercício 09 — Diâmetro da Árvore e Menor Ancestral Comum (LCA)

Enunciado:
Implemente duas funções bottom-up sobre árvores binárias:
- diametro_arvore(raiz): retorna o comprimento (em número de arestas) do maior
  caminho entre dois nós quaisquer da árvore (o caminho pode ou não passar pela
  raiz). Para árvore vazia ou com apenas a raiz, o diâmetro é 0.
- menor_ancestral_comum(raiz, p, q): dados os ponteiros para dois nós p e q
  presentes na árvore, retorna o nó mais profundo que tem tanto p quanto q como
  descendentes (um nó pode ser descendente de si mesmo). Se raiz == nullptr,
  retorne nullptr.

Exemplos:
    diametro_arvore([1, 2, 3, 4, 5])  -> 3  (caminho 4 -> 2 -> 1 -> 3)
    diametro_arvore([1])              -> 0
    menor_ancestral_comum([3, 5, 1, 6, 2], nó 5, nó 1) -> nó 3
    menor_ancestral_comum([3, 5, 1, 6, 2], nó 5, nó 2) -> nó 5

Restrições:
    0 <= número de nós <= 50_000
    Não modifique a árvore recebida.
    Modo fundamentos: resolva cada função em uma única travessia O(n), sem
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) para diametro_arvore e O(n) para menor_ancestral_comum.
    Espaço extra: O(h) na pilha de recursão.
*/

#include <algorithm>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v, TreeNode* esq = nullptr, TreeNode* dir = nullptr)
        : val(v), left(esq), right(dir) {}
};

int altura_atualizando_diametro(const TreeNode* no, int& melhor) {
    if (no == nullptr) {
        return 0;
    }
    const int esq = altura_atualizando_diametro(no->left, melhor);
    const int dir = altura_atualizando_diametro(no->right, melhor);
    melhor = std::max(melhor, esq + dir);
    return 1 + std::max(esq, dir);
}

int diametro_arvore(const TreeNode* raiz) {
    int melhor = 0;
    altura_atualizando_diametro(raiz, melhor);
    return melhor;
}

const TreeNode* menor_ancestral_comum(const TreeNode* raiz,
                                      const TreeNode* p,
                                      const TreeNode* q) {
    if (raiz == nullptr || raiz == p || raiz == q) {
        return raiz;
    }
    const TreeNode* esq = menor_ancestral_comum(raiz->left, p, q);
    const TreeNode* dir = menor_ancestral_comum(raiz->right, p, q);
    if (esq != nullptr && dir != nullptr) {
        return raiz;
    }
    return (esq != nullptr) ? esq : dir;
}
