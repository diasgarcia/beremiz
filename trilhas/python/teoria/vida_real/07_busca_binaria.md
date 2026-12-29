# Vida Real — Módulo 07: Busca Binária (Python)

> **De `esq` e `dir` manuais ao módulo `bisect` da biblioteca padrão**
>
> Nos fundamentos você escreveu na mão busca exata, *lower bound*, *upper bound*, mapeamento 2D, array rotacionado e busca no espaço de respostas. Agora que os invariantes estão sólidos e você sabe exatamente quando uma fronteira desloca para `meio + 1` ou `meio`, o módulo `bisect` está liberado para entregar código conciso, testado em C e livre de *off-by-one* em produção.

---

## 1. Mapa: Fundamentos → Biblioteca Padrão (`bisect`)

| Padrão que você implementou na mão | Recurso idiomático em Python (`bisect`) | O que retorna |
| --- | --- | --- |
| *Lower bound* (primeiro `x >= alvo`) | `bisect.bisect_left(seq, alvo)` | Índice de `0` a `len(seq)` |
| *Upper bound* (primeiro `x > alvo`) | `bisect.bisect_right(seq, alvo)` (ou `bisect.bisect`) | Índice de `0` a `len(seq)` |
| Inserir mantendo a lista ordenada | `bisect.insort_left(seq, item)` / `insort_right` | Insere *in-place* |
| Buscar em objetos/tuplas por campo | `bisect_left(seq, alvo, key=lambda x: x[0])` | Suportado em Python 3.10+ |
| Buscar apenas em uma subfaixa `[lo, hi)` | `bisect_left(seq, alvo, lo=..., hi=...)` | Evita fatiar e copiar a lista |

---

## 2. Receitas idiomáticas com `bisect`

### 2.1 Busca exata com `bisect_left`

`bisect_left` sempre devolve o ponto de inserção; para confirmar se o elemento realmente está lá, verifique **limites** e **igualdade**:

```python
from bisect import bisect_left

def buscar_indice(nums: list[int], alvo: int) -> int:
    idx = bisect_left(nums, alvo)
    if idx < len(nums) and nums[idx] == alvo:
        return idx
    return -1
```

### 2.2 Tabelas de faixas (impostos, fretes, notas) com `bisect_right`

Este é o exemplo clássico da documentação oficial do Python. Se os limites superiores/inferiores de faixas estão ordenados em `limites`, `bisect_right(limites, valor)` devolve diretamente o índice da faixa correspondente:

```python
from bisect import bisect_right

limites = [1000, 2500, 5000]       # 4 faixas: <1000, 1000..2499, 2500..4999, >=5000
aliquotas = [0, 10, 20, 30]

faixa = bisect_right(limites, 2500)  # 2 -> aliquota 20%
```

### 2.3 O parâmetro `key=` (Python 3.10+) em logs e registros ordenados

Antes do Python 3.10 era preciso manter uma lista paralela de chaves. Hoje você passa `key=` diretamente para buscar em listas de tuplas, dataclasses ou até funções de predicado monotônico (como um *git bisect*):

```python
from bisect import bisect_left, bisect_right

logs = [(100, "boot"), (120, "auth"), (120, "query"), (150, "timeout")]

inicio = bisect_left(logs, 120, key=lambda item: item[0])   # 1
fim = bisect_right(logs, 120, key=lambda item: item[0])     # 3
eventos_120 = [msg for _, msg in logs[inicio:fim]]          # ["auth", "query"]
```

E para *git bisect* sobre um predicado monotônico `esta_quebrado(commit) -> bool` (onde `False < True`):

```python
idx = bisect_left(commits, True, key=esta_quebrado)
```

`bisect_left` avalia `esta_quebrado` apenas `O(log n)` vezes — nunca percorre todos os commits!

---

## 3. Tabela Big-O real do módulo `bisect`

| Operação | Tempo | Espaço extra | Por quê? |
| --- | --- | --- | --- |
| `bisect_left` / `bisect_right` | `O(log n)` | `O(1)` | Busca binária em C sobre sequência indexável |
| `bisect_left(..., key=fn)` | `O(log n)` chamadas a `fn` | `O(1)` | Avalia `fn` apenas nos pontos sondados |
| `bisect_left(..., lo=a, hi=b)` | `O(log(b - a))` | `O(1)` | Restringe o intervalo sem copiar fatia `seq[a:b]` |
| `insort_left` / `insort_right` | **`O(n)`** | `O(1)` | Acha o índice em `O(log n)`, mas `list.insert` desloca elementos em `O(n)`! |
| Fatia `seq[inicio:fim]` após `bisect` | `O(log n + k)` | `O(k)` | `k` é a quantidade de itens no intervalo encontrado |

---

## 4. Armadilhas clássicas em produção

1. **Achar que `bisect.insort` é `O(log n)`:** localizar a posição é `O(log n)`, mas inserir no meio de uma `list` Python desloca todos os elementos à direita em `O(n)`. Fazer `n` chamadas de `insort` gera **`O(n²)`**! Para muitas inserções seguidas de leituras, prefira `append` + `sort()` no final (`O(n log n)`) ou uma estrutura balanceada/heap.
2. **Esquecer de verificar `idx < len(seq)` após `bisect_left`:** quando `alvo` é maior que todos os elementos, `bisect_left` devolve `len(seq)`, e indexar `seq[idx]` levanta `IndexError`.
3. **Passar uma lista não ordenada para `bisect`:** o módulo **não** verifica se a lista está ordenada; ele simplesmente retorna um índice sem sentido.
4. **Fazer fatiamento `bisect_left(seq[lo:hi], alvo)` em vez de usar `lo=` e `hi=`:** fatiar copia `hi - lo` elementos em `O(n)`, destruindo o ganho do `O(log n)`!
5. **Usar `key=` pesado quando o mesmo `bisect` é chamado milhões de vezes sobre os mesmos dados:** se `key(item)` faz parsing ou acesso custoso, pré-extrair uma lista de chaves uma vez pode ser muito mais rápido.
6. **Não reconhecer quando a busca binária ainda precisa ser manual:** `bisect` exige uma sequência indexável; em arrays rotacionados, matrizes 2D virtuais ou espaços de resposta gigantes (`10¹⁸`), escrever o laço `esq`/`dir` manualmente continua sendo a ferramenta certa.
