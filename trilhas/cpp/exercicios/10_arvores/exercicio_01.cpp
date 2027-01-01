/*
Exercício 01 — Percursos DFS (Pré-ordem, Em-ordem e Pós-ordem)

Enunciado:
Dada a raiz de uma árvore binária, implemente as três travessias clássicas em
profundidade retornando os valores visitados em um std::vector<int>:
- percurso_pre_ordem(raiz): nó -> esquerda -> direita
- percurso_em_ordem(raiz):  esquerda -> nó -> direita
- percurso_pos_ordem(raiz): esquerda -> direita -> nó
Para árvore vazia (nullptr), todas devem retornar um vetor vazio.

Exemplos:
    Árvore:      1
                / \
               2   3
              / \
             4   5
    percurso_pre_ordem(raiz) -> [1, 2, 4, 5, 3]
    percurso_em_ordem(raiz)  -> [4, 2, 5, 1, 3]
    percurso_pos_ordem(raiz) -> [4, 5, 2, 3, 1]

Restrições:
    0 <= número de nós <= 50_000
    -1_000_000_000 <= val <= 1_000_000_000
    Não modifique a árvore recebida.
    Modo fundamentos: sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) para cada percurso — visita cada nó exatamente uma vez.
    Espaço extra: O(h) na pilha de recursão, além do vetor de saída O(n).
*/

#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v, TreeNode* esq = nullptr, TreeNode* dir = nullptr)
        : val(v), left(esq), right(dir) {}
};

void visitar_pre(const TreeNode* no, std::vector<int>& saida) {
    if (no == nullptr) {
        return;
    }
    saida.push_back(no->val);
    visitar_pre(no->left, saida);
    visitar_pre(no->right, saida);
}

void visitar_em(const TreeNode* no, std::vector<int>& saida) {
    if (no == nullptr) {
        return;
    }
    visitar_em(no->left, saida);
    saida.push_back(no->val);
    visitar_em(no->right, saida);
}

void visitar_pos(const TreeNode* no, std::vector<int>& saida) {
    if (no == nullptr) {
        return;
    }
    visitar_pos(no->left, saida);
    visitar_pos(no->right, saida);
    saida.push_back(no->val);
}

std::vector<int> percurso_pre_ordem(const TreeNode* raiz) {
    std::vector<int> saida;
    visitar_pre(raiz, saida);
    return saida;
}

std::vector<int> percurso_em_ordem(const TreeNode* raiz) {
    std::vector<int> saida;
    visitar_em(raiz, saida);
    return saida;
}

std::vector<int> percurso_pos_ordem(const TreeNode* raiz) {
    std::vector<int> saida;
    visitar_pos(raiz, saida);
    return saida;
}
