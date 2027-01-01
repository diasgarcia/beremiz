/*
Exercício 02 — Remoção Segura com Nó Sentinela

Enunciado:
Dada a cabeça de uma lista encadeada simples e um inteiro valor, implemente a
função remover_ocorrencias(cabeca, valor) que desconecta da lista todos os nós
cujo campo val seja igual a valor, retornando a nova cabeça da lista. Utilize um
nó sentinela (dummy) na stack para tratar a remoção da cabeça com a mesma lógica
dos demais nós.

Exemplos:
    remover_ocorrencias(nullptr, 1)               -> []
    remover_ocorrencias([7, 7, 7], 7)             -> []
    remover_ocorrencias([1, 2, 6, 3, 6], 6)       -> [1, 2, 3]
    remover_ocorrencias([6, 1, 2], 6)             -> [1, 2]

Restrições:
    0 <= comprimento da lista <= 100_000
    -1_000_000_000 <= val, valor <= 1_000_000_000
    Apenas religue os ponteiros dos nós existentes; não aloque (new) nem libere
    (delete) nós, pois a posse da memória pertence ao chamador.
    Modo fundamentos: não converta a lista para vetor/array e não use
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista.
    Espaço extra: O(1) — apenas nó sentinela na stack e ponteiro auxiliar.
*/

struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int v, ListNode* proximo = nullptr)
        : val(v), next(proximo) {}
};

ListNode* remover_ocorrencias(ListNode* cabeca, int valor) {
    ListNode dummy(0, cabeca);
    ListNode* anterior = &dummy;

    while (anterior->next != nullptr) {
        if (anterior->next->val == valor) {
            anterior->next = anterior->next->next;
        } else {
            anterior = anterior->next;
        }
    }

    return dummy.next;
}
