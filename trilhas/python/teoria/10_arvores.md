# Módulo 10 — Árvores (Python)

> **Enigma de Abertura — O enigma das ramificações autossimilares**
>
> *"O enigma das ramificações autossimilares: cada ramo de uma árvore é outra árvore inteira — resolver para um nó e seus dois filhos resolve para a floresta toda."*

No Módulo 09, você trabalhou com listas encadeadas: cada nó aponta para **um** próximo nó, formando uma linha reta. Agora imagine que cada nó pode se bifurcar em **dois** caminhos independentes — esquerda e direita — e que nenhum caminho volta para um nó anterior. Essa estrutura hierárquica, sem ciclos, é uma **árvore binária**.

A mágica das árvores está na **autossimilaridade**: se você destacar o filho esquerdo da raiz, o que resta nas suas mãos não é um pedaço quebrado — é outra árvore binária completa, obedecendo exatamente às mesmas regras. Por isso, algoritmos em árvores tendem a ser surpreendentemente curtos quando você pensa em termos de **caso base (nó nulo ou folha)** e **combinação dos dois subproblemas (esquerda e direita)**.

---

## 1. Anatomia de uma árvore binária (`TreeNode`)

Em Python, representamos um nó de árvore binária com uma classe enxuta:

```python
from __future__ import annotations


class TreeNode:
    def __init__(
        self,
        val: int = 0,
        left: TreeNode | None = None,
        right: TreeNode | None = None,
    ) -> None:
        self.val = val
        self.left = left
        self.right = right
```

Vocabulário essencial que aparece em todo enunciado:

- **Raiz (*root*):** o nó no topo da árvore (único nó sem pai). Uma árvore pode ser **vazia** (`raiz is None`).
- **Filhos (*children*) e Pai (*parent*):** `no.left` e `no.right` são os filhos diretos de `no`.
- **Folha (*leaf*):** um nó que **não tem nenhum filho** (`no.left is None and no.right is None`).
- **Profundidade (*depth*):** distância da raiz até o nó. A raiz tem profundidade 1 (em contagem de nós) ou 0 (em contagem de arestas) — sempre confira a convenção do enunciado.
- **Altura (*height*):** comprimento do maior caminho descendo do nó até uma folha.
- **Árvore degenerada:** cada nó tem no máximo um filho, virando essencialmente uma lista encadeada com altura `O(n)`.

> **Armadilha clássica — Nó nulo NÃO é folha!**
> Se um nó tem `left = TreeNode(2)` e `right = None`, o lado direito é apenas um filho ausente, **não** uma folha. Uma folha só existe quando **ambos** `left is None` e `right is None`.

---

## 2. Percurso em Profundidade (DFS): as três ordens

Na busca em profundidade (*Depth-First Search*), você desce por um ramo até o fim antes de retroceder. Como existem três coisas para fazer em cada nó — visitar o **Nó (`N`)**, explorar a **Esquerda (`E`)** e explorar a **Direita (`D`)** — surgem três ordens clássicas:

| Ordem | Sequência | Quando brilha |
| --- | --- | --- |
| **Pré-ordem (*Preorder*)** | `N → E → D` | Copiar/serializar a árvore, propagar informação **top-down** (ex.: limites BST, soma acumulada) |
| **Em-ordem (*Inorder*)** | `E → N → D` | Em uma BST válida, produz os valores em **ordem estritamente crescente** |
| **Pós-ordem (*Postorder*)** | `E → D → N` | Calcular resultados **bottom-up** a partir dos filhos (altura, diâmetro, deleção segura) |

### 2.1 Versão recursiva (clara e direta)

```python
def percorrer_pre_ordem(raiz: TreeNode | None) -> list[int]:
    saida: list[int] = []

    def visitar(no: TreeNode | None) -> None:
        if no is None:
            return
        saida.append(no.val)      # Pré-ordem: visita antes dos filhos
        visitar(no.left)
        visitar(no.right)

    visitar(raiz)
    return saida
```

Trocar a linha `saida.append(no.val)` para o meio produz **em-ordem**; movê-la para o final produz **pós-ordem**.

### 2.2 Versão iterativa com pilha explícita (em-ordem)

Em árvores muito profundas (como uma árvore degenerada com milhares de nós), a recursão do Python pode atingir o limite da pilha de chamadas (`RecursionError`). A versão iterativa usa uma `list` como pilha explícita:

```python
def em_ordem_iterativo(raiz: TreeNode | None) -> list[int]:
    saida: list[int] = []
    pilha: list[TreeNode] = []
    atual = raiz

    while atual is not None or pilha:
        while atual is not None:
            pilha.append(atual)
            atual = atual.left
        atual = pilha.pop()
        saida.append(atual.val)
        atual = atual.right

    return saida
```

Cada nó entra na pilha exatamente uma vez e sai exatamente uma vez: tempo `O(n)` e espaço `O(h)`, onde `h` é a altura da árvore.

---

## 3. Pensando em árvores: Top-Down vs Bottom-Up

Quase todo problema de árvore binária se encaixa em um de dois fluxos de informação:

### 3.1 Top-Down (informação desce da raiz para as folhas)

Você carrega parâmetros extras na chamada recursiva (como o valor restante da soma do caminho ou os limites `(minimo, maximo)` de uma BST):

```python
def tem_caminho_soma(no: TreeNode | None, restante: int) -> bool:
    if no is None:
        return False
    novo_restante = restante - no.val
    if no.left is None and no.right is None:
        return novo_restante == 0
    return tem_caminho_soma(no.left, novo_restante) or tem_caminho_soma(no.right, novo_restante)
```

Observe como o caso de **folha** (`no.left is None and no.right is None`) é testado separadamente de `no is None`. Se um nó tiver apenas o filho esquerdo e `novo_restante == 0`, o ramo direito retorna `False` — impedindo um falso positivo em nós internos.

### 3.2 Bottom-Up (informação sobe das folhas para a raiz)

Você resolve recursivamente para `no.left` e `no.right`, recebe os resultados e os combina no nó atual. Esse padrão resolve **profundidade máxima**, **inversão**, **diâmetro** e **menor ancestral comum (LCA)** em uma única passada `O(n)`:

```python
def profundidade_maxima(raiz: TreeNode | None) -> int:
    if raiz is None:
        return 0
    return 1 + max(profundidade_maxima(raiz.left), profundidade_maxima(raiz.right))
```

No cálculo de **diâmetro** (maior caminho em arestas entre quaisquer dois nós da árvore), o maior caminho passando por `no` mede `altura(no.left) + altura(no.right)`. Enquanto a função devolve a altura `1 + max(esq, dir)` para o pai, atualiza um acumulador com o melhor diâmetro visto até agora — evitando recalcular alturas repetidamente (que custaria `O(n²)`).

---

## 4. Transformação e comparação estrutural

### 4.1 Inverter árvore binária

Inverter uma árvore significa espelhar todos os seus nós: trocar `left` com `right` em cada subárvore.

```python
def inverter(raiz: TreeNode | None) -> TreeNode | None:
    if raiz is None:
        return None
    raiz.left, raiz.right = inverter(raiz.right), inverter(raiz.left)
    return raiz
```

### 4.2 Comparar duas subárvores em paralelo (igualdade e simetria)

Para checar se uma árvore é **simétrica** (espelho de si mesma), escrevemos uma função auxiliar `espelhadas(a, b)` que caminha simultaneamente nos dois ramos:

- Se ambos são `None` → `True`.
- Se apenas um é `None` ou `a.val != b.val` → `False`.
- Caso contrário, verifique `espelhadas(a.left, b.right)` **e** `espelhadas(a.right, b.left)`.

---

## 5. Percurso por Níveis (BFS com `collections.deque`)

Quando o problema pede resultados **nível por nível** (ou a menor profundidade até uma folha), a busca em largura (*Breadth-First Search*) com fila é o padrão natural.

O segredo que separa um BFS limpo de um BFS bagunçado é **congelar `tamanho_nivel = len(fila)` no início de cada iteração do `while`**:

```python
from collections import deque


def percurso_por_niveis(raiz: TreeNode | None) -> list[list[int]]:
    if raiz is None:
        return []

    niveis: list[list[int]] = []
    fila: deque[TreeNode] = deque([raiz])

    while fila:
        tamanho_nivel = len(fila)
        nivel_atual: list[int] = []
        for _ in range(tamanho_nivel):
            no = fila.popleft()
            nivel_atual.append(no.val)
            if no.left is not None:
                fila.append(no.left)
            if no.right is not None:
                fila.append(no.right)
        niveis.append(nivel_atual)

    return niveis
```

Por que usar `collections.deque`? Porque `deque.popleft()` custa `O(1)`, enquanto `list.pop(0)` desloca toda a lista e degrada para `O(n²)` em árvores largas.

---

## 6. Árvore Binária de Busca (BST) e propagação de limites

Uma **BST** (*Binary Search Tree*) satisfaz uma invariante **global**, não apenas local:

- **Todos** os nós na subárvore esquerda de `no` devem ser **estritamente menores** que `no.val`.
- **Todos** os nós na subárvore direita de `no` devem ser **estritamente maiores** que `no.val`.

Olhe o contraexemplo que derruba quem testa apenas filhos diretos:

```text
      10
     /  \
    5    15
        /  \
       6    20
```

Localmente, `6 < 15` e `20 > 15` parecem corretos — mas `6` está na subárvore direita de `10`, violando a regra da BST!

A solução elegante propaga uma janela aberta `(limite_min, limite_max)` de cima para baixo (usando `None` para representar sem limite, funcionando para qualquer inteiro, inclusive negativos arbitrários):

```python
def validar_intervalo(
    no: TreeNode | None,
    limite_min: int | None,
    limite_max: int | None,
) -> bool:
    if no is None:
        return True
    if limite_min is not None and no.val <= limite_min:
        return False
    if limite_max is not None and no.val >= limite_max:
        return False
    return validar_intervalo(no.left, limite_min, no.val) and validar_intervalo(
        no.right, no.val, limite_max
    )
```

Note os operadores `<=` e `>=`: em BST estrita, **valores duplicados são inválidos**.

---

## 7. Menor Ancestral Comum (LCA)

Dados dois valores distintos `p` e `q` presentes na árvore, o **Menor Ancestral Comum** é o nó mais profundo que tem ambos como descendentes (um nó pode ser ancestral de si mesmo).

Com pensamento bottom-up:
- Se `no is None` ou `no.val == p` ou `no.val == q`, devolva `no`.
- Busque `esq = lca(no.left, p, q)` e `dir = lca(no.right, p, q)`.
- Se `esq` e `dir` forem ambos não nulos, significa que `p` está de um lado e `q` está do outro → `no` é o LCA!
- Caso contrário, devolva o lado que não for `None`.

---

## 8. Complexidade em árvores

Sendo `n` o número de nós, `h` a altura da árvore (`log n` se balanceada, `n` se degenerada) e `w` a largura máxima de um nível (até `n / 2` em árvore completa):

| Operação / Padrão | Tempo | Espaço extra | Observação |
| --- | --- | --- | --- |
| DFS (pré, em, pós-ordem) | `O(n)` | `O(h)` | Pilha de chamadas ou pilha explícita |
| BFS por níveis (`deque`) | `O(n)` | `O(w)` → `O(n)` | Último nível pode conter metade dos nós |
| Altura / Profundidade / Inversão / Simetria | `O(n)` | `O(h)` | Cada nó é visitado uma única vez |
| Diâmetro bottom-up | `O(n)` | `O(h)` | Calcula altura e diâmetro na mesma passagem |
| Diâmetro ingênuo (recalculando altura) | `O(n²)` | `O(h)` | Recalcula subárvores repetidamente |
| Validação de BST com limites | `O(n)` | `O(h)` | Uma visita por nó, com curto-circuito |
| Busca em BST | `O(h)` | `O(1)` iterativo | `O(log n)` balanceada, `O(n)` degenerada |

---

## 9. Armadilhas clássicas (revisão rápida)

1. **Confundir nó nulo com folha:** testar `no is None` para concluir caminho em vez de `no.left is None and no.right is None`.
2. **Validar BST só comparando com filhos diretos:** deixa passar violações em netos e bisnetos; sempre propague `(limite_min, limite_max)`.
3. **Permitir valores duplicados em BST:** esquecer que `no.val <= limite_min` e `no.val >= limite_max` rejeitam igualdade.
4. **Usar `0` ou `-999999` como sentinela de limite:** árvores podem ter valores negativos arbitrários; prefira `int | None`.
5. **Usar `list.pop(0)` no BFS:** transforma um percurso `O(n)` em `O(n²)`; use `collections.deque` com `popleft()`.
6. **Esquecer o caso de árvore vazia (`raiz is None`) e árvore unitária:** todo algoritmo de árvore deve começar checando `raiz is None`.
7. **Recalcular altura a cada nó no diâmetro:** combine os dois valores em uma única passada bottom-up.

---

## 10. Como seu código será avaliado

Ao rodar `.\scripts\beremiz.ps1 run` neste módulo, o motor verifica:

- **Compilação sintática** via `py_compile`.
- **Testes** cobrindo casos comuns e todos os casos extremos obrigatórios: árvore vazia, apenas raiz, árvore totalmente desbalanceada (lista), valores negativos, violação de BST em neto, valores duplicados em BST e nós com apenas um filho.
- **CCN** (complexidade ciclomática) mantida limpa com funções auxiliares bem separadas.
- **Restrições pedagógicas:** apenas biblioteca padrão do Python (sem bibliotecas externas).
- **Escala:** observação empírica do crescimento em árvores grandes balanceadas.
