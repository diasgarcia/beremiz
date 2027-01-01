# Módulo 09 — Lista Encadeada (C++20)

> **Enigma de Abertura**
> *O enigma dos elos da corrente: aqui não existem índices — perder a referência do próximo elo antes de reconectá-lo apaga o resto do caminho.*

---

## 1. A ideia central

Ao contrário de `std::vector`, onde todos os elementos moram lado a lado na memória e você salta para `v[i]` em O(1), uma **lista encadeada simples** (*singly linked list*) guarda cada elemento em um **nó** espalhado na memória, conectado ao próximo por um ponteiro:

```cpp
struct ListNode {
    int val;
    ListNode* next;

    explicit ListNode(int v, ListNode* proximo = nullptr)
        : val(v), next(proximo) {}
};
```

```text
cabeca
  |
  v
[10 | *] ---> [20 | *] ---> [30 | nullptr]
```

Consequências diretas dessa estrutura:
- **Sem acesso aleatório:** chegar ao índice `k` exige caminhar `k` elos — **O(k)**.
- **Inserção e remoção locais em O(1):** se você já tem o ponteiro para o nó **anterior**, basta religar um ou dois ponteiros, sem deslocar nenhum elemento.
- **`nullptr` marca o fim:** antes de ler `no->val` ou `no->next`, verifique sempre se `no != nullptr`. Desreferenciar ponteiro nulo em C++ é comportamento indefinido (*Undefined Behavior* / *segmentation fault*).

---

## 2. Percurso seguro e o papel do nó sentinela (`dummy`)

Percorrer uma lista é um laço `while`:

```cpp
for (const ListNode* atual = cabeca; atual != nullptr; atual = atual->next) {
    // processa atual->val
}
```

### O nó sentinela (`dummy`) na stack — idiomático em C++

Quando uma operação pode **alterar ou remover a cabeça** da lista (remover ocorrências, inserir ordenado, mesclar duas listas, remover o n-ésimo do fim), tratar a cabeça separadamente gera código cheio de `if (cabeca == ...)`.

Em C++, você cria o nó sentinela **diretamente na stack** — sem `new`, sem `delete`, sem vazamento de memória:

```cpp
ListNode dummy(0, cabeca);
ListNode* anterior = &dummy;

while (anterior->next != nullptr) {
    if (deve_remover(anterior->next)) {
        anterior->next = anterior->next->next;
    } else {
        anterior = anterior->next;
    }
}

return dummy.next;
```

Ao final da função, `dummy` é destruído automaticamente ao sair do escopo e `dummy.next` devolve a nova cabeça (mesmo que a lista tenha ficado vazia!).

---

## 3. Os quatro padrões fundamentais do módulo

### 3.1 Inversão in-place (`anterior`, `atual`, `proximo`)
Para inverter uma lista em **O(n)** tempo e **O(1)** espaço extra, mantenha três ponteiros:

```cpp
ListNode* anterior = nullptr;
ListNode* atual = cabeca;

while (atual != nullptr) {
    ListNode* proximo = atual->next;  // 1. salva o resto da corrente
    atual->next = anterior;           // 2. inverte o elo
    anterior = atual;                 // 3. avança anterior
    atual = proximo;                  // 4. avança atual
}
return anterior;
```

A ordem dos passos 1 e 2 é sagrada: se você inverter `atual->next` antes de salvar `proximo`, perde o restante da lista.

### 3.2 Mesclagem de duas listas ordenadas
Com um `ListNode dummy(0)` e um ponteiro `cauda = &dummy`, compare `l1->val` e `l2->val` enquanto ambas não forem nulas, conectando o menor em `cauda->next` e avançando ambos. Ao sair do laço, basta ligar o resto não nulo diretamente:

```cpp
cauda->next = (l1 != nullptr) ? l1 : l2;
```

Não é necessário um segundo laço: a cauda restante já está encadeada!

### 3.3 Ponteiro lento e rápido (Tartaruga e Lebre de Floyd)
Dois ponteiros partem de `cabeca`:
- `lento` avança **1 passo** (`lento = lento->next`);
- `rapido` avança **2 passos** (`rapido = rapido->next->next`).

Condição segura do laço:

```cpp
while (rapido != nullptr && rapido->next != nullptr) {
    lento = lento->next;
    rapido = rapido->next->next;
}
```

Dois usos clássicos:
1. **Encontrar o meio da lista:** quando `rapido` chega ao fim, `lento` está exatamente no meio (em tamanho par, no segundo nó central).
2. **Detectar ciclo (Floyd):** se existe ciclo, `rapido` nunca atinge `nullptr` e inevitavelmente alcança `lento` (`lento == rapido`) dentro do ciclo em tempo **O(n)** e espaço **O(1)**.

### 3.4 Janela fixa de distância `n` entre dois ponteiros
Para localizar ou remover o `n`-ésimo nó a partir do fim em **uma única passada**:
1. Comece com `frente = &dummy` e `tras = &dummy`.
2. Avance `frente` exatamente `n` passos à frente.
3. Avance ambos juntos até `frente->next == nullptr`.
4. Nesse instante, `tras` está exatamente no nó **anterior** ao alvo (`tras->next`).

---

## 4. Casos extremos obrigatórios do módulo

Teste mentalmente todo algoritmo de lista nestes cenários:
- **Lista vazia (`nullptr`)** — nunca desreferencie `cabeca->next` sem checar `cabeca != nullptr`.
- **Único nó** — `cabeca->next == nullptr`.
- **Dois nós** — testa fronteiras de inversão, meio par e janela fixa.
- **Remoção/inserção na cabeça** — onde a falta de `dummy` costuma falhar.
- **Remoção/inserção na cauda** — garantir que o novo último nó aponte para `nullptr`.
- **Comprimento par e ímpar** — especial atenção no ponteiro lento/rápido.
- **Com ciclo e sem ciclo** — inclusive ciclo de 1 nó apontando para si mesmo.

---

## 5. Complexidade esperada

| Operação | Tempo | Espaço extra |
| --- | --- | --- |
| Percorrer / buscar valor | O(n) | O(1) |
| Inserir / remover dado o nó anterior | O(1) | O(1) |
| Inverter lista in-place | O(n) | O(1) |
| Mesclar duas listas ordenadas | O(n + m) | O(1) |
| Meio da lista / detecção de ciclo (Floyd) | O(n) | O(1) |
| Remover n-ésimo do fim (janela fixa) | O(n) | O(1) |

---

## 6. Armadilhas comuns em C++

1. **Desreferenciar ponteiro nulo:** escrever `rapido->next->next` sem verificar `rapido != nullptr && rapido->next != nullptr`.
2. **Alocar `new ListNode(0)` para o sentinela e esquecer `delete`:** use sempre `ListNode dummy(0, cabeca);` na stack.
3. **Converter a lista para `std::vector`:** viola a restrição do modo fundamentos e gasta O(n) de espaço extra desnecessariamente.
4. **Esquecer de salvar `proximo` antes de alterar `atual->next`:** quebra a corrente.
5. **Criar ciclos acidentais:** ao mover um nó existente para outro lugar, garanta que `next` seja atualizado corretamente.

---

## 7. Mapa do módulo

**Competências (6):** percurso de nós e nulo · nó sentinela (`dummy`) · inversão in-place · mesclagem de listas ordenadas · ponteiro lento e rápido (Floyd) · janela fixa entre dois ponteiros.

**Bosses LeetCode:**
- #206 — Reverse Linked List (Easy)
- #21 — Merge Two Sorted Lists (Easy)
- #141 — Linked List Cycle (Easy)
- #19 — Remove Nth Node From End of List (Medium)

**Etapa opcional pós-módulo:** Vida Real — `std::list`, `splice` em O(1), cache LRU e comparação de localidade de cache com `std::vector` e `std::deque`.
