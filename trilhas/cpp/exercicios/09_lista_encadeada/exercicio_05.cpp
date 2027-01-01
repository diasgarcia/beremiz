/*
Exercício 05 — Merge Two Sorted Lists (LeetCode 21)

Enunciado:
Dadas as cabeças de duas listas encadeadas simples l1 e l2 ordenadas em ordem
não decrescente, implemente a função mesclar_listas_ordenadas(l1, l2) que
combina todos os nós de ambas em uma única lista ordenada religando apenas os
ponteiros dos nós existentes, retornando a cabeça da lista resultante.

Exemplos:
    mesclar_listas_ordenadas(nullptr, nullptr)          -> []
    mesclar_listas_ordenadas(nullptr, [0])              -> [0]
    mesclar_listas_ordenadas([1, 2, 4], [1, 3, 4])      -> [1, 1, 2, 3, 4, 4]
    mesclar_listas_ordenadas([-5, 0], [-3, 2, 8])       -> [-5, -3, 0, 2, 8]

Restrições:
    0 <= comprimento de l1, l2 <= 50_000
    -1_000_000_000 <= val <= 1_000_000_000
    Preserve e reconecte os nós originais sem alocar novos nós.
    Modo fundamentos: não converta as listas para vetor/array e não use
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n + m) — visita cada nó das duas listas no máximo uma vez.
    Espaço extra: O(1) — nó sentinela na stack e ponteiro cauda.
*/

struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int v, ListNode* proximo = nullptr)
        : val(v), next(proximo) {}
};

ListNode* mesclar_listas_ordenadas(ListNode* l1, ListNode* l2) {
    ListNode dummy(0);
    ListNode* cauda = &dummy;

    while (l1 != nullptr && l2 != nullptr) {
        if (l1->val <= l2->val) {
            cauda->next = l1;
            l1 = l1->next;
        } else {
            cauda->next = l2;
            l2 = l2->next;
        }
        cauda = cauda->next;
    }

    cauda->next = (l1 != nullptr) ? l1 : l2;
    return dummy.next;
}
