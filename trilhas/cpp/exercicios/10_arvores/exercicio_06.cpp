/*
Exercício 06 — Binary Tree Level Order Traversal (LeetCode 102)

Enunciado:
Dada a raiz de uma árvore binária, implemente a função
percorrer_por_niveis(raiz) que retorna os valores dos nós agrupados nível por
nível (da esquerda para a direita, começando pela raiz) como um
std::vector<std::vector<int>>. Para árvore vazia, retorne um vetor vazio.

Exemplos:
    percorrer_por_niveis(nullptr)                       -> []
    percorrer_por_niveis([1])                           -> [[1]]
    percorrer_por_niveis([3, 9, 20, null, null, 15, 7]) -> [[3], [9, 20], [15, 7]]

Restrições:
    0 <= número de nós <= 50_000
    -1_000_000_000 <= val <= 1_000_000_000
    Não modifique a árvore recebida.
    Modo fundamentos: use BFS com std::queue controlando o tamanho exato de
    cada nível; sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — cada nó entra e sai da fila exatamente uma vez.
    Espaço extra: O(w) na fila (largura máxima da árvore, até O(n)), além da
    saída O(n).
*/

#include <cstddef>
#include <queue>
#include <utility>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v, TreeNode* esq = nullptr, TreeNode* dir = nullptr)
        : val(v), left(esq), right(dir) {}
};

std::vector<std::vector<int>> percorrer_por_niveis(const TreeNode* raiz) {
    std::vector<std::vector<int>> niveis;
    if (raiz == nullptr) {
        return niveis;
    }

    std::queue<const TreeNode*> fila;
    fila.push(raiz);

    while (!fila.empty()) {
        const std::size_t tamanho = fila.size();
        std::vector<int> nivel;
        nivel.reserve(tamanho);

        for (std::size_t i = 0; i < tamanho; ++i) {
            const TreeNode* atual = fila.front();
            fila.pop();
            nivel.push_back(atual->val);
            if (atual->left != nullptr) {
                fila.push(atual->left);
            }
            if (atual->right != nullptr) {
                fila.push(atual->right);
            }
        }
        niveis.push_back(std::move(nivel));
    }

    return niveis;
}
