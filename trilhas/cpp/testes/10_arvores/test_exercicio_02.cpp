#include <optional>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/10_arvores/exercicio_02.cpp"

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
    for (int i = 0; i < n; ++i) pool.emplace_back(i + 1);
    for (int i = 0; i < n; ++i) {
        const int esq = 2 * i + 1;
        const int dir = 2 * i + 2;
        if (esq < n) pool[static_cast<std::size_t>(i)].left = &pool[static_cast<std::size_t>(esq)];
        if (dir < n) pool[static_cast<std::size_t>(i)].right = &pool[static_cast<std::size_t>(dir)];
    }
    return n > 0 ? &pool[0] : nullptr;
}

void verificar(const std::string& caso, const std::vector<std::optional<int>>& niveis,
               long long esperado) {
    std::vector<TreeNode> pool;
    const TreeNode* r = montar_arvore(pool, niveis);
    beremiz::resultado(caso, esperado, somar_folhas(r));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/10_arvores/exercicio_02.cpp",
        6,
        {"somar_folhas"},
        "fundamentos"
    );

    verificar("arvore vazia", {}, 0LL);
    verificar("apenas raiz positiva", {7}, 7LL);
    verificar("apenas raiz negativa", {-15}, -15LL);
    verificar("arvore completa", {1, 2, 3, 4, 5}, 12LL);
    verificar("no com apenas um filho nao e folha", {10, 5, std::nullopt, -3}, -3LL);
    verificar("arvore degenerada a direita", {1, std::nullopt, 2, std::nullopt, std::nullopt, std::nullopt, 9}, 9LL);
    verificar("todas as folhas negativas", {100, -4, -6, -10, -20}, -36LL);
    verificar("valores grandes sem overflow", {1, 1'000'000'000, 1'000'000'000, 1'000'000'000},
              2'000'000'000LL);
    verificar("folhas em profundidades diferentes", {5, 3, 8, 1, std::nullopt, std::nullopt, 9}, 10LL);

    std::vector<TreeNode> pool_peq, pool_grd;
    const TreeNode* r_peq = montar_completa(pool_peq, 2000);
    const TreeNode* r_grd = montar_completa(pool_grd, 20000);

    beremiz::escala("n=2000", 2000, [r_peq]() { return somar_folhas(r_peq); });
    beremiz::escala("n=20000", 20000, [r_grd]() { return somar_folhas(r_grd); });

    beremiz::finalizar();
    return 0;
}
