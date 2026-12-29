# Vida Real — Módulo 06: Pilha e Fila (Python)

> **Das estruturas clássicas às ferramentas prontas de produção**
>
> Nos fundamentos você dominou pilha LIFO, validação aninhada, RPN, `MinStack`, pilha monotônica, fila FIFO com `deque` e fila com duas pilhas. Agora que a mecânica e o custo amortizado estão claros, vamos ver o que o Python oferece na biblioteca padrão para pipelines de produção, editores, sistemas de arquivos e filas de tarefas.

---

## 1. Mapa: Fundamentos → Biblioteca Padrão (Python)

| Necessidade em produção | Ferramenta idiomática em Python | Custo principal |
| --- | --- | --- |
| Pilha LIFO rápida (single-thread) | `list` com `append()` e `pop()` | `O(1)` amortizado |
| Fila FIFO ou janela deslizante | `collections.deque` (`append`, `popleft`) | `O(1)` nas duas pontas |
| Histórico limitado aos últimos `K` itens | `collections.deque(maxlen=K)` | `O(1)` com descarte automático |
| Fila de prioridade (menor primeiro) | `heapq` (`heappush`, `heappop`, `heapify`) | `O(log n)` push/pop, `O(n)` heapify |
| Fila segura entre threads | `queue.SimpleQueue`, `queue.Queue`, `queue.PriorityQueue` | `O(1)` FIFO / `O(log n)` prioridade |
| Normalizar caminhos Unix (`/a/./b/../c`) | `posixpath.normpath` ou `pathlib.PurePosixPath` | `O(n)` |
| Parser de HTML/XML aninhado | `html.parser.HTMLParser` / `xml.etree.ElementTree` | `O(n)` |

---

## 2. Ferramentas essenciais com exemplos curtos

### 2.1 `collections.deque` com `maxlen`

Além de operar em `O(1)` nas duas pontas, o `deque` aceita `maxlen` para manter automaticamente uma janela fixa dos últimos `K` eventos (como logs recentes ou histórico limitado de *undo*):

```python
from collections import deque

ultimos_logs: deque[str] = deque(maxlen=3)
for evento in ["login", "abrir", "editar", "salvar"]:
    ultimos_logs.append(evento)

list(ultimos_logs)  # ["abrir", "editar", "salvar"]
```

### 2.2 `heapq`: fila de prioridade sem classe extra

Quando jobs têm prioridade (menor número = mais urgente), `heapq` transforma qualquer `list` em um **min-heap**. Para preservar ordem FIFO em caso de empate de prioridade, insira uma tupla `(prioridade, sequencia, item)`:

```python
import heapq

fila: list[tuple[int, int, str]] = []
seq = 0

for prioridade, job in [(2, "relatorio"), (1, "alerta"), (1, "backup")]:
    heapq.heappush(fila, (prioridade, seq, job))
    seq += 1

_, _, proximo = heapq.heappop(fila)  # "alerta" (prioridade 1, chegou antes)
```

### 2.3 `queue.SimpleQueue` e `queue.PriorityQueue`

Quando há **múltiplas threads** (produtor/consumidor concorrente), `list` e `deque` sozinhos não coordenam bloqueio entre threads. Nesses casos use o módulo `queue`:

- `queue.SimpleQueue`: FIFO leve com `put()` / `get()` sem bloqueios extras desnecessários.
- `queue.Queue(maxsize=...)`: adiciona contrapressão (*backpressure*) e `task_done()`/`join()`.
- `queue.PriorityQueue`: envolve `heapq` com locks para concorrência segura.

Em código **single-thread** (scripts, serviços assíncronos ou algoritmos), prefira `deque` e `heapq`, que evitam o overhead de locks.

### 2.4 `posixpath.normpath`: a pilha escondida na normalização de caminhos

Resolver caminhos como `"/a/./b/../../c/"` é classicamente um exercício de pilha (`..` faz `pop`, `.` ignora, segmento comum faz `push`). Em produção, a biblioteca padrão já trata barras duplicadas, raiz e referências relativas com `posixpath.normpath`:

```python
import posixpath

posixpath.normpath("/a/./b/../../c/")  # "/c"
posixpath.normpath("/../../etc/hosts") # "/etc/hosts"
```

Note que `posixpath` aplica sempre regras POSIX (`/`), mesmo executando no Windows — ideal para URLs, rotas HTTP e caminhos de containers Linux.

---

## 3. Tabela Big-O real em Python

| Estrutura / Operação | Tempo | Espaço extra | Observação |
| --- | --- | --- | --- |
| `list.append(x)` / `list.pop()` | `O(1)` amortizado | `O(1)` | Ideal para pilha LIFO |
| `list.pop(0)` / `list.insert(0, x)` | `O(n)` | `O(1)` | Desloca toda a lista — nunca use como fila |
| `deque.append(x)` / `deque.popleft()` | `O(1)` | `O(1)` | Ideal para fila FIFO |
| `deque[i]` (acesso no meio) | `O(n)` | `O(1)` | `deque` não tem acesso aleatório `O(1)` como `list` |
| `heapq.heappush` / `heapq.heappop` | `O(log n)` | `O(1)` | Mantém o menor elemento no índice `0` |
| `heapq.heapify(lista)` | `O(n)` | `O(1)` | Mais rápido que `n` chamadas a `heappush` (`O(n log n)`) |
| `posixpath.normpath(caminho)` | `O(n)` | `O(n)` | Proporcional ao comprimento da string |

---

## 4. Armadilhas clássicas em produção

1. **Usar `list.pop(0)` em filas "pequenas" que crescem depois:** sob pico de tráfego, uma fila de 50 mil mensagens vira gargalo quadrático silencioso. Use `collections.deque` desde o início.
2. **Desempate quebrado no `heapq`:** se você empilhar `(prioridade, payload_dict)` e dois itens empatarem na prioridade, o Python tentará comparar `dict < dict` e levantará `TypeError`! Sempre coloque um contador monotônico `(prioridade, seq, payload)` no meio.
3. **Confundir `os.path.normpath` com `posixpath.normpath`:** no Windows, `os.path.normpath` converte `/` em `\`. Para rotas web ou caminhos Unix portáveis, use explicitamente `posixpath`.
4. **Esquecer de limpar a pilha de `redo` após nova edição:** em sistemas de *undo/redo*, qualquer nova escrita invalida o ramo futuro de *redo* — limpar `redo.clear()` evita estados inconsistentes.
5. **Usar `queue.Queue` em algoritmo single-thread:** funciona, mas paga o custo de aquisição de lock a cada operação; use `deque` quando não houver múltiplas threads.
