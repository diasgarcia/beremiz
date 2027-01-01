/*
Exercício 08 — K-ésimo Elo a Partir do Fim

Enunciado:
Dada a cabeça de uma lista encadeada simples e um inteiro k, implemente a
função obter_kesimo_do_fim(cabeca, k) que retorna o ponteiro para o k-ésimo nó
contando a partir do final (k = 1 é o último nó, k = comprimento é a cabeça),
em uma única passagem usando dois ponteiros separados por distância k. Caso a
lista seja vazia, k <= 0 ou k seja maior que o comprimento da lista, retorne
nullptr.

Exemplos:
    obter_kesimo_do_fim(nullptr, 1)              -> nullptr
    obter_kesimo_do_fim([10, 20, 30], 1)         -> nó 30
    obter_kesimo_do_fim([10, 20, 30], 3)         -> nó 10
    obter_kesimo_do_fim([10, 20, 30], 4)         -> nullptr

Restrições:
    0 <= comprimento da lista <= 100_000
    -1_000_000 <= k <= 1_000_000
    Não modifique a lista.
    Modo fundamentos: resolva em uma única passagem com dois ponteiros, sem
    converter para vetor/array e sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n) — uma única passada pela lista.
    Espaço extra: O(1) — apenas dois ponteiros auxiliares.
*/

struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int v, ListNode* proximo = nullptr)
        : val(v), next(proximo) {}
};

const ListNode* obter_kesimo_do_fim(const ListNode* cabeca, int k) {
    if (cabeca == nullptr || k <= 0) {
        return nullptr;
    }

    const ListNode* frente = cabeca;
    for (int i = 0; i < k; ++i) {
        if (frente == nullptr) {
            return nullptr;
        }
        frente = frente->next;
    }

    const ListNode* tras = cabeca;
    while (frente != nullptr) {
        frente = frente->next;
        tras = tras->next;
    }

    return tras;
}
