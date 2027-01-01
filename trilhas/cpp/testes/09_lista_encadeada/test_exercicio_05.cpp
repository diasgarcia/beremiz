#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/09_lista_encadeada/exercicio_05.cpp"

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

void verificar(const std::string& caso, const std::vector<int>& a,
               const std::vector<int>& b, const std::vector<int>& esperado) {
    std::vector<ListNode> pool_a;
    std::vector<ListNode> pool_b;
    ListNode* l1 = montar_lista(pool_a, a);
    ListNode* l2 = montar_lista(pool_b, b);
    ListNode* mesclada = mesclar_listas_ordenadas(l1, l2);
    beremiz::resultado(caso, esperado, extrair_valores(mesclada, a.size() + b.size()));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/09_lista_encadeada/exercicio_05.cpp",
        7,
        {"mesclar_listas_ordenadas"},
        "fundamentos"
    );

    verificar("ambas vazias", {}, {}, {});
    verificar("primeira vazia", {}, {0}, {0});
    verificar("segunda vazia", {1, 2, 3}, {}, {1, 2, 3});
    verificar("um no em cada", {5}, {2}, {2, 5});
    verificar("intercaladas com duplicados", {1, 2, 4}, {1, 3, 4}, {1, 1, 2, 3, 4, 4});
    verificar("blocos disjuntos", {1, 2, 3}, {10, 20, 30}, {1, 2, 3, 10, 20, 30});
    verificar("blocos disjuntos invertidos", {10, 20}, {1, 2, 3}, {1, 2, 3, 10, 20});
    verificar("valores negativos", {-10, -2, 4}, {-5, 0, 4, 9}, {-10, -5, -2, 0, 4, 4, 9});
    verificar("todos iguais", {2, 2}, {2, 2, 2}, {2, 2, 2, 2, 2});

    std::vector<int> a_peq(1000), b_peq(1000);
    std::vector<int> a_grd(10000), b_grd(10000);
    for (int i = 0; i < 1000; ++i) {
        a_peq[i] = i * 2;
        b_peq[i] = i * 2 + 1;
    }
    for (int i = 0; i < 10000; ++i) {
        a_grd[i] = i * 2;
        b_grd[i] = i * 2 + 1;
    }
    std::vector<ListNode> pa_peq, pb_peq, pa_grd, pb_grd;
    montar_lista(pa_peq, a_peq);
    montar_lista(pb_peq, b_peq);
    montar_lista(pa_grd, a_grd);
    montar_lista(pb_grd, b_grd);

    beremiz::escala("n=2000", 2000, [&pa_peq, &pb_peq]() {
        religar_pool(pa_peq);
        religar_pool(pb_peq);
        ListNode* r = mesclar_listas_ordenadas(&pa_peq[0], &pb_peq[0]);
        return r->val;
    });
    beremiz::escala("n=20000", 20000, [&pa_grd, &pb_grd]() {
        religar_pool(pa_grd);
        religar_pool(pb_grd);
        ListNode* r = mesclar_listas_ordenadas(&pa_grd[0], &pb_grd[0]);
        return r->val;
    });

    beremiz::finalizar();
    return 0;
}
