# Módulo 09 — Lista Encadeada (Python)

> **Enigma de Abertura — O enigma dos elos da corrente**
>
> *"O enigma dos elos da corrente: aqui não existem índices — perder a referência do próximo elo antes de reconectá-lo apaga o resto do caminho."*

Em um array, todos os elementos moram lado a lado em gavetas numeradas (`a[0]`, `a[1]`, `a[2]`). Você salta direto para qualquer índice em `O(1)`. Em uma **lista encadeada** (*linked list*), não existe numeração nem blocos contíguos: cada elemento é um **elo** (nó) isolado na memória que guarda seu valor e uma seta apontando para o elo seguinte.

Para chegar ao quinto elo, você precisa caminhar desde o primeiro. Em compensação, reconectar elos (inserir, remover ou inverter a corrente) custa apenas redirecionar ponteiros em `O(1)` — **desde que você nunca solte o próximo elo antes de guardá-lo em uma variável**.

---

## 1. Anatomia de um nó (`ListNode`)

Em Python, representamos um nó de lista simplesmente encadeada com uma classe enxuta:

```python
from __future__ import annotations


class ListNode:
    def __init__(self, val: int = 0, next: ListNode | None = None) -> None:
        self.val = val
        self.next = next
```

Uma corrente `10 -> 20 -> 30 -> None` na memória:

```text
cabeca
  │
  ▼
[10 | •]──►[20 | •]──►[30 | None]
```

Pontos fundamentais:
- Uma **lista vazia** é representada simplesmente por `cabeca = None`.
- O **último nó** (cauda) tem `no.next is None`.
- Copiar uma variável (`atual = cabeca`) **não duplica nós**: apenas cria outra referência apontando para o mesmo elo na memória.
- Nunca acesse `atual.val` ou `atual.next` sem antes garantir que `atual is not None` — caso contrário, Python levanta `AttributeError`.

---

## 2. Percurso seguro de nós e tratamento de `None`

O padrão básico de travessia usa um cursor `atual` começando na cabeça:

```python
def comprimento(cabeca: ListNode | None) -> int:
    total = 0
    atual = cabeca
    while atual is not None:
        total += 1
        atual = atual.next
    return total
```

Regras de segurança:
- Sempre guarde `cabeca` se precisar devolvê-la ao final; mova uma variável separada (`atual`).
- Para parar no **último nó** (e não depois dele), teste `while atual.next is not None:` (garantindo antes que `atual is not None`).
- Sempre verifique com `is None` / `is not None`.

---

## 3. O nó sentinela (`dummy head`)

Um dos maiores geradores de bugs em listas encadeadas é tratar a **cabeça** como caso especial: remover o primeiro nó, inserir antes do primeiro nó ou construir uma nova lista a partir do vazio.

O **nó sentinela** (*dummy node*) resolve isso criando um nó temporário antes da cabeça real:

```python
def remover_valor(cabeca: ListNode | None, alvo: int) -> ListNode | None:
    sentinela = ListNode(0, cabeca)
    atual = sentinela
    while atual.next is not None:
        if atual.next.val == alvo:
            atual.next = atual.next.next
        else:
            atual = atual.next
    return sentinela.next
```

Por que o sentinela é tão limpo?
- Todo nó real — inclusive a cabeça original — passa a ter um **predecessor garantido** (`atual`).
- Se a cabeça for removida, `sentinela.next` automaticamente aponta para o segundo nó (ou `None` se todos foram removidos).
- Repare no `else`: quando removemos `atual.next`, **não** avançamos `atual`, porque o novo `atual.next` ainda precisa ser inspecionado (essencial para alvos consecutivos!).

---

## 4. Inversão de ponteiros *in-place*

Para inverter a corrente sem alocar novos nós (`O(1)` espaço), usamos três ponteiros: `anterior`, `atual` e `proximo`:

```text
Antes do passo:  anterior ◄── ...   atual ──► proximo ──► ...
1. Guarda próximo: proximo = atual.next
2. Vira a seta:    atual.next = anterior
3. Avança par:     anterior = atual; atual = proximo
```

```python
def inverter_lista(cabeca: ListNode | None) -> ListNode | None:
    anterior: ListNode | None = None
    atual = cabeca
    while atual is not None:
        proximo = atual.next
        atual.next = anterior
        anterior = atual
        atual = proximo
    return anterior
```

Observe o enigma em ação: se você fizer `atual.next = anterior` **antes** de salvar `proximo = atual.next`, perde o resto da lista para sempre. Ao final do laço, `atual` é `None` e `anterior` é a **nova cabeça**.

---

## 5. Mesclagem de duas listas ordenadas

Para fundir duas listas encadeadas ordenadas preservando os nós originais, combinamos `sentinela` com um ponteiro `cauda`:

```python
def mesclar(lista1: ListNode | None, lista2: ListNode | None) -> ListNode | None:
    sentinela = ListNode()
    cauda = sentinela
    while lista1 is not None and lista2 is not None:
        if lista1.val <= lista2.val:
            cauda.next = lista1
            lista1 = lista1.next
        else:
            cauda.next = lista2
            lista2 = lista2.next
        cauda = cauda.next
    cauda.next = lista1 if lista1 is not None else lista2
    return sentinela.next
```

O toque final `cauda.next = lista1 if lista1 is not None else lista2` reconecta em `O(1)` toda a sobra já encadeada da lista que não terminou.

---

## 6. Ponteiro lento e rápido (Tartaruga e Lebre)

Dois ponteiros que avançam em velocidades diferentes — `lento` dá 1 passo, `rapido` dá 2 passos — resolvem dois problemas clássicos em `O(n)` tempo e `O(1)` espaço:

### 6.1 Encontrar o nó do meio em uma passagem

```python
def encontrar_meio(cabeca: ListNode | None) -> ListNode | None:
    lento = cabeca
    rapido = cabeca
    while rapido is not None and rapido.next is not None:
        assert lento is not None
        lento = lento.next
        rapido = rapido.next.next
    return lento
```

Quando `rapido` chega ao fim, `lento` percorreu exatamente metade do caminho. Em listas de comprimento par (`1 -> 2 -> 3 -> 4`), retorna o segundo nó do meio (`3`).

### 6.2 Detectar ciclos (Algoritmo de Floyd)

Se houver um ciclo na lista, `rapido` entra no ciclo e alcança `lento` por trás (a distância entre eles diminui 1 passo por iteração):

```python
def possui_ciclo(cabeca: ListNode | None) -> bool:
    lento = cabeca
    rapido = cabeca
    while rapido is not None and rapido.next is not None:
        assert lento is not None
        lento = lento.next
        rapido = rapido.next.next
        if lento is rapido:
            return True
    return False
```

A comparação deve ser por **identidade de nó** (`lento is rapido`), nunca por valor (`lento.val == rapido.val`), pois nós diferentes podem carregar o mesmo número!

---

## 7. Janela de distância fixa entre dois ponteiros

Como remover o n-ésimo nó a partir do fim em **uma única passagem**, sem saber o comprimento previamente?

1. Crie `sentinela = ListNode(0, cabeca)` e coloque `lento = sentinela` e `rapido = sentinela`.
2. Avance `rapido` exatamente `n` passos à frente.
3. Agora avance `lento` e `rapido` juntos (1 passo cada) até `rapido.next is None`.
4. Nesse instante, `lento` está exatamente no **predecessor** do nó a remover: faça `lento.next = lento.next.next`.

Graças ao nó sentinela, remover a cabeça (quando `n` é igual ao comprimento da lista) funciona sem nenhum `if` especial.

---

## 8. Complexidade: lista encadeada vs array contíguo

| Operação | Lista encadeada | Array / `list` em Python |
| --- | --- | --- |
| Acesso por posição `i` | `O(n)` | `O(1)` |
| Inserir / remover no início | `O(1)` | `O(n)` (desloca elementos) |
| Inserir / remover após nó conhecido | `O(1)` | `O(n)` |
| Buscar valor por percurso | `O(n)` | `O(n)` |
| Inverter *in-place* | `O(n)` tempo, `O(1)` espaço | `O(n)` tempo, `O(1)` espaço |
| Detectar ciclo / achar meio | `O(n)` tempo, `O(1)` espaço | `O(1)` para meio (tem `len`) |

---

## 9. Regras do modo `fundamentos` em Python

Neste módulo, o objetivo é dominar a manipulação direta das referências `val` e `next`.

**Permitido e esperado:**
- Manipulação direta dos nós `ListNode` (`no.val`, `no.next`)
- Criação de nó sentinela (`ListNode(0, cabeca)`) e nós novos apenas quando o exercício pedir inserção
- Comparação de identidade de nós com `is` / `is not` e checagem explícita `is None` / `is not None`
- Funções auxiliares pequenas (por exemplo, `_inverter` para reutilizar na verificação de palíndromo)

**Proibido no modo `fundamentos`:**
- **Converter a lista encadeada para `list` (array) como atalho** para inverter, ordenar, mesclar, remover ou checar palíndromo
- Usar `set` para detectar ciclos quando o objetivo é Floyd em `O(1)` de espaço
- Bibliotecas externas fora da biblioteca padrão

---

## 10. Armadilhas clássicas

1. **Perder o resto da corrente:** sobrescrever `atual.next` antes de guardar o próximo elo.
2. **`AttributeError` em `None`:** acessar `rapido.next.next` sem testar `rapido is not None and rapido.next is not None`.
3. **Comparar valores em vez de identidade de nós:** usar `lento == rapido` ou `lento.val == rapido.val` no algoritmo de Floyd — use sempre `lento is rapido`.
4. **Avançar `atual` depois de remover `atual.next`:** pula o nó seguinte e falha quando há dois nós alvo consecutivos.
5. **Esquecer de devolver `sentinela.next`:** devolver `cabeca` antiga ignora remoções ou inserções na primeira posição.
6. **Criar ciclo acidental na inversão:** se esquecer de inicializar `anterior = None`, a cabeça original continua apontando para o segundo nó e forma um ciclo de tamanho 2.

---

## 11. Próximo passo

1. Abra `trilhas/python/exercicios/09_lista_encadeada/exercicio_01.py`.
2. Desenhe os elos no papel antes de mexer em qualquer `.next`.
3. Valide com `.\scripts\beremiz.ps1 run` e avance pelos Bosses LeetCode `#206`, `#21`, `#141` e `#19`.
