/*
Exercício 04 — Inserção Ordenada na Corrente

Enunciado:
Dada a cabeça de uma lista encadeada simples já ordenada em ordem não
decrescente e um ponteiro para um novo nó isolado (novo_no), implemente a
função inserir_ordenado(cabeca, novo_no) que insere novo_no na posição correta
mantendo a lista ordenada e retorna a nova cabeça. Se novo_no for nullptr,
retorne cabeca inalterada.

Exemplos:
    inserir_ordenado(nullptr, [5])             -> [5]
    inserir_ordenado([2, 4, 6], [1])           -> [1, 2, 4, 6]
    inserir_ordenado([2, 4, 6], [5])           -> [2, 4, 5, 6]
    inserir_ordenado([2, 4, 6], [9])           -> [2, 4, 6, 9]

Restrições:
    0 <= comprimento da lista <= 100_000
    -1_000_000_000 <= val <= 1_000_000_000
    Use o próprio novo_no recebido sem alocar novos nós.
    Modo fundamentos: não converta a lista para vetor/array e não use
    bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — percurso linear até o ponto de inserção.
    Espaço extra: O(1) — nó sentinela na stack e ponteiro cursor.
*/

struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int v, ListNode* proximo = nullptr)
        : val(v), next(proximo) {}
};

ListNode* inserir_ordenado(ListNode* cabeca, ListNode* novo_no) {
    if (novo_no == nullptr) {
        return cabeca;
    }

    ListNode dummy(0, cabeca);
    ListNode* anterior = &dummy;

    while (anterior->next != nullptr && anterior->next->val < novo_no->val) {
        anterior = anterior->next;
    }

    novo_no->next = anterior->next;
    anterior->next = novo_no;
    return dummy.next;
}
