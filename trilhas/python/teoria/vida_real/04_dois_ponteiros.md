# Vida Real — Módulo 04: Dois Ponteiros (Python)

> **Da coordenação manual de índices às primitivas ordenadas da biblioteca padrão**
>
> Nos fundamentos você dominou ponteiros opostos convergentes, leitura/escrita *in-place*, mesclagem de sequências ordenadas, descarte de duplicados e escolha gulosa. No dia a dia de engenharia em Python, boa parte desses fluxos já existe otimizada em C na biblioteca padrão — mas há casos onde dois ponteiros manuais continuam imbatíveis.

---

## 1. Mapa: Fundamentos → Biblioteca Padrão (Python)

| Padrão que você fez na mão | Recurso idiomático em Python | Observação rápida |
| --- | --- | --- |
| Mesclar duas (ou `k`) listas ordenadas | `heapq.merge(a, b, key=...)` | Iterador preguiçoso e **estável**; funciona com `k` streams |
| Agrupar / deduplicar consecutivos ordenados | `itertools.groupby(dados, key=...)` | Agrupa em `O(n)` sem alocar hash table gigante |
| Compactar / filtrar uma lista *in-place* | `nums[:] = [x for x in nums if cond]` | Atribuição de fatia preserva a mesma referência de lista |
| Buscar complemento em lista ordenada | `bisect.bisect_left` / `bisect_right` | Busca binária em C (`O(log n)` por consulta) |
| Verificar se sequência é palíndroma | `valores == valores[::-1]` | Curto e claro para listas pequenas/médias (aloca `O(n)`) |
| Mesclar e limitar memória em streaming | `heapq.merge` + `itertools.islice` | Consome apenas o necessário sem materializar tudo |

---

## 2. Recursos essenciais com exemplos curtos

### 2.1 `heapq.merge` — merge estável de 2 ou mais fontes ordenadas

Em pipelines de logs, telemetria ou séries temporais, os arquivos já chegam ordenados por timestamp. `heapq.merge` faz a mesclagem mantendo a ordem entre fontes empatadas (estabilidade) e produz um **iterador** (sem copiar tudo de uma vez):

```python
import heapq

logs_a = [(100, "auth:ok"), (120, "db:query")]
logs_b = [(100, "api:req"), (110, "cache:hit")]

mesclados = list(heapq.merge(logs_a, logs_b, key=lambda item: item[0]))
# [(100, 'auth:ok'), (100, 'api:req'), (110, 'cache:hit'), (120, 'db:query')]
```

### 2.2 `itertools.groupby` — deduplicação e agregação em ETL ordenado

Quando o fluxo já está ordenado pela chave (ex.: exportação de banco com `ORDER BY` ou saída de um `heapq.merge`), `groupby` agrupa chaves adjacentes em uma única passada com memória `O(1)` por grupo:

```python
from itertools import groupby

registros = [("cpu", 10), ("cpu", 15), ("mem", 40), ("mem", 20)]

consolidados = [
    (chave, sum(valor for _, valor in grupo))
    for chave, grupo in groupby(registros, key=lambda item: item[0])
]
# [('cpu', 25), ('mem', 60)]
```

### 2.3 Atribuição de fatia (`nums[:] = ...`) — atualização *in-place* idiomática

Quando outro trecho de código segura uma referência à lista `nums` e espera mutação *in-place*, `nums = [...]` apenas reatribui o nome local (não altera quem chamou). Já `nums[:] = [...]` substitui o conteúdo dentro do mesmo objeto lista:

```python
def remover_vazios_in_place(itens: list[str]) -> None:
    itens[:] = [item for item in itens if item != ""]
```

Note o compromisso: é extremamente legível e rápido em CPython, mas aloca uma lista temporária `O(n)` antes de substituir os ponteiros internos. Quando espaço extra `O(1)` for requisito rígido, mantenha o padrão lento/rápido manual.

### 2.4 `bisect` — busca binária pronta sobre sequências ordenadas

O módulo `bisect` localiza pontos de inserção em sequências ordenadas em `O(log n)`:

- `bisect_left(a, x)`: primeiro índice `i` onde `a[i] >= x`.
- `bisect_right(a, x)`: primeiro índice `i` onde `a[i] > x` (logo `i - 1` é o maior elemento `<= x`, quando `i > 0`).

```python
from bisect import bisect_right

vendas = [10, 25, 40, 60]
folga = 45
idx = bisect_right(vendas, folga) - 1  # 2 -> vendas[2] == 40
```

---

## 3. Custo real (`Big-O`) por baixo dos panos

| Operação | Tempo | Espaço extra | Por quê? |
| --- | --- | --- | --- |
| `heapq.merge(a, b)` | `O(n + m)` | `O(1)` (iterador) | Para `k` iteráveis, `O((n + m) log k)` com heap de tamanho `k` |
| `list(heapq.merge(a, b))` | `O(n + m)` | `O(n + m)` | Materializa o resultado em uma nova lista |
| `itertools.groupby(seq, key=...)` | `O(n)` | `O(1)` | Só agrupa elementos **consecutivos** iguais |
| `nums[:] = [x for x in nums if ...]` | `O(n)` | `O(n)` | Constrói lista temporária e substitui o buffer interno |
| `bisect_left` / `bisect_right` | `O(log n)` | `O(1)` | Busca binária implementada em C |
| `bisect.insort(lista, x)` | `O(n)` | `O(1)` | Encontra em `O(log n)`, mas deslocar elementos da `list` custa `O(n)` |
| `valores == valores[::-1]` | `O(n)` | `O(n)` | Fatia `[::-1]` cria uma cópia invertida inteira |

---

## 4. Armadilhas clássicas da biblioteca padrão

1. **`itertools.groupby` exige entrada previamente agrupada/ordenada:** se a entrada for `[("a", 1), ("b", 2), ("a", 3)]`, `groupby` produz **três** grupos (`"a"`, `"b"`, `"a"`), não dois.
2. **O iterador de cada grupo do `groupby` expira ao avançar o laço:** se você guardar o iterador `grupo` em vez de consumi-lo (com `list(grupo)` ou `sum(...)`), ele ficará vazio na próxima iteração.
3. **`heapq.merge` NÃO ordena entradas desordenadas:** se `a` ou `b` não estiverem ordenadas pela mesma `key`, a saída também sairá desordenada sem levantar erro.
4. **Esquecer `[:]` ao mutar *in-place*:** escrever `nums = [x for x in nums if x != 0]` não altera a lista do chamador; precisa ser `nums[:] = ...`.
5. **Confundir `bisect_left` com `bisect_right` em duplicados:** para achar o maior valor `<= alvo`, use `bisect_right(seq, alvo) - 1` e sempre verifique se o índice resultante é `>= 0`.

---

## 5. Quando manter dois ponteiros manuais na Vida Real?

- **Memória estritamente `O(1)` em vetores enormes:** `nums[:] = [...]` e `valores[::-1]` dobram temporariamente o uso de memória; o padrão de leitura/escrita ou `esq`/`dir` manual não aloca nada.
- **Emparelhamento em duas listas ordenadas de tamanhos parecidos:** dois ponteiros rodam em `O(n + m)`, vencendo `O(n log m)` do `bisect` quando `n` e `m` crescem juntos (embora `bisect` seja excelente quando `n << m`).
- **Problemas de escolha gulosa nas extremidades ou k-Sum:** não existe função pronta na stdlib que substitua a lógica de descarte seguro de `Container With Most Water` ou `3Sum`.
