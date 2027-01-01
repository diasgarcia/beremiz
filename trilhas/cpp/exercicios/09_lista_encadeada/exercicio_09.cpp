/*
Exercício 09 — Remove Nth Node From End of List (LeetCode 19)

Enunciado:
Dada a cabeça de uma lista encadeada simples e um inteiro positivo n, implemente
a função remover_enesimo_do_fim(cabeca, n) que desconecta o n-ésimo nó a partir
do final da lista em uma única passagem e retorna a nova cabeça. Utilize um nó
sentinela (dummy) na stack e dois ponteiros separados por distância fixa n.

Exemplos:
    remover_enesimo_do_fim([1], 1)                 -> []
    remover_enesimo_do_fim([1, 2], 1)              -> [1]
    remover_enesimo_do_fim([1, 2], 2)              -> [2]
    remover_enesimo_do_fim([1, 2, 3, 4, 5], 2)     -> [1, 2, 3, 5]

Restrições:
    1 <= n <= comprimento da lista <= 100_000 (se n <= 0 ou n > tamanho ou
    cabeca == nullptr, retorne cabeca sem alterações).
    Apenas religue os ponteiros dos nós existentes; não aloque (new) nem libere
    (delete) nós, pois a posse da memória pertence ao chamador.
    Modo fundamentos: resolva em uma única passagem, sem converter para
    vetor/array e sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada com janela fixa de dois ponteiros.
    Espaço extra: O(1) — nó sentinela na stack e dois ponteiros auxiliares.
*/

struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int v, ListNode* proximo = nullptr)
        : val(v), next(proximo) {}
};

ListNode* remover_enesimo_do_fim(ListNode* cabeca, int n) {
    if (cabeca == nullptr || n <= 0) {
        return cabeca;
    }

    ListNode dummy(0, cabeca);
    ListNode* frente = &dummy;
    for (int i = 0; i < n; ++i) {
        if (frente->next == nullptr) {
            return cabeca;
        }
        frente = frente->next;
    }

    ListNode* tras = &dummy;
    while (frente->next != nullptr) {
        frente = frente->next;
        tras = tras->next;
    }

    tras->next = tras->next->next;
    return dummy.next;
}
