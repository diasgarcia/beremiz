#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/09_lista_encadeada/exercicio_01.cpp"

namespace {

ListNode* montar_lista(std::vector<ListNode>& pool, const std::vector<int>& valores) {
    pool.clear();
    pool.reserve(valores.size());
    for (int v : valores) {
        pool.emplace_back(v, nullptr);
    }
    for (std::size_t i = 0; i + 1 < pool.size(); ++i) {
        pool[i].next = &pool[i + 1];
    }
    return pool.empty() ? nullptr : &pool[0];
}

void verificar(const std::string& caso, const std::vector<int>& valores,
               int alvo, int esperado) {
    std::vector<ListNode> pool;
    const ListNode* cabeca = montar_lista(pool, valores);
    beremiz::resultado(caso, esperado, buscar_primeiro_indice(cabeca, alvo));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/09_lista_encadeada/exercicio_01.cpp",
        5,
        {"buscar_primeiro_indice"},
        "fundamentos"
    );

    verificar("lista vazia", {}, 5, -1);
    verificar("unico no encontrado", {10}, 10, 0);
    verificar("unico no ausente", {10}, 99, -1);
    verificar("dois nos alvo na cabeca", {3, 7}, 3, 0);
    verificar("dois nos alvo na cauda", {3, 7}, 7, 1);
    verificar("alvo no meio com duplicados", {4, 8, 15, 8, 23}, 8, 1);
    verificar("todos iguais", {5, 5, 5, 5}, 5, 0);
    verificar("valores negativos", {-20, -10, -5, 0}, -5, 2);
    verificar("alvo ausente em lista longa", {1, 2, 3, 4, 5, 6}, 42, -1);

    std::vector<int> valores_pequenos(2000);
    std::vector<int> valores_grandes(20000);
    for (int i = 0; i < 2000; ++i) {
        valores_pequenos[i] = i;
    }
    for (int i = 0; i < 20000; ++i) {
        valores_grandes[i] = i;
    }
    std::vector<ListNode> pool_pequeno;
    std::vector<ListNode> pool_grande;
    const ListNode* lista_pequena = montar_lista(pool_pequeno, valores_pequenos);
    const ListNode* lista_grande = montar_lista(pool_grande, valores_grandes);

    beremiz::escala("n=2000", 2000, [lista_pequena]() {
        return buscar_primeiro_indice(lista_pequena, 1999);
    });
    beremiz::escala("n=20000", 20000, [lista_grande]() {
        return buscar_primeiro_indice(lista_grande, 19999);
    });

    beremiz::finalizar();
    return 0;
}
