# Vida Real — Módulo 09: Lista Encadeada (Python)

> **Dos ponteiros manuais às estruturas encadeadas em C da biblioteca padrão**
>
> Nos fundamentos você manipulou `ListNode` na mão para dominar sentinelas, inversão *in-place*, mesclagem, Floyd e janela de dois ponteiros. Em sistemas Python de produção, raramente escrevemos classes de nó manualmente — em vez disso, combinamos `collections.OrderedDict`, `collections.deque` e `functools.lru_cache`, todos implementados em C sobre estruturas encadeadas otimizadas.

---

## 1. Mapa: Fundamentos → Biblioteca Padrão (Python)

| Padrão que você fez na mão | Recurso idiomático em Python | Estrutura por baixo dos panos |
| --- | --- | --- |
| Mapa + lista duplamente encadeada (LRU Cache) | `collections.OrderedDict` (`move_to_end`, `popitem(last=False)`) | Tabela hash + lista duplamente encadeada em C |
| Cache LRU pronto para funções puras | `@functools.lru_cache(maxsize=...)` | Dicionário + lista duplamente encadeada circular em C |
| Inserção/remoção `O(1)` nas duas pontas | `collections.deque` (`appendleft`, `popleft`, `append`, `pop`) | Lista duplamente encadeada de blocos fixos (64 itens) em C |
| Lista circular / playlist rotativa | `collections.deque.rotate(k)` | Move elos nas extremidades sem copiar o buffer inteiro |

---

## 2. Ferramentas essenciais da biblioteca padrão

### 2.1 `collections.OrderedDict` para LRU Cache em `O(1)`

Embora o `dict` padrão preserve ordem de inserção desde Python 3.7, `OrderedDict` oferece duas operações essenciais de lista duplamente encadeada em `O(1)`:

- `cache.move_to_end(chave)` — move um item já existente para o fim (mais recentemente usado) sem realocar.
- `cache.popitem(last=False)` — remove e devolve o primeiro item (menos recentemente usado) em `O(1)`.

```python
from collections import OrderedDict

cache: OrderedDict[str, int] = OrderedDict()
cache["a"] = 1
cache["b"] = 2
cache.move_to_end("a")        # ordem agora: "b", "a"
mais_antigo = cache.popitem(last=False)  # ("b", 2)
```

### 2.2 `collections.deque` e `rotate()`

`deque` (*double-ended queue*) permite operações `O(1)` tanto no início quanto no fim, além de `rotate(k)` para modelar filas circulares e playlists:

```python
from collections import deque

playlist = deque(["Faixa A", "Faixa B", "Faixa C"])
playlist.rotate(-1)  # avança: ["Faixa B", "Faixa C", "Faixa A"]
playlist.rotate(1)   # volta:  ["Faixa A", "Faixa B", "Faixa C"]
removida = playlist.popleft()  # remove faixa atual em O(1)
```

Convenção de sinal em `rotate(k)`:
- `rotate(1)` move o **último** elemento para o início (gira para a direita — útil para "anterior").
- `rotate(-1)` move o **primeiro** elemento para o fim (gira para a esquerda — útil para "próximo").

### 2.3 `@functools.lru_cache`

Quando o objetivo é apenas cachear o retorno de uma função pura por argumentos *hashable*, a biblioteca padrão já entrega um LRU completo em C:

```python
from functools import lru_cache


@lru_cache(maxsize=256)
def consultar_tarifa(origem: str, destino: str) -> int:
    ...
```

Você inspeciona desempenho com `consultar_tarifa.cache_info()` (`hits`, `misses`, `currsize`, `maxsize`) e limpa com `consultar_tarifa.cache_clear()`.

---

## 3. Lista encadeada vs Array contíguo (`list`) em Python

| Operação | `list` (array contíguo) | `collections.deque` | `OrderedDict` | `ListNode` manual em Python |
| --- | --- | --- | --- | --- |
| Acesso aleatório `seq[i]` | `O(1)` | `O(n)` (caminha blocos) | N/A (busca por chave `O(1)`) | `O(n)` |
| Inserir/remover no fim | `O(1)` amortizado | `O(1)` | `O(1)` | `O(1)` com ponteiro de cauda |
| Inserir/remover no início | **`O(n)`** (desloca tudo) | **`O(1)`** | **`O(1)`** (`popitem(last=False)`) | `O(1)` |
| Mover nó conhecido ao fim | `O(n)` | `O(n)` | **`O(1)`** (`move_to_end`) | `O(1)` (duplamente encadeada) |
| Localidade de cache CPU | Excelente (contíguo) | Muito boa (blocos de 64) | Moderada | Baixa (cada nó é um objeto no heap) |
| Memória por elemento | ~8 bytes (ponteiro) | ~8 bytes + cabeçalho de bloco | ~50+ bytes | ~56+ bytes por objeto `ListNode` |

### Por que `list` vence na maioria das vezes em Python?

CPUs modernas leem memória em linhas de cache (*cache lines*). Em um `list`, ponteiros consecutivos ficam contíguos na RAM, permitindo pré-busca (*prefetching*) do processador. Já uma lista encadeada de objetos `ListNode` em Python espalha cada nó pelo heap com alto custo de memória e *cache misses*.

Use `deque` quando houver **inserções ou remoções frequentes no início** (filas, janelas deslizantes, buffers circulares, playlists). Use `OrderedDict` quando precisar de **ordem mutável + busca por chave em `O(1)`** (caches LRU/FIFO com reordenação). Para todo o resto, `list` continua sendo a escolha padrão.

---

## 4. Armadilhas clássicas na Vida Real

1. **Usar `list.insert(0, x)` ou `list.pop(0)` em laço:** cada chamada desloca toda a lista e transforma um algoritmo linear em `O(n²)`. Troque por `deque.appendleft` / `deque.popleft`.
2. **Indexar `deque[i]` no meio dentro de um laço:** acesso aleatório em `deque` custa `O(min(i, n - i))`, não `O(1)`.
3. **Esquecer `len(playlist) == 0` antes de `popleft()`:** `deque().popleft()` levanta `IndexError`; sempre verifique se está vazio.
4. **Atualizar chave existente em LRU Cache sem `move_to_end`:** apenas fazer `cache[k] = v` em `OrderedDict` atualiza o valor, mas mantém a chave na posição antiga até você chamar `cache.move_to_end(k)`.
5. **Mutar `OrderedDict` ou `deque` durante iteração direta:** levanta `RuntimeError`; itere sobre uma cópia ou colete as chaves antes de remover.

---

## 5. Quando ainda implementar nós encadeados manualmente?

- Quando você precisa de **estruturas sob medida** com múltiplos ponteiros por nó (ex.: listas com ponteiro aleatório, *skip lists*, *intrusive linked lists* em motores de jogos/C++, árvores e grafos).
- Em entrevistas técnicas (LeetCode), onde o objetivo é demonstrar domínio de invariantes de ponteiros e complexidade `O(1)` de espaço.
