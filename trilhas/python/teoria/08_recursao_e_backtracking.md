# Módulo 08 — Recursão e Backtracking (Python)

> **Enigma de Abertura — O enigma dos espelhos que se diminuem**
>
> *"O enigma dos espelhos que se diminuem: todo problema recursivo se sustenta em dois pilares — saber exatamente quando parar e garantir que cada passo encolhe o caminho."*

Imagine dois espelhos frente a frente em um salão antigo. Se os reflexos forem idênticos para sempre, você cai em um túnel infinito que nunca termina. Mas se cada reflexo encolher o problema até chegar a uma peça mínima que você resolve de imediato, o salão inteiro se fecha com precisão matemática.

Em programação, esse raciocínio é a **recursão** — quando uma função resolve um problema delegando versões menores de si mesma — e seu desdobramento mais poderoso para busca combinatória: o **backtracking**, que explora uma árvore de decisões tentando escolhas, recuando quando um ramo termina ou falha e limpando o caminho para a próxima alternativa.

---

## 1. Os dois pilares da recursão e a pilha de chamadas

Toda função recursiva correta depende de exatamente dois pilares:

1. **Caso-base:** a condição de parada em que a resposta é conhecida diretamente, sem novas chamadas recursivas.
2. **Passo recursivo convergente:** a chamada a si mesma com uma entrada **estritamente menor** (mais próxima do caso-base).

```python
def fatorial(n: int) -> int:
    if n <= 1:          # 1. Caso-base
        return 1
    return n * fatorial(n - 1)  # 2. Redução: n -> n - 1
```

### Anatomia da pilha de chamadas (*call stack*)

Cada chamada recursiva abre um novo **frame** na pilha de execução, guardando seus parâmetros e variáveis locais até que a chamada interna retorne:

```text
fatorial(4)
  └─ espera 4 * fatorial(3)
       └─ espera 3 * fatorial(2)
            └─ espera 2 * fatorial(1)
                 └─ caso-base -> retorna 1
            └─ retorna 2 * 1 = 2
       └─ retorna 3 * 2 = 6
  └─ retorna 4 * 6 = 24
```

Pontos essenciais em Python:

- A pilha de chamadas consome memória proporcional à **profundidade máxima** da recursão: `O(profundidade)`.
- Python impõe um teto de profundidade (padrão `1000`, consultável via `sys.getrecursionlimit()`). Se o caso-base falhar ou o problema não encolher, você recebe `RecursionError`.
- Python **não** faz otimização automática de recursão de cauda (*tail call optimization*).

---

## 2. Subproblemas repetidos e memoização

Considere a recorrência de Fibonacci: `F(n) = F(n - 1) + F(n - 2)`. Sem guardar resultados já calculados, a árvore explode em chamadas duplicadas: `F(5)` calcula `F(3)` duas vezes, `F(2)` três vezes, levando a `O(2^n)` tempo.

A solução direta em fundamentos é passar um dicionário de **memoização** que armazena o resultado de cada subproblema na primeira vez em que ele é resolvido:

```python
def fibonacci(n: int) -> int:
    memo: dict[int, int] = {0: 0, 1: 1}

    def calcular(k: int) -> int:
        if k in memo:
            return memo[k]
        memo[k] = calcular(k - 1) + calcular(k - 2)
        return memo[k]

    return calcular(n)
```

Cada `k` entre `0` e `n` é calculado no máximo uma vez: o tempo cai de `O(2^n)` para `O(n)`, com espaço `O(n)` (dicionário + pilha).

---

## 3. Divisão e conquista

Na **divisão e conquista**, o problema é repartido em subproblemas menores e independentes, resolvidos recursivamente e depois combinados.

### 3.1 Exponenciação rápida (`O(log n)`)

Em vez de multiplicar `base` por si mesma `n` vezes (`O(n)`), observamos que `b^n = (b^(n/2))^2` para `n` par e `b^n = b * (b^(n//2))^2` para `n` ímpar:

```python
def potencia_rapida(base: int, expoente: int) -> int:
    if expoente == 0:
        return 1
    metade = potencia_rapida(base, expoente // 2)
    if expoente % 2 == 0:
        return metade * metade
    return metade * metade * base
```

A cada chamada o expoente cai pela metade (`n -> n // 2`). Atenção ao detalhe crítico: **calcule `metade` uma única vez**. Se você escrever `potencia_rapida(base, expoente // 2) * potencia_rapida(base, expoente // 2)`, faz duas chamadas idênticas e volta para `O(n)`!

### 3.2 Merge Sort (`O(n log n)`)

Dividir a lista em duas metades, ordenar cada metade recursivamente e intercalar as duas metades ordenadas em tempo linear:

```python
def intercalar(esquerda: list[int], direita: list[int]) -> list[int]:
    resultado: list[int] = []
    i = 0
    j = 0
    while i < len(esquerda) and j < len(direita):
        if esquerda[i] <= direita[j]:
            resultado.append(esquerda[i])
            i += 1
        else:
            resultado.append(direita[j])
            j += 1
    resultado.extend(esquerda[i:])
    resultado.extend(direita[j:])
    return resultado
```

A profundidade da árvore de divisão é `O(log n)` e o trabalho total em cada nível é `O(n)`, resultando em `O(n log n)` garantido mesmo no pior caso.

---

## 4. Backtracking: escolher, explorar e desfazer

Backtracking constrói soluções candidatas passo a passo em uma **árvore de decisão**. O esqueleto mental tem sempre três movimentos:

1. **Escolher:** adiciona a decisão atual ao estado parcial (`caminho.append(...)`).
2. **Explorar:** chama recursivamente para decidir o próximo passo.
3. **Desfazer:** restaura o estado exatamente como estava antes da escolha (`caminho.pop()`).

### 4.1 Árvore de decisão incluir/excluir (Subconjuntos)

Para cada elemento em `numeros[indice]`, há duas escolhas: **não incluir** ou **incluir**.

```python
def gerar_subconjuntos(numeros: list[int]) -> list[list[int]]:
    resultados: list[list[int]] = []
    caminho: list[int] = []

    def explorar(indice: int) -> None:
        if indice == len(numeros):
            resultados.append(caminho.copy())
            return
        explorar(indice + 1)
        caminho.append(numeros[indice])
        explorar(indice + 1)
        caminho.pop()

    explorar(0)
    return resultados
```

Para `[1, 2]`, a árvore gera `[]`, `[2]`, `[1]`, `[1, 2]` — exatamente `2^n` subconjuntos.

### 4.2 A armadilha clássica da cópia na folha

Em Python, `caminho` é uma **lista mutável** compartilhada por toda a recursão.

```python
# ERRADO: todas as posições de resultados apontam para a MESMA lista!
resultados.append(caminho)

# CORRETO: grava um retrato independente do estado atual
resultados.append(caminho.copy())
```

Se você esquecer `.copy()` (ou `caminho[:]`), todos os `caminho.pop()` ao voltar da recursão esvaziam a lista — e no final `resultados` vira `[[], [], [], []]`.

### 4.3 Permutações com vetor de visitados

Em permutações, a **ordem importa** e cada posição pode escolher qualquer elemento ainda não usado. Mantemos um vetor booleano `usados` sincronizado com `caminho`:

```python
def gerar_permutacoes(numeros: list[int]) -> list[list[int]]:
    resultados: list[list[int]] = []
    caminho: list[int] = []
    usados = [False] * len(numeros)

    def explorar() -> None:
        if len(caminho) == len(numeros):
            resultados.append(caminho.copy())
            return
        for i in range(len(numeros)):
            if usados[i]:
                continue
            usados[i] = True
            caminho.append(numeros[i])
            explorar()
            caminho.pop()
            usados[i] = False

    explorar()
    return resultados
```

Observe a simetria: tudo que foi marcado antes de `explorar()` (`usados[i] = True`, `caminho.append(...)`) é desfeito na ordem inversa logo depois (`caminho.pop()`, `usados[i] = False`).

### 4.4 Combinações, índice inicial e poda (*pruning*)

Quando a ordem **não** importa (`[1, 2]` é a mesma combinação que `[2, 1]`), não precisamos de `usados`: basta passar um parâmetro `inicio` para que o laço só considere elementos a partir daquela posição:

- Se cada elemento pode ser usado **no máximo uma vez**, o próximo nível começa em `i + 1`.
- Se cada elemento pode ser **reutilizado** (como em *Combination Sum*), o próximo nível começa em `i`.

**Poda (*pruning*)** corta ramos inteiros antes de descer quando já sabemos que não podem gerar solução válida:

1. **Poda por soma (com entrada ordenada):** se `candidatos[i] > restante`, nenhum elemento seguinte também caberá — podemos fazer `break` imediatamente.
2. **Poda por contagem:** se faltam `falta` elementos para completar tamanho `k` e só restam menos de `falta` candidatos disponíveis, interrompemos o ramo.
3. **Poda de duplicatas no mesmo nível:** com a lista ordenada, `if i > inicio and ordenados[i] == ordenados[i - 1]: continue` evita gerar subconjuntos ou combinações repetidas sem precisar de `set`.

---

## 5. Complexidade de forma intuitiva

| Padrão | Tempo | Espaço da pilha | Espaço total (com saída) |
| --- | --- | --- | --- |
| Recursão linear (ex.: soma de dígitos, Fibonacci memoizado) | `O(n)` ou `O(log10 n)` | `O(profundidade)` | `O(profundidade)` |
| Exponenciação rápida | `O(log n)` | `O(log n)` | `O(log n)` |
| Merge Sort | `O(n log n)` | `O(log n)` | `O(n)` |
| Subconjuntos (`2^n` folhas) | `O(n * 2^n)` | `O(n)` | `O(n * 2^n)` |
| Permutações (`n!` folhas) | `O(n * n!)` | `O(n)` | `O(n * n!)` |
| Combinações `C(n, k)` | `O(k * C(n, k))` | `O(k)` | `O(k * C(n, k))` |

Por que aparece o fator extra `n` (ou `k`) em subconjuntos, permutações e combinações? Porque em cada folha válida precisamos **copiar** `caminho` (`O(n)` ou `O(k)`) para a lista de resultados.

---

## 6. Regras do modo `fundamentos` em Python

Neste módulo, o objetivo é dominar a mecânica da pilha de chamadas, da árvore de decisão e da poda manualmente.

**Permitido e esperado:**
- Funções recursivas e auxiliares internas (`def explorar(...):`)
- Listas, dicionários (ex.: memoização), tuplas, `sorted()` quando a estratégia de poda ou remoção de duplicatas exigir ordenação prévia
- `caminho.copy()` ou `caminho[:]` para copiar estado na folha
- Type hints completos e retorno sem mutar a lista de entrada recebida

**Proibido no modo `fundamentos` (verificado por lint AST no motor):**
- Geradores prontos de combinatória da biblioteca padrão: `itertools`, `permutations`, `combinations`, `product`
- Bibliotecas externas fora da biblioteca padrão
- Atalhos que escondam o algoritmo central pedido no enunciado (ex.: usar `**` ou `pow()` em exponenciação rápida, ou `.sort()`/`sorted()` quando o exercício pede implementar Merge Sort)

---

## 7. Armadilhas clássicas

1. **Esquecer o caso-base ou não encolher a entrada** — causa `RecursionError`.
2. **Guardar `resultados.append(caminho)` sem copiar** — todas as respostas viram cópias da mesma lista vazia no final.
3. **Esquecer de desfazer o estado na volta** — `caminho.pop()` ou `usados[i] = False` faltando contamina todos os ramos irmãos.
4. **Chamar a recursão duas vezes na divisão e conquista** — recalcular `potencia(b, e // 2)` duas vezes destrói o `O(log n)` e vira `O(n)`.
5. **Confundir `i + 1` com `inicio + 1` em combinações** — passar `inicio + 1` dentro do `for i in range(inicio, n)` gera duplicatas e combinações fora de ordem.
6. **Pular duplicatas com `i > 0` em vez de `i > inicio`** — impede escolher o segundo elemento igual em níveis mais profundos (ex.: `[2, 2]`).
7. **Esquecer casos extremos** — entrada vazia (`[]`), alvo zero, sem solução válida, elemento único e elementos duplicados.

---

## 8. Próximo passo

1. Abra `trilhas/python/exercicios/08_recursao_e_backtracking/exercicio_01.py`.
2. Leia o enunciado, desenhe mentalmente o caso-base e a redução, e implemente a função.
3. Valide com `.\scripts\beremiz.ps1 run` e avance até os Bosses LeetCode `#509`, `#78`, `#46` e `#39`.
