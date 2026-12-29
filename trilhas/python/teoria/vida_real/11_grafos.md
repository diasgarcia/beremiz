# Vida Real — Módulo 11: Grafos (Python)

> **Da teoria de vértices e arestas à biblioteca padrão de sistemas distribuídos**
>
> Nos fundamentos você construiu listas de adjacência, DFS/BFS com controle de visitados, clonagem de ciclos e o algoritmo de Kahn na mão. No dia a dia de engenharia, esses mesmos algoritmos sustentam **gerenciadores de pacotes**, **pipelines de build**, **roteamento entre microserviços** e **análise de impacto de incidentes** — e o Python moderno já oferece ferramentas prontas e robustas na biblioteca padrão para muitos deles.

Este guia reúne os recursos idiomáticos do **Python 3.9+** para grafos em produção, com seus custos Big-O reais e armadilhas clássicas.

---

## 1. Mapa: Fundamentos → Biblioteca Padrão (Python)

| Padrão que você fez na mão | Recurso idiomático em Python | Observação prática |
| --- | --- | --- |
| Ordenação topológica (Kahn) + detecção de ciclo | `graphlib.TopologicalSorter` (Python 3.9+) | Levanta `graphlib.CycleError` informando o ciclo exato |
| Lista de adjacência por nome (`str`) | `collections.defaultdict(list)` ou `defaultdict(set)` | Evita checar `if u not in grafo:` a cada aresta |
| Fila de BFS | `collections.deque` | `popleft()` em `O(1)` amortizado |
| Reconstruir menor caminho (BFS) | Dicionário `pai: dict[str, str \| None]` | Evita copiar listas de caminhos inteiros dentro da fila |
| Menor caminho em grafo **ponderado** (pesos >= 0) | `heapq` (Dijkstra) | Fila de prioridade binária em `O((V + E) log V)` |
| Clonar estruturas com referências cíclicas | `copy.deepcopy` | Mantém internamente um `memo` equivalente ao mapa `original -> cópia` |

---

## 2. Comandos essenciais com exemplos curtos

### 2.1 `graphlib.TopologicalSorter` (Python 3.9+)

A biblioteca padrão do Python traz o módulo `graphlib` pronto para resolver grafos de dependências (builds, migrações, tarefas de DAG):

```python
from graphlib import CycleError, TopologicalSorter

dependencias = {
    "app": ["api", "ui"],
    "api": ["db"],
    "ui": ["design_system"],
    "db": [],
    "design_system": [],
}

sorter = TopologicalSorter(dependencias)
try:
    ordem = list(sorter.static_order())
except CycleError as erro:
    print("Dependência circular detectada:", erro.args[1])
```

**Atenção à direção no `TopologicalSorter`:** em `{no: [pre1, pre2]}`, o valor é a lista de **predecessores** (coisas que precisam rodar **antes** de `no`). Para obter execução por ondas determinística (ou paralelismo por estágio), use o protocolo `prepare()` / `get_ready()` / `done()`:

```python
sorter = TopologicalSorter(dependencias)
sorter.prepare()
ordem_deterministica: list[str] = []

while sorter.is_active():
    prontos = sorted(sorter.get_ready())
    for tarefa in prontos:
        ordem_deterministica.append(tarefa)
        sorter.done(tarefa)
```

### 2.2 `collections.defaultdict` + `deque` para rotas e reconstrução de caminho

Em vez de guardar o caminho inteiro em cada item da fila (o que copiaria listas repetidamente e gastaria `O(V²)` de memória), guarde apenas o **predecessor** em um dicionário `anterior` e reconstrua o caminho no final:

```python
from collections import defaultdict, deque


def menor_rota(
    conexoes: list[tuple[str, str]],
    origem: str,
    destino: str,
) -> list[str]:
    if origem == destino:
        return [origem]

    grafo: defaultdict[str, list[str]] = defaultdict(list)
    for a, b in conexoes:
        grafo[a].append(b)
        grafo[b].append(a)

    anterior: dict[str, str | None] = {origem: None}
    fila: deque[str] = deque([origem])

    while fila:
        atual = fila.popleft()
        for vizinho in grafo[atual]:
            if vizinho not in anterior:
                anterior[vizinho] = atual
                if vizinho == destino:
                    caminho: list[str] = []
                    cursor: str | None = destino
                    while cursor is not None:
                        caminho.append(cursor)
                        cursor = anterior[cursor]
                    caminho.reverse()
                    return caminho
                fila.append(vizinho)

    return []
```

### 2.3 Invertendo o grafo para análise de impacto em cascata

Quando o catálogo de arquitetura guarda *"A depende de B"* (`A → B`), saber quem quebra se `B` cair exige percorrer o **grafo reverso** (*"quem depende de B"*):

```python
from collections import defaultdict

dependentes: defaultdict[str, set[str]] = defaultdict(set)
for servico, deps in mapa_dependencias.items():
    for dep in deps:
        dependentes[dep].add(servico)
```

Com o grafo reverso pronto em `O(V + E)`, uma única BFS a partir do serviço fora do ar revela todos os serviços impactados e em qual camada da cascata cada um falha.

### 2.4 `heapq` para Dijkstra (quando arestas têm latência ou custo)

BFS acha o menor caminho quando todas as arestas têm o mesmo custo (`1` salto). Quando cada conexão tem latência (ex.: milissegundos entre serviços), substitua a `deque` por uma fila de prioridade com `heapq`:

```python
import heapq


def dijkstra(grafo: dict[str, list[tuple[str, int]]], origem: str) -> dict[str, int]:
    distancias: dict[str, int] = {origem: 0}
    heap: list[tuple[int, str]] = [(0, origem)]

    while heap:
        dist_atual, u = heapq.heappop(heap)
        if dist_atual > distancias.get(u, dist_atual):
            continue
        for v, peso in grafo.get(u, []):
            nova_dist = dist_atual + peso
            if nova_dist < distancias.get(v, nova_dist + 1):
                distancias[v] = nova_dist
                heapq.heappush(heap, (nova_dist, v))

    return distancias
```

---

## 3. Custo real (`Big-O`) por baixo dos panos

| Operação | Tempo | Espaço extra | Por quê |
| --- | --- | --- | --- |
| `TopologicalSorter.static_order()` | `O(V + E)` | `O(V + E)` | Implementa Kahn internamente em Python puro |
| `TopologicalSorter` com `sorted(get_ready())` | `O(V log V + E)` | `O(V + E)` | Ordenação determinística das ondas prontas |
| BFS com `deque` + mapa `anterior` | `O(V + E)` | `O(V)` | Cada vértice entra uma vez na fila; reconstrução custa `O(V)` |
| BFS guardando `caminho + [vizinho]` na fila | **`O(V² + VE)`** | **`O(V²)`** | Copia a lista de caminho a cada expansão |
| Inverter grafo de dependências | `O(V + E)` | `O(V + E)` | Percorre cada aresta uma vez |
| Dijkstra com `heapq` | `O((V + E) log V)` | `O(V + E)` | Operações `heappush`/`heappop` custam `O(log V)` |
| `copy.deepcopy(grafo)` | `O(V + E)` | `O(V + E)` | Usa dicionário `memo` por identidade de objeto (`id`) |

---

## 4. Armadilhas clássicas em grafos na Vida Real

1. **Esquecer que `defaultdict(list)` cria chaves ao apenas ler `grafo[inexistente]`:** durante a travessia, usar `grafo.get(u, ())` ou converter para `dict` comum evita poluir o grafo com vértices fantasmas durante a iteração.
2. **Inverter a convenção do `TopologicalSorter`:** `ts.add(A, B)` significa *"`B` deve acontecer **antes** de `A`"*, não o contrário.
3. **Ciclos silenciosos em dependências de microserviços:** diferentemente de um build (que precisa ser DAG), mapas de chamadas entre microserviços **podem** ter ciclos (A chama B e B chama A). Em análise de impacto, sempre use `visitados: set[str]`.
4. **Cópia rasa (`dict.copy()` ou `grid.copy()`) em estruturas aninhadas:** copiar só a lista externa ainda compartilha as linhas/listas internas; para matrizes use `[linha[:] for linha in grid]`.
5. **Reutilizar um `TopologicalSorter` após `prepare()`:** depois que `prepare()` é chamado, não é possível chamar `add()` na mesma instância; crie uma nova instância se o grafo mudar.
6. **Usar Dijkstra com pesos negativos:** `heapq` assume pesos não-negativos; com pesos negativos o algoritmo pode retornar caminhos errados (nesse caso usa-se Bellman-Ford).
