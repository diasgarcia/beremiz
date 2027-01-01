/*
Exercício 01 — Busca Linear na Corrente

Enunciado:
Dada a cabeça de uma lista encadeada simples de inteiros e um valor alvo,
implemente a função buscar_primeiro_indice(cabeca, alvo) que retorna o índice
baseado em zero da primeira ocorrência do alvo na lista, ou -1 se o valor não
estiver presente (inclusive quando a lista estiver vazia).

Exemplos:
    buscar_primeiro_indice(nullptr, 5)           -> -1
    buscar_primeiro_indice([10], 10)             -> 0
    buscar_primeiro_indice([4, 8, 15, 8], 8)     -> 1
    buscar_primeiro_indice([-3, 0, 7], 7)        -> 2

Restrições:
    0 <= comprimento da lista <= 100_000
    -1_000_000_000 <= val, alvo <= 1_000_000_000
    Não modifique a estrutura nem os valores da lista.
    Modo fundamentos: percorra os ponteiros manualmente sem converter a lista
    para vetor/array e sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — percurso linear até encontrar o alvo ou atingir nullptr.
    Espaço extra: O(1) — apenas ponteiro cursor e contador de índice.
*/

struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int v, ListNode* proximo = nullptr)
        : val(v), next(proximo) {}
};

int buscar_primeiro_indice(const ListNode* cabeca, int alvo) {
    int indice = 0;
    for (const ListNode* atual = cabeca; atual != nullptr; atual = atual->next) {
        if (atual->val == alvo) {
            return indice;
        }
        ++indice;
    }
    return -1;
}
