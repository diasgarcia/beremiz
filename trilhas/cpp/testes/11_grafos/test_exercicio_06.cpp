#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/11_grafos/exercicio_06.cpp"

namespace {

GraphNode* montar_grafo(std::vector<GraphNode>& pool,
                        int n,
                        const std::vector<std::pair<int, int>>& arestas) {
    pool.clear();
    pool.reserve(static_cast<std::size_t>(n));
    for (int i = 1; i <= n; ++i) {
        pool.emplace_back(i);
    }
    for (const auto& [u, v] : arestas) {
        pool[static_cast<std::size_t>(u)].neighbors.push_back(&pool[static_cast<std::size_t>(v)]);
        if (u != v) {
            pool[static_cast<std::size_t>(v)].neighbors.push_back(&pool[static_cast<std::size_t>(u)]);
        }
    }
    return n > 0 ? &pool[0] : nullptr;
}

void liberar_clone(GraphNode* raiz) {
    if (raiz == nullptr) return;
    std::unordered_set<GraphNode*> vistos;
    std::queue<GraphNode*> fila;
    vistos.insert(raiz);
    fila.push(raiz);
    while (!fila.empty()) {
        GraphNode* u = fila.front();
        fila.pop();
        for (GraphNode* v : u->neighbors) {
            if (vistos.insert(v).second) {
                fila.push(v);
            }
        }
    }
    for (GraphNode* ptr : vistos) {
        delete ptr;
    }
}

bool validar_clone_profundo(const GraphNode* orig, const GraphNode* copia) {
    if (orig == nullptr || copia == nullptr) {
        return orig == copia;
    }
    std::unordered_set<const GraphNode*> enderecos_orig;
    std::unordered_map<const GraphNode*, const GraphNode*> pareamento;
    std::queue<std::pair<const GraphNode*, const GraphNode*>> fila;

    pareamento[orig] = copia;
    fila.emplace(orig, copia);

    while (!fila.empty()) {
        const auto [u, cu] = fila.front();
        fila.pop();
        if (u == cu || u->val != cu->val || u->neighbors.size() != cu->neighbors.size()) {
            return false;
        }
        enderecos_orig.insert(u);
        for (std::size_t i = 0; i < u->neighbors.size(); ++i) {
            const GraphNode* v = u->neighbors[i];
            const GraphNode* cv = cu->neighbors[i];
            if (v == cv) return false;
            const auto it = pareamento.find(v);
            if (it == pareamento.end()) {
                pareamento[v] = cv;
                fila.emplace(v, cv);
            } else if (it->second != cv) {
                return false;
            }
        }
    }
    for (const auto& [o, c] : pareamento) {
        (void)o;
        if (enderecos_orig.find(c) != enderecos_orig.end()) {
            return false;
        }
    }
    return true;
}

void verificar(const std::string& caso,
               int n,
               const std::vector<std::pair<int, int>>& arestas) {
    std::vector<GraphNode> pool;
    const GraphNode* orig = montar_grafo(pool, n, arestas);
    GraphNode* copia = clonar_grafo(orig);
    const bool ok = validar_clone_profundo(orig, copia);
    liberar_clone(copia);
    beremiz::resultado(caso, true, ok);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/11_grafos/exercicio_06.cpp",
        7,
        {"clonar_grafo"},
        "fundamentos"
    );

    beremiz::resultado("grafo nulo", true, clonar_grafo(nullptr) == nullptr);
    verificar("unico no isolado", 1, {});
    verificar("unico no com auto laco", 1, {{0, 0}});
    verificar("dois nos conectados", 2, {{0, 1}});
    verificar("ciclo quadrado leetcode 133", 4, {{0, 1}, {1, 2}, {2, 3}, {3, 0}});
    verificar("triangulo completo k3", 3, {{0, 1}, {1, 2}, {2, 0}});
    verificar("estrela 5 nos", 5, {{0, 1}, {0, 2}, {0, 3}, {0, 4}});
    verificar("cadeia linear 6 nos", 6, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}});
    verificar("grafo denso k4 com auto laco", 4, {{0, 0}, {0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}});

    std::vector<std::pair<int, int>> a_peq, a_grd;
    for (int i = 0; i < 999; ++i) a_peq.emplace_back(i, i + 1);
    a_peq.emplace_back(999, 0);
    for (int i = 0; i < 9999; ++i) a_grd.emplace_back(i, i + 1);
    a_grd.emplace_back(9999, 0);

    std::vector<GraphNode> p_peq, p_grd;
    const GraphNode* g_peq = montar_grafo(p_peq, 1000, a_peq);
    const GraphNode* g_grd = montar_grafo(p_grd, 10000, a_grd);

    beremiz::escala("n=1000", 1000, [g_peq]() {
        GraphNode* c = clonar_grafo(g_peq);
        const int v = c->val;
        liberar_clone(c);
        return v;
    });
    beremiz::escala("n=10000", 10000, [g_grd]() {
        GraphNode* c = clonar_grafo(g_grd);
        const int v = c->val;
        liberar_clone(c);
        return v;
    });

    beremiz::finalizar();
    return 0;
}
