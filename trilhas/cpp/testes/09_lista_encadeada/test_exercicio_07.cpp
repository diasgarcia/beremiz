#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/09_lista_encadeada/exercicio_07.cpp"

namespace {

ListNode* montar_lista(std::vector<ListNode>& pool, const std::vector<int>& valores,
                       int pos_ciclo) {
    pool.clear();
    pool.reserve(valores.size());
    for (int v : valores) {
        pool.emplace_back(v, nullptr);
    }
    for (std::size_t i = 0; i + 1 < pool.size(); ++i) {
        pool[i].next = &pool[i + 1];
    }
    if (!pool.empty() && pos_ciclo >= 0 &&
        static_cast<std::size_t>(pos_ciclo) < pool.size()) {
        pool.back().next = &pool[static_cast<std::size_t>(pos_ciclo)];
    }
    return pool.empty() ? nullptr : &pool[0];
}

void verificar(const std::string& caso, const std::vector<int>& valores,
               int pos_ciclo, bool esperado) {
    std::vector<ListNode> pool;
    const ListNode* cabeca = montar_lista(pool, valores, pos_ciclo);
    beremiz::resultado(caso, esperado, possui_ciclo(cabeca));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/09_lista_encadeada/exercicio_07.cpp",
        6,
        {"possui_ciclo"},
        "fundamentos"
    );

    verificar("lista vazia", {}, -1, false);
    verificar("unico no sem ciclo", {1}, -1, false);
    verificar("unico no com auto ciclo", {1}, 0, true);
    verificar("dois nos sem ciclo", {1, 2}, -1, false);
    verificar("dois nos ciclo para cabeca", {1, 2}, 0, true);
    verificar("dois nos ciclo no ultimo", {1, 2}, 1, true);
    verificar("ciclo no meio da lista", {3, 2, 0, -4}, 1, true);
    verificar("lista longa sem ciclo", {1, 2, 3, 4, 5, 6, 7}, -1, false);
    verificar("ciclo longo de volta a cabeca", {10, 20, 30, 40, 50}, 0, true);

    std::vector<int> peq(2000), grd(20000);
    for (int i = 0; i < 2000; ++i) peq[i] = i;
    for (int i = 0; i < 20000; ++i) grd[i] = i;
    std::vector<ListNode> pool_peq, pool_grd;
    const ListNode* cab_peq = montar_lista(pool_peq, peq, 500);
    const ListNode* cab_grd = montar_lista(pool_grd, grd, 5000);

    beremiz::escala("n=2000", 2000, [cab_peq]() { return possui_ciclo(cab_peq); });
    beremiz::escala("n=20000", 20000, [cab_grd]() { return possui_ciclo(cab_grd); });

    beremiz::finalizar();
    return 0;
}
