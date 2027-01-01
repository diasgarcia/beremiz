#include <optional>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/10_arvores/exercicio_04.cpp"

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
    for (int i = 0; i < n; ++i) pool.emplace_back(1);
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
        "exercicios/10_arvores/exercicio_04.cpp",
        7,
        {"arvores_iguais", "arvore_simetrica"},
        "fundamentos"
    );

    beremiz::resultado("iguais ambas vazias", true, arvores_iguais(nullptr, nullptr));
    {
        std::vector<TreeNode> pa, pb;
        const TreeNode* a = montar_arvore(pa, {1});
        beremiz::resultado("iguais uma vazia outra nao", false, arvores_iguais(a, nullptr));
        const TreeNode* b = montar_arvore(pb, {1, 2, 3});
        const TreeNode* c = montar_arvore(pa, {1, 2, 3});
        beremiz::resultado("iguais identicas", true, arvores_iguais(c, b));
    }
    {
        std::vector<TreeNode> pa, pb;
        const TreeNode* a = montar_arvore(pa, {1, 2});
        const TreeNode* b = montar_arvore(pb, {1, std::nullopt, 2});
        beremiz::resultado("iguais estrutura diferente mesmo valor", false, arvores_iguais(a, b));
    }
    {
        std::vector<TreeNode> pa, pb;
        const TreeNode* a = montar_arvore(pa, {1, 2, 1});
        const TreeNode* b = montar_arvore(pb, {1, 1, 2});
        beremiz::resultado("iguais valores trocados", false, arvores_iguais(a, b));
    }

    beremiz::resultado("simetrica vazia", true, arvore_simetrica(nullptr));
    {
        std::vector<TreeNode> pool;
        beremiz::resultado("simetrica apenas raiz", true,
                           arvore_simetrica(montar_arvore(pool, {5})));
    }
    {
        std::vector<TreeNode> pool;
        beremiz::resultado("simetrica espelho valido", true,
                           arvore_simetrica(montar_arvore(pool, {1, 2, 2, 3, 4, 4, 3})));
    }
    {
        std::vector<TreeNode> pool;
        beremiz::resultado("simetrica mesma direcao nao e espelho", false,
                           arvore_simetrica(montar_arvore(pool, {1, 2, 2, std::nullopt, 3, std::nullopt, 3})));
    }
    {
        std::vector<TreeNode> pool;
        beremiz::resultado("simetrica valores negativos espelhados", true,
                           arvore_simetrica(montar_arvore(pool, {0, -5, -5, std::nullopt, -1, -1, std::nullopt})));
    }

    std::vector<TreeNode> p1, p2, g1, g2;
    const TreeNode* rp1 = montar_completa(p1, 2000);
    const TreeNode* rp2 = montar_completa(p2, 2000);
    const TreeNode* rg1 = montar_completa(g1, 20000);
    const TreeNode* rg2 = montar_completa(g2, 20000);

    beremiz::escala("n=2000", 2000, [rp1, rp2]() { return arvores_iguais(rp1, rp2); });
    beremiz::escala("n=20000", 20000, [rg1, rg2]() { return arvores_iguais(rg1, rg2); });

    beremiz::finalizar();
    return 0;
}
