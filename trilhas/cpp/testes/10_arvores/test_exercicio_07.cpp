#include <optional>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/10_arvores/exercicio_07.cpp"

namespace {

TreeNode* montar_arvore(std::vector<TreeNode>& pool,
                        const std::vector<std::optional<int>>& niveis) {
    pool.clear();
    if (niveis.empty() || !niveis[0].has_value()) {
        return nullptr;
    }
    pool.reserve(niveis.size());
    std::vector<TreeNode*> mapa(niveis.size(), nullptr);
    for (std::size_t i = 0; i < niveis.size(); ++i) {
        if (niveis[i].has_value()) {
            pool.emplace_back(*niveis[i]);
            mapa[i] = &pool.back();
        }
    }
    for (std::size_t i = 0; i < niveis.size(); ++i) {
        if (mapa[i] == nullptr) continue;
        const std::size_t esq = 2 * i + 1;
        const std::size_t dir = 2 * i + 2;
        if (esq < niveis.size()) mapa[i]->left = mapa[esq];
        if (dir < niveis.size()) mapa[i]->right = mapa[dir];
    }
    return mapa[0];
}

TreeNode* montar_bst_balanceada(std::vector<TreeNode>& pool, int l, int r) {
    if (l > r) return nullptr;
    const int meio = l + (r - l) / 2;
    pool.emplace_back(meio);
    TreeNode* no = &pool.back();
    no->left = montar_bst_balanceada(pool, l, meio - 1);
    no->right = montar_bst_balanceada(pool, meio + 1, r);
    return no;
}

void verificar(const std::string& caso, const std::vector<std::optional<int>>& niveis,
               int alvo, bool espera_encontrar) {
    std::vector<TreeNode> pool;
    const TreeNode* r = montar_arvore(pool, niveis);
    const TreeNode* obtido = buscar_em_bst(r, alvo);
    if (!espera_encontrar) {
        beremiz::resultado(caso, true, obtido == nullptr);
        return;
    }
    beremiz::resultado(caso, alvo, obtido != nullptr ? obtido->val : -999999);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/10_arvores/exercicio_07.cpp",
        6,
        {"buscar_em_bst"},
        "fundamentos"
    );

    verificar("arvore vazia", {}, 5, false);
    verificar("apenas raiz encontrada", {10}, 10, true);
    verificar("apenas raiz ausente", {10}, 7, false);
    verificar("alvo na raiz", {4, 2, 7, 1, 3}, 4, true);
    verificar("alvo na folha mais a esquerda", {4, 2, 7, 1, 3}, 1, true);
    verificar("alvo na subarvore direita", {4, 2, 7, 1, 3, 6, 9}, 9, true);
    verificar("alvo ausente entre valores existentes", {4, 2, 7, 1, 3}, 5, false);
    verificar("valores negativos", {0, -10, 10, -20, -5, 5, 20}, -5, true);
    verificar("menor que o minimo da arvore", {0, -10, 10, -20, -5}, -100, false);

    std::vector<TreeNode> pool_peq, pool_grd;
    pool_peq.reserve(2000);
    pool_grd.reserve(20000);
    const TreeNode* r_peq = montar_bst_balanceada(pool_peq, 1, 2000);
    const TreeNode* r_grd = montar_bst_balanceada(pool_grd, 1, 20000);

    beremiz::escala("n=2000", 2000, [r_peq]() {
        int soma = 0;
        for (int q = 1; q <= 200; ++q) {
            const TreeNode* n = buscar_em_bst(r_peq, q * 10);
            if (n != nullptr) soma += n->val;
        }
        return soma;
    });
    beremiz::escala("n=20000", 20000, [r_grd]() {
        int soma = 0;
        for (int q = 1; q <= 200; ++q) {
            const TreeNode* n = buscar_em_bst(r_grd, q * 100);
            if (n != nullptr) soma += n->val;
        }
        return soma;
    });

    beremiz::finalizar();
    return 0;
}
