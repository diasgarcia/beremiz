#include <optional>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/10_arvores/exercicio_09.cpp"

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

const TreeNode* localizar(const TreeNode* raiz, int alvo) {
    if (raiz == nullptr) return nullptr;
    if (raiz->val == alvo) return raiz;
    const TreeNode* esq = localizar(raiz->left, alvo);
    return esq != nullptr ? esq : localizar(raiz->right, alvo);
}

TreeNode* montar_completa(std::vector<TreeNode>& pool, int n) {
    pool.clear();
    pool.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) pool.emplace_back(i);
    for (int i = 0; i < n; ++i) {
        const int esq = 2 * i + 1;
        const int dir = 2 * i + 2;
        if (esq < n) pool[static_cast<std::size_t>(i)].left = &pool[static_cast<std::size_t>(esq)];
        if (dir < n) pool[static_cast<std::size_t>(i)].right = &pool[static_cast<std::size_t>(dir)];
    }
    return n > 0 ? &pool[0] : nullptr;
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/10_arvores/exercicio_09.cpp",
        9,
        {"diametro_arvore", "menor_ancestral_comum"},
        "fundamentos"
    );

    beremiz::resultado("diametro arvore vazia", 0, diametro_arvore(nullptr));
    {
        std::vector<TreeNode> pool;
        beremiz::resultado("diametro apenas raiz", 0,
                           diametro_arvore(montar_arvore(pool, {1})));
    }
    {
        std::vector<TreeNode> pool;
        beremiz::resultado("diametro passa pela raiz", 3,
                           diametro_arvore(montar_arvore(pool, {1, 2, 3, 4, 5})));
    }
    {
        std::vector<TreeNode> pool;
        // Caminho mais longo fica todo na subarvore esquerda (comprimento 4)
        TreeNode* r = montar_arvore(pool, {
            1, 2, 3, 4, 5, std::nullopt, std::nullopt,
            6, std::nullopt, std::nullopt, 7
        });
        beremiz::resultado("diametro nao passa pela raiz", 4, diametro_arvore(r));
    }

    {
        std::vector<TreeNode> pool;
        const TreeNode* r = montar_arvore(pool, {
            3, 5, 1, 6, 2, 0, 8, std::nullopt, std::nullopt, 7, 4
        });
        const TreeNode* n5 = localizar(r, 5);
        const TreeNode* n1 = localizar(r, 1);
        const TreeNode* n4 = localizar(r, 4);
        const TreeNode* n6 = localizar(r, 6);
        const TreeNode* n7 = localizar(r, 7);

        beremiz::resultado("lca lados opostos da raiz", 3,
                           menor_ancestral_comum(r, n5, n1)->val);
        beremiz::resultado("lca um no e ancestral do outro", 5,
                           menor_ancestral_comum(r, n5, n4)->val);
        beremiz::resultado("lca na mesma subarvore", 5,
                           menor_ancestral_comum(r, n6, n7)->val);
        beremiz::resultado("lca mesmo no p == q", 4,
                           menor_ancestral_comum(r, n4, n4)->val);
        beremiz::resultado("lca arvore vazia", true,
                           menor_ancestral_comum(nullptr, n5, n1) == nullptr);
    }

    std::vector<TreeNode> pool_peq, pool_grd;
    const TreeNode* r_peq = montar_completa(pool_peq, 2000);
    const TreeNode* r_grd = montar_completa(pool_grd, 20000);

    beremiz::escala("n=2000", 2000, [r_peq]() { return diametro_arvore(r_peq); });
    beremiz::escala("n=20000", 20000, [r_grd]() { return diametro_arvore(r_grd); });

    beremiz::finalizar();
    return 0;
}
