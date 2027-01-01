#include <optional>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/10_arvores/exercicio_06.cpp"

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

void verificar(const std::string& caso, const std::vector<std::optional<int>>& entrada,
               const std::vector<std::vector<int>>& esperado) {
    std::vector<TreeNode> pool;
    const TreeNode* r = montar_arvore(pool, entrada);
    beremiz::resultado(caso, esperado, percorrer_por_niveis(r));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/10_arvores/exercicio_06.cpp",
        8,
        {"percorrer_por_niveis"},
        "fundamentos"
    );

    verificar("arvore vazia", {}, {});
    verificar("apenas raiz", {1}, {{1}});
    verificar("exemplo leetcode 102",
              {3, 9, 20, std::nullopt, std::nullopt, 15, 7},
              {{3}, {9, 20}, {15, 7}});
    verificar("arvore completa tres niveis",
              {1, 2, 3, 4, 5, 6, 7},
              {{1}, {2, 3}, {4, 5, 6, 7}});
    verificar("desbalanceada a esquerda",
              {10, 20, std::nullopt, 30},
              {{10}, {20}, {30}});
    verificar("desbalanceada a direita",
              {10, std::nullopt, 20, std::nullopt, std::nullopt, std::nullopt, 30},
              {{10}, {20}, {30}});
    verificar("valores negativos e duplicados",
              {0, -1, -1, -2, std::nullopt, std::nullopt, -2},
              {{0}, {-1, -1}, {-2, -2}});
    verificar("no com apenas um filho em cada nivel",
              {1, 2, std::nullopt, std::nullopt, 3},
              {{1}, {2}, {3}});

    std::vector<TreeNode> pool_peq, pool_grd;
    const TreeNode* r_peq = montar_completa(pool_peq, 2000);
    const TreeNode* r_grd = montar_completa(pool_grd, 20000);

    beremiz::escala("n=2000", 2000, [r_peq]() { return percorrer_por_niveis(r_peq).size(); });
    beremiz::escala("n=20000", 20000, [r_grd]() { return percorrer_por_niveis(r_grd).size(); });

    beremiz::finalizar();
    return 0;
}
