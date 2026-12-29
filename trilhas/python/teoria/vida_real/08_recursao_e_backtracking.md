# Vida Real — Módulo 08: Recursão e Backtracking (Python)

> **Da árvore de decisão manual aos iteradores preguiçosos e caches da biblioteca padrão**
>
> Nos fundamentos você construiu recursão, memoização, divisão e conquista e backtracking na mão — incluindo cópia de folha, vetor de visitados e poda. Agora que você sabe exatamente quanto custa cada folha e cada nível da pilha de chamadas, as ferramentas prontas da biblioteca padrão estão liberadas.

Este guia mostra como resolver problemas combinatórios, de memoização e de travessia de estruturas aninhadas de forma idiomática em Python, com seus custos reais em Big-O e limites práticos.

---

## 1. Mapa: Fundamentos → Biblioteca Padrão (Python)

| Padrão que você fez na mão | Recurso idiomático em Python | Observação rápida |
| --- | --- | --- |
| Produto cartesiano (cor x tamanho x voltagem) | `itertools.product(*grupos)` | Iterador preguiçoso (*lazy*), implementado em C |
| Combinações de tamanho `k` sem repetição | `itertools.combinations(itens, k)` | Mantém ordem relativa da entrada |
| Combinações com repetição permitida | `itertools.combinations_with_replacement(itens, k)` | Permite reutilizar o mesmo item |
| Permutações de tamanho `k` (ou total) | `itertools.permutations(itens, k)` | Evita vetor manual de `usados` |
| Memoização manual com `dict` | `@functools.cache` ou `@functools.lru_cache(maxsize=...)` | Cache automático por argumentos hashables |
| Percorrer árvore de diretórios | `pathlib.Path.rglob("*")` ou `os.walk(raiz)` | Trata diretórios profundos sem estourar recursão |
| Percorrer JSON/dicionário arbitrariamente aninhado | Recursão com `isinstance(valor, (dict, list))` ou pilha iterativa | Ideal quando a profundidade é limitada e legível |

---

## 2. Ferramentas essenciais da biblioteca padrão

### 2.1 `itertools.product`, `combinations` e `permutations`

Todos retornam **iteradores preguiçosos** que produzem tuplas sob demanda (sem carregar todas as combinações na RAM de uma vez):

```python
from itertools import combinations, permutations, product

cores = ["azul", "preto"]
tamanhos = ["P", "M", "G"]

# Produto cartesiano: 2 * 3 = 6 combinações
variantes = [f"{cor}-{tam}" for cor, tam in product(cores, tamanhos)]

# Pares únicos sem repetir nem inverter ordem
pares = list(combinations(["A", "B", "C"], 2))
# [("A", "B"), ("A", "C"), ("B", "C")]

# Arranjos onde a ordem importa
ordens = list(permutations(["A", "B", "C"], 2))
# [("A", "B"), ("A", "C"), ("B", "A"), ("B", "C"), ("C", "A"), ("C", "B")]
```

### 2.2 Memoização com `@functools.cache` e `@functools.lru_cache`

Em vez de declarar um `dict` auxiliar dentro da função, basta decorar a função recursiva:

```python
from functools import cache, lru_cache


@cache
def fibonacci(n: int) -> int:
    if n <= 1:
        return n
    return fibonacci(n - 1) + fibonacci(n - 2)


@lru_cache(maxsize=1024)
def caminhos_grade(linhas: int, colunas: int) -> int:
    if linhas == 1 or colunas == 1:
        return 1
    return caminhos_grade(linhas - 1, colunas) + caminhos_grade(linhas, colunas - 1)
```

Dicas práticas:
- `@cache` (Python 3.9+) equivale a `@lru_cache(maxsize=None)` — mais rápido, mas cresce indefinidamente enquanto o processo viver.
- Use `@lru_cache(maxsize=...)` em serviços de longa duração para limitar memória.
- Você pode inspecionar acertos com `fn.cache_info()` e limpar com `fn.cache_clear()`.

### 2.3 Travessia de arquivos e estruturas aninhadas

Para árvores de diretórios, prefira `os.walk` ou `pathlib.Path.rglob` em vez de escrever recursão manual com `os.listdir`:

```python
from pathlib import Path

arquivos_py = sorted(Path("src").rglob("*.py"))
```

Para payloads JSON aninhados (`dict`, `list` e escalares), uma função recursiva pequena usando `isinstance` é clara e direta — desde que a profundidade seja razoável.

---

## 3. Tabela de custo real (`Big-O`)

| Operação | Tempo para criar | Tempo para consumir tudo | Espaço extra (streaming vs `list(...)`) |
| --- | --- | --- | --- |
| `product(a, b, ...)` | `O(len(a) + len(b) + ...)` | `O(k * produto dos tamanhos)` | `O(k)` streaming / `O(k * total)` em lista |
| `combinations(itens, k)` | `O(n)` | `O(k * C(n, k))` | `O(n)` streaming / `O(k * C(n, k))` em lista |
| `permutations(itens, k)` | `O(n)` | `O(k * P(n, k))` | `O(n)` streaming / `O(k * P(n, k))` em lista |
| `@cache` / `@lru_cache` | `O(1)` por lookup (hash) | `O(estados * transicoes)` | `O(estados)` ou `O(maxsize)` |
| `os.walk` / `Path.rglob` | `O(1)` (gerador) | `O(arquivos + diretorios)` | `O(profundidade)` |

`itertools` é escrito em C e reduz bastante a constante de tempo, mas **não altera a explosão combinatória**: `permutations(range(15))` continua tendo mais de 1,3 trilhão de itens.

---

## 4. Limite de recursão do Python (`sys.getrecursionlimit()`)

O interpretador CPython limita a profundidade da pilha de chamadas (por padrão `1000` frames):

```python
import sys

print(sys.getrecursionlimit())  # 1000
```

- Evite aumentar `sys.setrecursionlimit(...)` indiscriminadamente: a pilha de Python usa a pilha nativa em C e valores muito altos podem causar *stack overflow* (fechamento abrupto do processo).
- Quando a profundidade puder passar de algumas centenas de níveis (ex.: árvores degeneradas ou grafos grandes), converta a recursão para uma **pilha explícita (`list`)** iterativa.

---

## 5. Armadilhas clássicas na Vida Real

1. **Consumir o mesmo iterador de `itertools` duas vezes:** depois de percorrido uma vez, o iterador fica vazio. Converta para `list`/`tuple` só se precisar reutilizar e souber que o tamanho é pequeno.
2. **Passar `list` ou `dict` para `@lru_cache`:** argumentos precisam ser *hashable* (`tuple`, `frozenset`, `int`, `str`).
3. **Esquecer poda quando há restrições entre escolhas:** gerar `product(...)` inteiro e filtrar depois pode ser milhões de vezes mais lento do que backtracking com poda antecipada (como em alocação de horários com conflitos).
4. **Usar `@lru_cache` em métodos de instância sem cuidado:** o cache retém referência a `self`, podendo impedir a coleta de lixo do objeto enquanto a função existir.
5. **Materializar `list(permutations(...))` sem checar tamanho:** prefira iterar preguiçosamente com `for` ou `itertools.islice` quando só precisar dos primeiros resultados.

---

## 6. Quando ainda escrever backtracking manual na Vida Real?

Use `itertools` quando você quer enumerar **todas** as combinações/produtos sem restrições complexas entre passos. Continue escrevendo backtracking manual (agora usando `set`, `dict` e estruturas prontas da stdlib para checar conflitos em `O(1)`) quando:

- Existem **restrições parciais** que permitem podar ramos logo nas primeiras escolhas (alocação de horários, Sudoku, roteamento, validação de dependências).
- Você precisa apenas da **primeira solução válida** (ou da melhor via *branch and bound*), sem enumerar o universo inteiro.
