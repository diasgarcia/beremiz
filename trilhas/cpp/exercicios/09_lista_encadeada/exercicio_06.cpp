/*
Exercício 06 — O Elo Central da Corrente

Enunciado:
Dada a cabeça de uma lista encadeada simples, implemente a função
encontrar_meio(cabeca) que retorna um ponteiro para o nó central usando a
técnica de ponteiro lento e ponteiro rápido. Se a lista tiver comprimento par,
retorne o segundo dos dois nós centrais. Para lista vazia, retorne nullptr.

Exemplos:
    encontrar_meio(nullptr)            -> nullptr
    encontrar_meio([10])               -> nó 10
    encontrar_meio([1, 2])             -> nó 2
    encontrar_meio([1, 2, 3, 4, 5])    -> nó 3
    encontrar_meio([1, 2, 3, 4, 5, 6]) -> nó 4

Restrições:
    0 <= comprimento da lista <= 100_000
    A lista não contém ciclos.
    Não modifique a lista.
    Modo fundamentos: resolva em uma única passagem sem converter a lista para
    vetor/array e sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passagem com ponteiro lento (1 passo) e rápido
    (2 passos).
    Espaço extra: O(1) — apenas dois ponteiros auxiliares.
*/

struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int v, ListNode* proximo = nullptr)
        : val(v), next(proximo) {}
};

ListNode* encontrar_meio(ListNode* cabeca) {
    ListNode* lento = cabeca;
    ListNode* rapido = cabeca;

    while (rapido != nullptr && rapido->next != nullptr) {
        lento = lento->next;
        rapido = rapido->next->next;
    }

    return lento;
}
