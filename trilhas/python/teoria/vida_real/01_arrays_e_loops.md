# Vida Real — Módulo 01: Arrays e Loops (Python)

> **Da oficina manual à caixa de ferramentas da biblioteca padrão**
>
> Nos fundamentos você construiu cada padrão na mão — acumulação, contagem, extremos, busca, vizinhos, prefix sum e matrizes 2D — para enxergar exatamente quantas passadas e quanta memória cada operação custa. Agora que o algoritmo não é mais caixa-preta, as proibições da biblioteca padrão estão liberadas.

Este guia reúne os recursos idiomáticos do **Python** que substituem laços manuais no dia a dia de engenharia, quanto cada um custa em Big-O e onde estão as armadilhas clássicas.

---

## 1. Mapa: Fundamentos → Biblioteca Padrão (Python)

| Padrão que você fez na mão | Recurso idiomático em Python | Observação rápida |
| --- | --- | --- |
| Acumular soma | `sum(valores)` ou `sum(x for x in valores if cond)` | Aceita generator sem criar lista intermediária |
| Acumular produto | `math.prod(valores)` | Retorna `1` para lista vazia (elemento neutro) |
| Contar com condição | `sum(1 for x in valores if cond)` | Não aloca lista; bem idiomático em Python |
| Maior e menor valor | `max(valores, default=0)` / `min(valores, default=0)` | Aceita `key=` e `default=` para lista vazia |
| Existência / verificação global | `x in valores`, `any(...)`, `all(...)` | `any`/`all` têm curto-circuito (*early return*) |
| Percorrer índice + valor | `enumerate(valores)` | Evita `range(len(valores))` quando só lê |
| Percorrer duas listas juntas | `zip(a, b, strict=True)` | `strict=True` protege contra tamanhos diferentes |
| Comparar vizinhos `(a[i], a[i+1])` | `itertools.pairwise(valores)` | Elimina *off-by-one* em Python 3.10+ |
| Construir nova lista filtrada/transformada | `[expr for x in valores if cond]` | Mais legível que `map`/`filter` em Python |
| Inverter sem mutar a entrada | `list(reversed(valores))` ou `valores[::-1]` | `reversed()` sozinho é iterador `O(1)` |
| Soma prefixa (Running Sum) | `list(itertools.accumulate(valores))` | Aceita `initial=0` e função customizada |
| Percorrer matriz 2D (linhas/colunas) | `max(sum(linha) for linha in matriz)` | Com `zip(*matriz)` você transpõe colunas |

---

## 2. Comandos essenciais com exemplos curtos

### 2.1 `sum`, `math.prod` e generator expressions

Em vez de construir uma lista temporária só para somar, passe um **generator** (`(...)` em vez de `[...]`) direto para `sum`:

```python
import math

temperaturas = [18, 25, 31, 22, 35]

total = sum(temperaturas)                          # 131
acima_de_30 = sum(1 for t in temperaturas if t > 30)  # 2 (sem criar lista extra)
soma_pares = sum(t for t in temperaturas if t % 2 == 0)  # 40
produto = math.prod([2, 3, 4])                     # 24
```

### 2.2 `min` e `max` com `default=` e `key=`

```python
leituras: list[int] = []
pico = max(leituras, default=0)  # 0 (sem levantar ValueError!)

tarefas = [("deploy", 12), ("build", 4), ("testes", 25)]
mais_lenta = max(tarefas, key=lambda item: item[1])  # ("testes", 25)
```

### 2.3 `any` e `all` (busca com curto-circuito)

Assim como o `early return` que você escreveu na mão, `any` para no primeiro `True` e `all` para no primeiro `False`:

```python
codigos_http = [200, 201, 503, 200]

tem_erro_servidor = any(c >= 500 for c in codigos_http)  # True (para no 503)
todos_sucesso = all(200 <= c < 300 for c in codigos_http)  # False (para no 503)
```

### 2.4 `enumerate`, `zip` e `itertools.pairwise`

```python
from itertools import pairwise

# Índice e valor sem precisar de range(len(...))
for indice, nome in enumerate(["ana", "bruno", "carla"]):
    ...

# Duas listas em paralelo (strict=True evita truncamento silencioso)
sensores = [10, 22, 15]
tetos = [12, 20, 15]
alertas = sum(1 for s, t in zip(sensores, tetos, strict=True) if s > t)  # 1

# Pares de vizinhos consecutivos sem risco de IndexError
altitudes = [100, 120, 115, 130]
subidas = sum(1 for anterior, atual in pairwise(altitudes) if atual > anterior)  # 2
```

### 2.5 List comprehension, `reversed` e `itertools.accumulate`

```python
from itertools import accumulate

valores = [3, -1, 4, -2, 5]

positivos_dobrados = [v * 2 for v in valores if v > 0]  # [6, 8, 10]
invertida = list(reversed(valores))                      # [5, -2, 4, -1, 3]
acumulado = list(accumulate(valores))                    # [3, 2, 6, 4, 9]
```

### 2.6 `abs()` e valores numéricos

Quando precisar de magnitude (distância ou valor sem sinal), use `abs(x)` em vez de `if x < 0: x = -x`.

---

## 3. Custo real (`Big-O`) por baixo dos panos

Usar um método pronto em 1 linha **não muda magicamente a complexidade** — ele continua executando o algoritmo por baixo (em C, no CPython, mais rápido na constante, mas com a mesma ordem assintótica):

| Operação | Tempo | Espaço extra | Por quê? |
| --- | --- | --- | --- |
| `sum(a)`, `min(a)`, `max(a)` | `O(n)` | `O(1)` | Percorre todos os elementos uma vez |
| `sum(x for x in a if ...)` | `O(n)` | `O(1)` | Generator avalia um item por vez |
| `sum([x for x in a if ...])` | `O(n)` | `O(n)` | Os colchetes criam uma lista intermediária |
| `x in lista`, `lista.index(x)` | `O(n)` | `O(1)` | Busca linear (diferente de `set`/`dict`, que são `O(1)`) |
| `any(...)` / `all(...)` | `O(n)` pior caso | `O(1)` | Para assim que decide o resultado |
| `reversed(lista)` | `O(1)` | `O(1)` | Devolve iterador sem copiar a lista |
| `lista[::-1]` / `list(reversed(lista))` | `O(n)` | `O(n)` | Aloca uma nova lista invertida |
| `zip(a, b)` / `pairwise(a)` | `O(1)` para criar, `O(n)` ao iterar | `O(1)` | Iteradores preguiçosos (*lazy*) |
| `list(accumulate(a))` | `O(n)` | `O(n)` | Uma passada gerando a lista de prefixos |
| `len(lista)` | `O(1)` | `O(1)` | O tamanho fica armazenado no cabeçalho da lista |

---

## 4. Armadilhas clássicas da biblioteca padrão

1. **`min([])` e `max([])` levantam `ValueError`:** sempre passe `default=...` (ou trate lista vazia antes) quando a entrada puder vir vazia.
2. **`zip(a, b)` sem `strict=True` corta silenciosamente a lista maior:** se as duas listas deveriam ter o mesmo tamanho, prefira `zip(a, b, strict=True)` (Python 3.10+).
3. **`list.reverse()` e `list.sort()` mutam no lugar e retornam `None`:** quando precisar preservar a entrada, use `reversed(lista)` ou `sorted(lista)`.
4. **Chamar `sum`/`min`/`max` dentro de um laço pode virar `O(n²)`:** escrever `for i in range(len(a)): sum(a[:i])` parece curto, mas esconde um laço aninhado — por isso o motor mantém o observador de escala ligado mesmo no modo `vida_real`.
5. **List comprehension desnecessária dentro de `sum`/`any`/`all`:** prefira `sum(x for x in a if x > 0)` (generator, `O(1)` espaço) em vez de `sum([x for x in a if x > 0])` (aloca lista `O(n)` só para descartar logo em seguida).

---

## 5. Quando ainda vale escrever um `for` manual na Vida Real?

Código idiomático **não** significa espremer tudo em uma linha ilegível. Um laço `for` explícito continua sendo a melhor escolha quando:

- Você precisa calcular **várias métricas diferentes ao mesmo tempo** em listas muito grandes e quer evitar 3 ou 4 passadas separadas — ou quando um único `for` fica mais claro e fácil de manter do que vários geradores encadeados.
- A lógica tem **estado mutável entre passos** (como resetar contadores em sequências consecutivas ou controle complexo de índice).
- O ganho de clareza para quem lê o código amanhã supera economizar duas linhas.
