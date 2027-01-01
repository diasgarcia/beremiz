#include <optional>
#include <queue>
#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/10_arvores/exercicio_05.cpp"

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

std::string serializar_bfs(const TreeNode* raiz) {
    if (raiz == nullptr) return "[]";
    std::vector<std::string> itens;
    std::queue<const TreeNode*> fila;
    fila.push(raiz);
    while (!fila.empty()) {
        const TreeNode* no = fila.front();
        fila.pop();
        if (no == nullptr) {
            itens.push_back("null");
        } else {
            itens.push_back(std::to_string(no->val));
            fila.push(no->left);
            fila.push(no->right);
        }
    }
    while (!itens.empty() && itens.back() == "null") {
        itens.pop_back();
    }
    std::string out = "[";
    for (std::size_t i = 0; i < itens.size(); ++i) {
        if (i > 0) out += ", ";
        out += itens[i];
    }
    out += "]";
    return out;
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
               const std::string& esperado) {
    std::vector<TreeNode> pool;
    TreeNode* r = montar_arvore(pool, entrada);
    TreeNode* inv = inverter_arvore(r);
    beremiz::resultado(caso, esperado, serializar_bfs(inv));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/10_arvores/exercicio_05.cpp",
        4,
        {"inverter_arvore"},
        "fundamentos"
    );

    verificar("arvore vazia", {}, "[]");
    verificar("apenas raiz", {1}, "[1]");
    verificar("tres nos", {2, 1, 3}, "[2, 3, 1]");
    verificar("exemplo leetcode 226", {4, 2, 7, 1, 3, 6, 9}, "[4, 7, 2, 9, 6, 3, 1]");
    verificar("apenas filho esquerdo vira direito", {1, 2}, "[1, null, 2]");
    verificar("apenas filho direito vira esquerdo", {1, std::nullopt, 2}, "[1, 2]");
    verificar("arvore assimetrica", {1, 2, 3, 4, std::nullopt, std::nullopt, 5},
              "[1, 3, 2, 5, null, null, 4]");
    verificar("valores negativos", {-1, -2, -3, -4, -5}, "[-1, -3, -2, null, null, -5, -4]");

    {
        std::vector<TreeNode> pool;
        TreeNode* r = montar_arvore(pool, {4, 2, 7, 1, 3, 6, 9});
        r = inverter_arvore(inverter_arvore(r));
        beremiz::resultado("dupla inversao restaura original",
                           std::string("[4, 2, 7, 1, 3, 6, 9]"), serializar_bfs(r));
    }

    std::vector<TreeNode> pool_peq, pool_grd;
    TreeNode* r_peq = montar_completa(pool_peq, 2000);
    TreeNode* r_grd = montar_completa(pool_grd, 20000);

    beremiz::escala("n=2000", 2000, [r_peq]() { return inverter_arvore(r_peq)->val; });
    beremiz::escala("n=20000", 20000, [r_grd]() { return inverter_arvore(r_grd)->val; });

    beremiz::finalizar();
    return 0;
}
