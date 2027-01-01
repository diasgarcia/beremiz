#include <optional>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/10_arvores/exercicio_03.cpp"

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

TreeNode* montar_cadeia(std::vector<TreeNode>& pool, int n) {
    pool.clear();
    pool.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) pool.emplace_back(i);
    for (int i = 0; i + 1 < n; ++i) {
        pool[static_cast<std::size_t>(i)].left = &pool[static_cast<std::size_t>(i + 1)];
    }
    return n > 0 ? &pool[0] : nullptr;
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

void verificar(const std::string& caso, const std::vector<std::optional<int>>& niveis,
               int esperado) {
    std::vector<TreeNode> pool;
    const TreeNode* r = montar_arvore(pool, niveis);
    beremiz::resultado(caso, esperado, profundidade_maxima(r));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/10_arvores/exercicio_03.cpp",
        4,
        {"profundidade_maxima"},
        "fundamentos"
    );

    verificar("arvore vazia", {}, 0);
    verificar("apenas raiz", {1}, 1);
    verificar("exemplo leetcode 104", {3, 9, 20, std::nullopt, std::nullopt, 15, 7}, 3);
    verificar("apenas filho direito", {1, std::nullopt, 2}, 2);
    verificar("apenas filho esquerdo", {1, 2}, 2);
    verificar("arvore perfeita altura 3", {1, 2, 3, 4, 5, 6, 7}, 3);
    verificar("subarvore esquerda bem mais profunda",
              {1, 2, 3, 4, std::nullopt, std::nullopt, std::nullopt, 8}, 4);
    verificar("valores negativos", {-1, -2, -3, -4}, 3);

    {
        std::vector<TreeNode> pool;
        const TreeNode* r = montar_cadeia(pool, 100);
        beremiz::resultado("arvore degenerada em lista n=100", 100, profundidade_maxima(r));
    }

    std::vector<TreeNode> pool_peq, pool_grd;
    const TreeNode* r_peq = montar_completa(pool_peq, 2000);
    const TreeNode* r_grd = montar_completa(pool_grd, 20000);

    beremiz::escala("n=2000", 2000, [r_peq]() { return profundidade_maxima(r_peq); });
    beremiz::escala("n=20000", 20000, [r_grd]() { return profundidade_maxima(r_grd); });

    beremiz::finalizar();
    return 0;
}
