#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/09_lista_encadeada/exercicio_02.cpp"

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

void religar_pool(std::vector<ListNode>& pool) {
    for (std::size_t i = 0; i + 1 < pool.size(); ++i) {
        pool[i].next = &pool[i + 1];
    }
    if (!pool.empty()) {
        pool.back().next = nullptr;
    }
}

std::vector<int> extrair_valores(const ListNode* cabeca, std::size_t limite) {
    std::vector<int> saida;
    for (const ListNode* atual = cabeca; atual != nullptr && saida.size() <= limite;
         atual = atual->next) {
        saida.push_back(atual->val);
    }
    return saida;
}

void verificar(const std::string& caso, const std::vector<int>& entrada,
               int valor, const std::vector<int>& esperado) {
    std::vector<ListNode> pool;
    ListNode* cabeca = montar_lista(pool, entrada);
    ListNode* resultado = remover_ocorrencias(cabeca, valor);
    beremiz::resultado(caso, esperado, extrair_valores(resultado, entrada.size()));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/09_lista_encadeada/exercicio_02.cpp",
        5,
        {"remover_ocorrencias"},
        "fundamentos"
    );

    verificar("lista vazia", {}, 1, {});
    verificar("unico no removido", {7}, 7, {});
    verificar("unico no mantido", {7}, 3, {7});
    verificar("todos os nos removidos", {5, 5, 5, 5}, 5, {});
    verificar("remocao apenas da cabeca", {6, 1, 2, 3}, 6, {1, 2, 3});
    verificar("remocao apenas da cauda", {1, 2, 3, 6}, 6, {1, 2, 3});
    verificar("remocoes consecutivas no inicio e meio", {2, 2, 1, 2, 2, 3}, 2, {1, 3});
    verificar("valor ausente preserva lista", {-3, 0, 4, 9}, 5, {-3, 0, 4, 9});
    verificar("valores negativos removidos", {-1, 2, -1, -4, -1}, -1, {2, -4});

    std::vector<ListNode> pool_pequeno;
    std::vector<ListNode> pool_grande;
    std::vector<int> base_pequena(2000);
    std::vector<int> base_grande(20000);
    for (int i = 0; i < 2000; ++i) base_pequena[i] = i % 4;
    for (int i = 0; i < 20000; ++i) base_grande[i] = i % 4;
    montar_lista(pool_pequeno, base_pequena);
    montar_lista(pool_grande, base_grande);

    beremiz::escala("n=2000", 2000, [&pool_pequeno]() {
        religar_pool(pool_pequeno);
        ListNode* r = remover_ocorrencias(&pool_pequeno[0], 0);
        return r != nullptr ? r->val : -1;
    });
    beremiz::escala("n=20000", 20000, [&pool_grande]() {
        religar_pool(pool_grande);
        ListNode* r = remover_ocorrencias(&pool_grande[0], 0);
        return r != nullptr ? r->val : -1;
    });

    beremiz::finalizar();
    return 0;
}
