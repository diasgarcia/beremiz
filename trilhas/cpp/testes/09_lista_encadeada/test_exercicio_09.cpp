#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/09_lista_encadeada/exercicio_09.cpp"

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
               int n, const std::vector<int>& esperado) {
    std::vector<ListNode> pool;
    ListNode* cabeca = montar_lista(pool, entrada);
    ListNode* resultado = remover_enesimo_do_fim(cabeca, n);
    beremiz::resultado(caso, esperado, extrair_valores(resultado, entrada.size()));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/09_lista_encadeada/exercicio_09.cpp",
        8,
        {"remover_enesimo_do_fim"},
        "fundamentos"
    );

    verificar("lista vazia", {}, 1, {});
    verificar("unico no n=1", {1}, 1, {});
    verificar("dois nos remove cauda", {1, 2}, 1, {1});
    verificar("dois nos remove cabeca", {1, 2}, 2, {2});
    verificar("remove do meio", {1, 2, 3, 4, 5}, 2, {1, 2, 3, 5});
    verificar("remove cabeca em lista longa", {10, 20, 30, 40}, 4, {20, 30, 40});
    verificar("remove cauda em lista longa", {10, 20, 30, 40}, 1, {10, 20, 30});
    verificar("n maior que tamanho mantem lista", {1, 2, 3}, 5, {1, 2, 3});
    verificar("n zero mantem lista", {1, 2, 3}, 0, {1, 2, 3});

    std::vector<int> peq(2000), grd(20000);
    for (int i = 0; i < 2000; ++i) peq[i] = i;
    for (int i = 0; i < 20000; ++i) grd[i] = i;
    std::vector<ListNode> pool_peq, pool_grd;
    montar_lista(pool_peq, peq);
    montar_lista(pool_grd, grd);

    beremiz::escala("n=2000", 2000, [&pool_peq]() {
        religar_pool(pool_peq);
        ListNode* r = remover_enesimo_do_fim(&pool_peq[0], 50);
        return r != nullptr ? r->val : -1;
    });
    beremiz::escala("n=20000", 20000, [&pool_grd]() {
        religar_pool(pool_grd);
        ListNode* r = remover_enesimo_do_fim(&pool_grd[0], 50);
        return r != nullptr ? r->val : -1;
    });

    beremiz::finalizar();
    return 0;
}
