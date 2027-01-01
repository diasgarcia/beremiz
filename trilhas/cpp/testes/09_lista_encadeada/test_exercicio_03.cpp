#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "exercicios/09_lista_encadeada/exercicio_03.cpp"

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
               const std::vector<int>& esperado) {
    std::vector<ListNode> pool;
    ListNode* cabeca = montar_lista(pool, entrada);
    ListNode* invertida = inverter_lista(cabeca);
    beremiz::resultado(caso, esperado, extrair_valores(invertida, entrada.size()));
}

}  // namespace

int main() {
    beremiz::iniciar(
        "exercicios/09_lista_encadeada/exercicio_03.cpp",
        4,
        {"inverter_lista"},
        "fundamentos"
    );

    verificar("lista vazia", {}, {});
    verificar("unico no", {42}, {42});
    verificar("dois nos", {1, 2}, {2, 1});
    verificar("comprimento impar", {1, 2, 3, 4, 5}, {5, 4, 3, 2, 1});
    verificar("comprimento par", {10, 20, 30, 40}, {40, 30, 20, 10});
    verificar("valores negativos e zero", {-5, 0, 5, -10}, {-10, 5, 0, -5});
    verificar("valores duplicados", {3, 3, 1, 3}, {3, 1, 3, 3});
    verificar("palindromo", {1, 2, 3, 2, 1}, {1, 2, 3, 2, 1});

    std::vector<ListNode> pool_in_place;
    ListNode* inicio = montar_lista(pool_in_place, {10, 20, 30});
    const ListNode* ultimo_original = &pool_in_place[2];
    ListNode* nova_cabeca = inverter_lista(inicio);
    beremiz::resultado("preserva endereco dos nos in-place", true,
                       nova_cabeca == ultimo_original);

    std::vector<int> vals_pequenos(2000);
    std::vector<int> vals_grandes(20000);
    for (int i = 0; i < 2000; ++i) vals_pequenos[i] = i;
    for (int i = 0; i < 20000; ++i) vals_grandes[i] = i;
    std::vector<ListNode> pool_pequeno;
    std::vector<ListNode> pool_grande;
    ListNode* cab_pequena = montar_lista(pool_pequeno, vals_pequenos);
    ListNode* cab_grande = montar_lista(pool_grande, vals_grandes);

    beremiz::escala("n=2000", 2000, [&cab_pequena]() {
        cab_pequena = inverter_lista(cab_pequena);
        return cab_pequena->val;
    });
    beremiz::escala("n=20000", 20000, [&cab_grande]() {
        cab_grande = inverter_lista(cab_grande);
        return cab_grande->val;
    });

    beremiz::finalizar();
    return 0;
}
