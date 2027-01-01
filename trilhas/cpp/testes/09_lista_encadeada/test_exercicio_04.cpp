#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/09_lista_encadeada/exercicio_04.cpp"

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

std::vector<int> extrair_valores(const ListNode* cabeca, std::size_t limite) {
    std::vector<int> saida;
    for (const ListNode* atual = cabeca; atual != nullptr && saida.size() <= limite;
         atual = atual->next) {
        saida.push_back(atual->val);
    }
    return saida;
}

void verificar(const std::string& caso, const std::vector<int>& entrada,
               int novo_valor, const std::vector<int>& esperado) {
    std::vector<ListNode> pool;
    ListNode* cabeca = montar_lista(pool, entrada);
    ListNode novo_no(novo_valor);
    ListNode* resultado = inserir_ordenado(cabeca, &novo_no);
    beremiz::resultado(caso, esperado,
                       extrair_valores(resultado, entrada.size() + 1));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/09_lista_encadeada/exercicio_04.cpp",
        6,
        {"inserir_ordenado"},
        "fundamentos"
    );

    verificar("lista vazia", {}, 5, {5});
    verificar("unico no insere antes", {10}, 3, {3, 10});
    verificar("unico no insere depois", {10}, 15, {10, 15});
    verificar("insere na cabeca", {2, 4, 6}, 1, {1, 2, 4, 6});
    verificar("insere no meio", {2, 4, 6}, 5, {2, 4, 5, 6});
    verificar("insere na cauda", {2, 4, 6}, 9, {2, 4, 6, 9});
    verificar("insere valor duplicado", {1, 3, 3, 7}, 3, {1, 3, 3, 3, 7});
    verificar("valores negativos", {-10, -5, 0, 5}, -7, {-10, -7, -5, 0, 5});

    std::vector<ListNode> pool_nulo;
    ListNode* cabeca_nulo = montar_lista(pool_nulo, {1, 2, 3});
    ListNode* res_nulo = inserir_ordenado(cabeca_nulo, nullptr);
    beremiz::resultado("novo_no nulo mantem lista", std::vector<int>{1, 2, 3},
                       extrair_valores(res_nulo, 4));

    std::vector<int> base_pequena(2000);
    std::vector<int> base_grande(20000);
    for (int i = 0; i < 2000; ++i) base_pequena[i] = i * 2;
    for (int i = 0; i < 20000; ++i) base_grande[i] = i * 2;
    std::vector<ListNode> pool_pequeno;
    std::vector<ListNode> pool_grande;
    montar_lista(pool_pequeno, base_pequena);
    montar_lista(pool_grande, base_grande);

    beremiz::escala("n=2000", 2000, [&pool_pequeno]() {
        pool_pequeno.back().next = nullptr;
        ListNode novo(5000);
        ListNode* r = inserir_ordenado(&pool_pequeno[0], &novo);
        pool_pequeno.back().next = nullptr;
        return r->val + novo.val;
    });
    beremiz::escala("n=20000", 20000, [&pool_grande]() {
        pool_grande.back().next = nullptr;
        ListNode novo(50000);
        ListNode* r = inserir_ordenado(&pool_grande[0], &novo);
        pool_grande.back().next = nullptr;
        return r->val + novo.val;
    });

    beremiz::finalizar();
    return 0;
}
