#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/09_lista_encadeada/exercicio_08.cpp"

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
               int k, int esperado_val, bool espera_nulo = false) {
    std::vector<ListNode> pool;
    const ListNode* cabeca = montar_lista(pool, valores);
    const ListNode* obtido = obter_kesimo_do_fim(cabeca, k);
    if (espera_nulo) {
        beremiz::resultado(caso, true, obtido == nullptr);
        return;
    }
    beremiz::resultado(caso, esperado_val, obtido != nullptr ? obtido->val : -999999);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/09_lista_encadeada/exercicio_08.cpp",
        8,
        {"obter_kesimo_do_fim"},
        "fundamentos"
    );

    verificar("lista vazia", {}, 1, 0, true);
    verificar("k igual a zero", {1, 2, 3}, 0, 0, true);
    verificar("k negativo", {1, 2, 3}, -2, 0, true);
    verificar("unico no k=1", {42}, 1, 42);
    verificar("unico no k maior que tamanho", {42}, 2, 0, true);
    verificar("ultimo no k=1", {10, 20, 30, 40}, 1, 40);
    verificar("no no meio k=2", {10, 20, 30, 40}, 2, 30);
    verificar("cabeca k igual ao comprimento", {10, 20, 30, 40}, 4, 10);
    verificar("k maior que comprimento", {10, 20, 30}, 5, 0, true);

    std::vector<int> peq(2000), grd(20000);
    for (int i = 0; i < 2000; ++i) peq[i] = i;
    for (int i = 0; i < 20000; ++i) grd[i] = i;
    std::vector<ListNode> pool_peq, pool_grd;
    const ListNode* cab_peq = montar_lista(pool_peq, peq);
    const ListNode* cab_grd = montar_lista(pool_grd, grd);

    beremiz::escala("n=2000", 2000, [cab_peq]() {
        const ListNode* r = obter_kesimo_do_fim(cab_peq, 100);
        return r != nullptr ? r->val : -1;
    });
    beremiz::escala("n=20000", 20000, [cab_grd]() {
        const ListNode* r = obter_kesimo_do_fim(cab_grd, 100);
        return r != nullptr ? r->val : -1;
    });

    beremiz::finalizar();
    return 0;
}
