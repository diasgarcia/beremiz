/*
Exercício 03 — Reverse Linked List (LeetCode 206)

Enunciado:
Dada a cabeça de uma lista encadeada simples, implemente a função
inverter_lista(cabeca) que inverte a direção de todos os ponteiros da lista
in-place e retorna a nova cabeça.

Exemplos:
    inverter_lista(nullptr)            -> []
    inverter_lista([1])                -> [1]
    inverter_lista([1, 2])             -> [2, 1]
    inverter_lista([1, 2, 3, 4, 5])    -> [5, 4, 3, 2, 1]

Restrições:
    0 <= comprimento da lista <= 100_000
    -1_000_000_000 <= val <= 1_000_000_000
    Inverta os próprios nós existentes religando seus ponteiros; não aloque
    novos nós nem converta a lista para vetor/array.
    Modo fundamentos: sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista.
    Espaço extra: O(1) — apenas três ponteiros auxiliares (anterior, atual,
    proximo).
*/

struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int v, ListNode* proximo = nullptr)
        : val(v), next(proximo) {}
};

ListNode* inverter_lista(ListNode* cabeca) {
    ListNode* anterior = nullptr;
    ListNode* atual = cabeca;

    while (atual != nullptr) {
        ListNode* proximo = atual->next;
        atual->next = anterior;
        anterior = atual;
        atual = proximo;
    }

    return anterior;
}
