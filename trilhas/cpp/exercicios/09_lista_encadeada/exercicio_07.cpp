/*
Exercício 07 — Linked List Cycle (LeetCode 141)

Enunciado:
Dada a cabeça de uma lista encadeada simples, implemente a função
possui_ciclo(cabeca) que retorna true se existir algum ciclo na lista (isto é,
algum nó pode ser revisitado seguindo os ponteiros next continuamente) e false
caso contrário. Utilize o algoritmo da tartaruga e lebre de Floyd.

Exemplos:
    possui_ciclo(nullptr)                     -> false
    possui_ciclo([1]) sem ciclo               -> false
    possui_ciclo([1] -> volta para 1)         -> true
    possui_ciclo([3, 2, 0, -4] -> volta em 2) -> true

Restrições:
    0 <= número de nós <= 100_000
    -1_000_000_000 <= val <= 1_000_000_000
    Não modifique a lista.
    Modo fundamentos: resolva em O(1) de espaço extra (algoritmo de Floyd), sem
    converter para vetor/array e sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — o ponteiro rápido encontra o lento ou atinge nullptr em tempo
    linear.
    Espaço extra: O(1) — apenas dois ponteiros (lento e rápido).
*/

struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int v, ListNode* proximo = nullptr)
        : val(v), next(proximo) {}
};

bool possui_ciclo(const ListNode* cabeca) {
    const ListNode* lento = cabeca;
    const ListNode* rapido = cabeca;

    while (rapido != nullptr && rapido->next != nullptr) {
        lento = lento->next;
        rapido = rapido->next->next;
        if (lento == rapido) {
            return true;
        }
    }

    return false;
}
