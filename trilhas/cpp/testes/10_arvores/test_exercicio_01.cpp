#include <optional>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/10_arvores/exercicio_01.cpp"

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

TreeNode* montar_arvore_completa(std::vector<TreeNode>& pool, int n) {
    pool.clear();
    pool.reserve(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) {
        pool.emplace_back(i + 1);
    }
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
        "exercicios/10_arvores/exercicio_01.cpp",
        4,
        {"percurso_pre_ordem", "percurso_em_ordem", "percurso_pos_ordem"},
        "fundamentos"
    );

    {
        beremiz::resultado("vazia pre-ordem", std::vector<int>{}, percurso_pre_ordem(nullptr));
        beremiz::resultado("vazia em-ordem", std::vector<int>{}, percurso_em_ordem(nullptr));
        beremiz::resultado("vazia pos-ordem", std::vector<int>{}, percurso_pos_ordem(nullptr));
    }

    {
        std::vector<TreeNode> pool;
        const TreeNode* r = montar_arvore(pool, {42});
        beremiz::resultado("apenas raiz pre", std::vector<int>{42}, percurso_pre_ordem(r));
        beremiz::resultado("apenas raiz em", std::vector<int>{42}, percurso_em_ordem(r));
        beremiz::resultado("apenas raiz pos", std::vector<int>{42}, percurso_pos_ordem(r));
    }

    {
        std::vector<TreeNode> pool;
        const TreeNode* r = montar_arvore(pool, {1, 2, 3, 4, 5});
        beremiz::resultado("arvore classica pre", std::vector<int>{1, 2, 4, 5, 3},
                           percurso_pre_ordem(r));
        beremiz::resultado("arvore classica em", std::vector<int>{4, 2, 5, 1, 3},
                           percurso_em_ordem(r));
        beremiz::resultado("arvore classica pos", std::vector<int>{4, 5, 2, 3, 1},
                           percurso_pos_ordem(r));
    }

    {
        std::vector<TreeNode> pool;
        const TreeNode* r = montar_arvore(pool, {10, -5, std::nullopt, -20});
        beremiz::resultado("desbalanceada esquerda com negativos em-ordem",
                           std::vector<int>{-20, -5, 10}, percurso_em_ordem(r));
        beremiz::resultado("desbalanceada esquerda com negativos pos-ordem",
                           std::vector<int>{-20, -5, 10}, percurso_pos_ordem(r));
    }

    std::vector<TreeNode> pool_peq, pool_grd;
    const TreeNode* r_peq = montar_arvore_completa(pool_peq, 2000);
    const TreeNode* r_grd = montar_arvore_completa(pool_grd, 20000);

    beremiz::escala("n=2000", 2000, [r_peq]() { return percurso_em_ordem(r_peq).size(); });
    beremiz::escala("n=20000", 20000, [r_grd]() { return percurso_em_ordem(r_grd).size(); });

    beremiz::finalizar();
    return 0;
}
