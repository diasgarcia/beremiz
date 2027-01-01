#include <limits>
#include <optional>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/10_arvores/exercicio_08.cpp"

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
               bool esperado) {
    std::vector<TreeNode> pool;
    const TreeNode* r = montar_arvore(pool, niveis);
    beremiz::resultado(caso, esperado, validar_bst(r));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/10_arvores/exercicio_08.cpp",
        7,
        {"validar_bst", "validar_intervalo"},
        "fundamentos"
    );

    const int imin = std::numeric_limits<int>::min();
    const int imax = std::numeric_limits<int>::max();

    verificar("arvore vazia", {}, true);
    verificar("apenas raiz", {5}, true);
    verificar("bst simples valida", {2, 1, 3}, true);
    verificar("filho direito menor que raiz", {5, 1, 4, std::nullopt, std::nullopt, 3, 6}, false);
    verificar("violacao em neto a direita", {10, 5, 15, std::nullopt, std::nullopt, 6, 20}, false);
    verificar("violacao em neto a esquerda", {10, 5, 15, 2, 12}, false);
    verificar("valores duplicados invalidos", {2, 2, 2}, false);
    verificar("extremo INT_MIN como unica raiz", {imin}, true);
    verificar("extremo INT_MAX como unica raiz", {imax}, true);
    verificar("extremos INT_MIN e INT_MAX validos", {0, imin, imax}, true);
    verificar("duplicado com INT_MIN invalido", {imin, imin}, false);

    std::vector<TreeNode> pool_peq, pool_grd;
    pool_peq.reserve(2000);
    pool_grd.reserve(20000);
    const TreeNode* r_peq = montar_bst_balanceada(pool_peq, 1, 2000);
    const TreeNode* r_grd = montar_bst_balanceada(pool_grd, 1, 20000);

    beremiz::escala("n=2000", 2000, [r_peq]() { return validar_bst(r_peq); });
    beremiz::escala("n=20000", 20000, [r_grd]() { return validar_bst(r_grd); });

    beremiz::finalizar();
    return 0;
}
