# Módulo 11 — Grafos (Python)

> **Enigma de Abertura — O enigma das pontes e cidades conectadas**
>
> *"O enigma das pontes e cidades conectadas: quando os caminhos podem formar ciclos, marcar onde você já pisou é a diferença entre achar a saída e caminhar em círculos para sempre."*

Uma árvore é um caso especial de **grafo**: conexo e sem ciclos. Quando removemos essas duas restrições — permitindo **ciclos**, **múltiplos caminhos** entre o mesmo par de pontos, **vértices isolados** e **componentes desconexos** — entramos no território dos grafos.

Redes sociais, rotas de voo, dependências entre pacotes, labirintos em grades 2D e serviços de backend que chamam uns aos outros são todos grafos. Quase todo problema clássico de grafos nasce de combinar três blocos: **como representar o grafo**, **como marcar visitados sem entrar em loop** e **escolher entre DFS, BFS ou Ordenação Topológica**.

---

## 1. Representação: Lista de Adjacência

Em entrevistas e sistemas reais, a maioria dos grafos é **esparsa** (o número de arestas `E` é muito menor que `V²`). Por isso, a representação padrão é a **lista de adjacência**: para cada vértice `u`, guardamos a lista dos seus vizinhos alcançáveis em um passo.

```python
def construir_adjacencia(
    n: int,
    arestas: list[tuple[int, int]],
    direcionado: bool = False,
) -> list[list[int]]:
    grafo: list[list[int]] = [[] for _ in range(n)]
    for u, v in arestas:
        grafo[u].append(v)
        if not direcionado and u != v:
            grafo[v].append(u)
    return grafo
```

Detalhes importantes:
- `[[] for _ in range(n)]` cria `n` listas independentes. **Nunca** escreva `[[]] * n`, pois todas as posições apontariam para a mesma lista!
- Em grafos **não-direcionados**, uma aresta `(u, v)` cria vizinhança nos dois sentidos (`u → v` e `v → u`), tomando cuidado com auto-laços (`u == v`).
- Em grafos **direcionados** (como pré-requisitos de cursos), a seta vale apenas em uma direção.
- Quando os vértices são strings ou objetos arbitrários, use `dict[T, list[T]]` (ou `defaultdict(list)`).

---

## 2. DFS e BFS com controle rigoroso de `visitados`

Sem um conjunto `visitados: set[int]`, qualquer ciclo transforma uma busca em loop infinito.

### 2.1 DFS (Busca em Profundidade)

Ideal para verificar alcançabilidade, contar componentes conexos, detectar ciclos e explorar caminhos completos.

```python
def dfs_iterativo(grafo: list[list[int]], origem: int) -> set[int]:
    visitados: set[int] = {origem}
    pilha: list[int] = [origem]

    while pilha:
        atual = pilha.pop()
        for vizinho in grafo[atual]:
            if vizinho not in visitados:
                visitados.add(vizinho)
                pilha.append(vizinho)

    return visitados
```

### 2.2 BFS (Busca em Largura) — o momento exato de marcar `visitados`

Na BFS com `collections.deque`, você **deve marcar o vértice como visitado no momento em que o coloca na fila**, nunca apenas quando o retira:

```python
from collections import deque


def menor_distancia(grafo: list[list[int]], origem: int, destino: int) -> int:
    if origem == destino:
        return 0

    visitados: set[int] = {origem}
    fila: deque[tuple[int, int]] = deque([(origem, 0)])

    while fila:
        atual, dist = fila.popleft()
        for vizinho in grafo[atual]:
            if vizinho == destino:
                return dist + 1
            if vizinho not in visitados:
                visitados.add(vizinho)  # Marca ao enfileirar!
                fila.append((vizinho, dist + 1))

    return -1
```

Por quê? Se você só marcasse ao desenfileirar, dois nós do mesmo nível poderiam enfileirar o mesmo vizinho várias vezes — explodindo o tamanho da fila e arruinando a complexidade `O(V + E)`.

Como a BFS explora todos os vértices a distância `0`, depois `1`, depois `2`..., a primeira vez que ela alcança `destino` é garantidamente o **menor caminho em número de arestas** (para grafos sem peso).

---

## 3. Grids 2D como grafos implícitos

Uma matriz `linhas x colunas` é um grafo onde cada célula `(r, c)` é um vértice e seus vizinhos são as **4 direções ortogonais** (cima, baixo, esquerda, direita):

```python
DIRECOES: tuple[tuple[int, int], ...] = ((-1, 0), (1, 0), (0, -1), (0, 1))
```

Você não precisa construir uma lista de adjacência separada — os vizinhos de `(r, c)` são gerados sob demanda testando os limites `0 <= nr < linhas and 0 <= nc < colunas`.

### 3.1 Componentes conexos (ex.: Número de Ilhas)

Para contar quantas ilhas existem em um mapa de `"1"` (terra) e `"0"` (água):
1. Percorra todas as células `(r, c)` do grid.
2. Sempre que achar terra ainda não visitada, incremente `ilhas += 1` e dispare uma DFS/BFS para marcar toda aquela ilha de uma só vez.

### 3.2 BFS Multi-Origem (propagação em ondas)

Quando o problema pergunta *"em quanto tempo algo se espalha simultaneamente a partir de várias fontes"* (como laranjas podres contaminando laranjas frescas, ou distância até a saída mais próxima):

1. Antes de começar o loop da BFS, coloque **todas as fontes iniciais** na `deque` ao mesmo tempo (tempo `0`).
2. Processe nível a nível (`for _ in range(len(fila))`): cada rodada completa representa `+1` minuto/passo de propagação simultânea.
3. No final, verifique se sobrou algum alvo inalcançável (se sim, retorne `-1`).

Fazer uma BFS separada para cada origem custaria `O(K × V)`; a BFS multi-origem resolve tudo em **uma única passada `O(V)`**!

---

## 4. Clonagem de grafos com ciclos (Mapa `original -> cópia`)

Em um grafo com ciclos (como `A ↔ B`), tentar clonar recursivamente criando novos nós a cada visita entra em recursão infinita.

A solução canônica usa um dicionário `clones: dict[Node, Node]` mapeando cada nó original à sua cópia já alocada:

```python
class Node:
    def __init__(self, val: int = 0, neighbors: list[Node] | None = None) -> None:
        self.val = val
        self.neighbors = list(neighbors) if neighbors is not None else []


def clonar_grafo(no: Node | None) -> Node | None:
    if no is None:
        return None

    clones: dict[Node, Node] = {}

    def dfs(atual: Node) -> Node:
        if atual in clones:
            return clones[atual]
        copia = Node(atual.val)
        clones[atual] = copia  # Registra ANTES de clonar os vizinhos!
        for vizinho in atual.neighbors:
            copia.neighbors.append(dfs(vizinho))
        return copia

    return dfs(no)
```

A linha crucial é `clones[atual] = copia` **antes** do loop nos vizinhos: quando um ciclo (ou auto-laço) volta para `atual`, `atual in clones` já é verdadeiro e devolve a cópia existente sem entrar em loop.

---

## 5. Detecção de ciclos e Ordenação Topológica (Algoritmo de Kahn)

Em grafos **direcionados** (pré-requisitos de cursos, dependências de tarefas), só existe uma ordem válida de execução se o grafo for um **DAG** (*Directed Acyclic Graph* — grafo direcionado acíclico).

O **Algoritmo de Kahn** usa **grau de entrada** (*in-degree* — quantos pré-requisitos ainda faltam para cada vértice):

1. Construa o grafo `pre -> curso` e calcule `grau_entrada[curso]` para todo vértice `0..n-1`.
2. Coloque na fila (`deque`) todos os vértices com `grau_entrada == 0` (já estão liberados).
3. Enquanto a fila não estiver vazia:
   - Retire `u` da fila e adicione `u` à ordem processada.
   - Para cada vizinho `v` que dependia de `u`, decremente `grau_entrada[v] -= 1`.
   - Se `grau_entrada[v]` chegar a `0`, coloque `v` na fila.
4. No final:
   - Se `processados == n`, **não há ciclos** e a lista coletada é uma ordenação topológica válida!
   - Se `processados < n`, os vértices restantes estão presos em **pelo menos um ciclo**.

```python
from collections import deque


def pode_concluir(n: int, pre_requisitos: list[tuple[int, int]]) -> bool:
    grafo: list[list[int]] = [[] for _ in range(n)]
    grau_entrada = [0] * n

    for curso, pre in pre_requisitos:
        grafo[pre].append(curso)
        grau_entrada[curso] += 1

    fila: deque[int] = deque(i for i in range(n) if grau_entrada[i] == 0)
    concluidos = 0

    while fila:
        atual = fila.popleft()
        concluidos += 1
        for proximo in grafo[atual]:
            grau_entrada[proximo] -= 1
            if grau_entrada[proximo] == 0:
                fila.append(proximo)

    return concluidos == n
```

Uma alternativa clássica ao Kahn é a **DFS com 3 estados** (`0 = não visitado`, `1 = em processamento na pilha atual`, `2 = concluído`): encontrar uma aresta para um nó em estado `1` indica ciclo. Ambos rodam em `O(V + E)`.

---

## 6. Complexidade em grafos

Sendo `V` o número de vértices (ou `L × C` em grids) e `E` o número de arestas:

| Algoritmo / Operação | Tempo | Espaço extra | Observação |
| --- | --- | --- | --- |
| Construir lista de adjacência | `O(V + E)` | `O(V + E)` | Muito menor que matriz `O(V²)` em grafos esparsos |
| DFS / BFS com `visitados` | `O(V + E)` | `O(V)` | Cada vértice e cada aresta são processados no máximo uma vez |
| Componentes conexos em grid `L × C` | `O(L × C)` | `O(L × C)` | Cada célula tem no máximo 4 vizinhos (`E <= 4V`) |
| BFS multi-origem em grid `L × C` | `O(L × C)` | `O(L × C)` | Uma única travessia a partir de todas as fontes |
| Clonagem de grafo com mapa | `O(V + E)` | `O(V)` | Mapa guarda 1 entrada por vértice |
| Kahn / Ordenação Topológica | `O(V + E)` | `O(V + E)` | Detecta ciclos e produz ordem válida |

---

## 7. Armadilhas clássicas (revisão rápida)

1. **`[[]] * n` para criar lista de adjacência:** cria `n` referências para a **mesma** lista; use sempre `[[] for _ in range(n)]`.
2. **Marcar `visitados` tarde demais na BFS:** marcar apenas após `popleft()` permite duplicatas na fila e explode tempo/memória. Marque sempre antes de `append()`.
3. **Esquecer componentes desconexos:** iniciar DFS/BFS apenas a partir do vértice `0` ignora vértices isolados e outros componentes; em contagem de componentes, itere por todos os vértices `0..n-1`.
4. **Inverter a direção das arestas em pré-requisitos:** leia com cuidado se `(a, b)` significa *"para fazer `a`, faça `b` antes"* (`b → a`) ou *"`a` vem antes de `b`"* (`a → b`).
5. **Esquecer auto-laços `(u, u)`:** em grafos direcionados, `(u, u)` é um ciclo de tamanho 1; em grafos não-direcionados, cuidado para não inserir `u` duas vezes na própria lista de vizinhos.
6. **Registrar a cópia tarde demais no Clone Graph:** sem `clones[atual] = copia` antes de visitar vizinhos, qualquer ciclo entra em recursão infinita.
7. **Mutação silenciosa de grid:** se o chamador reutilizar o grid de entrada, alterar as células no lugar sem avisar causa bugs sutis; prefira `visitados` separado ou documente explicitamente quando a mutação é intencional.

---

## 8. Como seu código será avaliado

Ao rodar `.\scripts\beremiz.ps1 run` neste módulo, o motor verifica:

- **Compilação sintática** via `py_compile`.
- **Testes** cobrindo casos comuns e todos os casos extremos obrigatórios: grafo vazio ou sem arestas, vértice isolado, componentes desconexos, auto-laço e ciclo simples, grid `1x1` e grids só de água ou só de terra, destino inalcançável e dependência circular.
- **CCN** mantida enxuta e legível.
- **Restrições pedagógicas:** apenas biblioteca padrão do Python (`collections.deque`, etc., sem bibliotecas externas).
- **Escala:** observação empírica de crescimento linear `O(V + E)` em grafos e grids maiores.
