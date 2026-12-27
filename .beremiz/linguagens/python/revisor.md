# Guia de Revisão Idiomática — Python

Aplique estas regras em conjunto com `.beremiz/agentes/revisor.md`.

## Padrão Idiomático (100% Python)

- **Type hints obrigatórios** na assinatura da função (parâmetros e retorno), usando tipos modernos (`list[int]`, `dict[str, int]`, `int | None`, `Sequence[int]` quando somente leitura).
- **PEP 8 e clareza:** `snake_case` para funções, variáveis e arquivos (`exercicio_01.py`, `pratica_01.py`).
- **Imutabilidade de entrada:** não modificar a lista recebida (`append`, `pop`, `sort`, atribuição por índice) salvo se o enunciado pedir operação *in-place*.
- **Armadilhas clássicas de Python:**
  - Nunca usar argumento padrão mutável (`def f(acc=[])`).
  - Evitar concatenação de string em loop (`s += c` repetido — preferir `list[str]` + `"".join(partes)`).
  - Evitar `lista.pop(0)` como fila (`O(n)`) — no Módulo 6+ usar `collections.deque`.
  - Comparar com `None` usando `is None` / `is not None`, nunca `== None`.

## Modo `fundamentos` vs Modo `vida_real`

- **Em `fundamentos` (Módulos 1–2):** laços manuais (`for`, `while`), sem `sum()`, `min()`, `max()`, `sorted()`, `map()`, `filter()`, `Counter`, `re`, `dict`/`set` antes do Módulo 3.
- **Em `vida_real` (etapa opcional pós-módulo):** incentivar `sum()`, `min()`, `max()`, list/dict comprehensions, `collections.Counter`, `defaultdict`, `itertools`, `bisect`, `heapq` e `re`, sempre explicando o custo Big-O real de cada recurso usado.
