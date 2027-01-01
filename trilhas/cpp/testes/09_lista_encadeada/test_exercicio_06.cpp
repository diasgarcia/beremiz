#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/09_lista_encadeada/exercicio_06.cpp"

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
               int indice_esperado) {
    std::vector<ListNode> pool;
    ListNode* cabeca = montar_lista(pool, valores);
    ListNode* meio = encontrar_meio(cabeca);
    if (indice_esperado < 0) {
        beremiz::resultado(caso, true, meio == nullptr);
        return;
    }
    const ListNode* esperado = &pool[static_cast<std::size_t>(indice_esperado)];
    beremiz::resultado(caso, esperado->val, meio != nullptr ? meio->val : -999999);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/09_lista_encadeada/exercicio_06.cpp",
        5,
        {"encontrar_meio"},
        "fundamentos"
    );

    verificar("lista vazia", {}, -1);
    verificar("unico no", {10}, 0);
    verificar("dois nos comprimento par", {1, 2}, 1);
    verificar("tres nos comprimento impar", {10, 20, 30}, 1);
    verificar("quatro nos comprimento par", {10, 20, 30, 40}, 2);
    verificar("cinco nos comprimento impar", {1, 2, 3, 4, 5}, 2);
    verificar("seis nos comprimento par", {1, 2, 3, 4, 5, 6}, 3);
    verificar("valores negativos", {-9, -4, -1, 0, 5}, 2);
    verificar("valores repetidos retorna no exato", {7, 7, 7, 7}, 2);

    std::vector<int> peq(2000), grd(20000);
    for (int i = 0; i < 2000; ++i) peq[i] = i;
    for (int i = 0; i < 20000; ++i) grd[i] = i;
    std::vector<ListNode> pool_peq, pool_grd;
    ListNode* cab_peq = montar_lista(pool_peq, peq);
    ListNode* cab_grd = montar_lista(pool_grd, grd);

    beremiz::escala("n=2000", 2000, [cab_peq]() {
        ListNode* m = encontrar_meio(cab_peq);
        return m != nullptr ? m->val : -1;
    });
    beremiz::escala("n=20000", 20000, [cab_grd]() {
        ListNode* m = encontrar_meio(cab_grd);
        return m != nullptr ? m->val : -1;
    });

    beremiz::finalizar();
    return 0;
}
