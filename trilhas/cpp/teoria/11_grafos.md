# Módulo 11 — Grafos (C++20)

> **Enigma de Abertura**
> *O enigma das pontes e cidades conectadas: quando os caminhos podem formar ciclos, marcar onde você já pisou é a diferença entre achar a saída e caminhar em círculos para sempre.*

---

## 1. A ideia central

Um **grafo** `G = (V, E)` generaliza árvores e listas: é um conjunto de **vértices** (`V`) ligados por **arestas** (`E`), podendo conter **ciclos**, **múltiplos componentes desconexos**, **auto-laços** e arestas **direcionadas** (mão única) ou **não-direcionadas** (mão dupla).

### Representação padrão em C++20: Lista de Adjacência
Para grafos esparsos (o caso mais comum em entrevistas e produção), representamos os `n` vértices `0 .. n-1` como um vetor de vetores:

```cpp
std::vector<std::vector<int>> adj(n);
for (const auto& [u, v] : arestas) {
    adj[u].push_back(v);
    if (!direcionado && u != v) {
        adj[v].push_back(u);
    }
}
```

- Espaço: **O(V + E)** (contra O(V²) da matriz de adjacência).
- Iterar pelos vizinhos de `u`: **O(grau(u))**.

---

## 2. DFS e BFS com controle de `visitado`

Em grafos, ciclos fazem uma busca ingênua rodar para sempre. A regra de ouro no BFS:

> **Marque o vértice como visitado no momento em que o coloca na fila (`push`), nunca ao retirá-lo (`pop`).**

Se você marcar apenas no `pop`, o mesmo vértice pode entrar na fila múltiplas vezes pelos diferentes vizinhos, degradando tempo e memória.

```cpp
std::vector<bool> visitado(n, false);
std::queue<int> fila;
visitado[origem] = true;
fila.push(origem);

while (!fila.empty()) {
    const int u = fila.front();
    fila.pop();
    for (int v : adj[u]) {
        if (!visitado[v]) {
            visitado[v] = true;
            fila.push(v);
        }
    }
}
```

---

## 3. Grids 2D como grafos implícitos

Uma matriz `L × C` é um grafo implícito onde cada célula `(r, c)` conecta-se a até 4 vizinhos ortogonais. Em C++20, use deslocamentos constantes `dr` e `dc`:

```cpp
constexpr std::array<int, 4> dr{-1, 1, 0, 0};
constexpr std::array<int, 4> dc{0, 0, -1, 1};

for (int d = 0; d < 4; ++d) {
    const int nr = r + dr[d];
    const int nc = c + dc[d];
    if (nr >= 0 && nr < linhas && nc >= 0 && nc < colunas) {
        // vizinho válido (nr, nc)
    }
}
```

- **Contar ilhas / componentes conexos:** varra todas as células; ao encontrar terra não visitada, incremente o contador e rode BFS/DFS para marcar toda a ilha.
- **BFS multi-origem (ex.: Laranjas Podres):** enfileire **todas** as origens iniciais no tempo `t = 0` antes de iniciar o laço da BFS. Assim as frentes se propagam simultaneamente nível por nível.

---

## 4. Menor caminho não-ponderado e clonagem com ciclos

### 4.1 Menor caminho sem pesos (BFS)
Como a BFS explora os vértices por camadas de distância (`0, 1, 2, ...`), a **primeira vez** que a busca alcança `destino` é garantidamente pelo menor número de arestas. Um vetor `std::vector<int> dist(n, -1)` faz o papel duplo de `visitado` e distância!

### 4.2 Clonagem de grafo com ciclos (`unordered_map`)
Para clonar um grafo representado por ponteiros (`GraphNode*`) que pode ter ciclos, mantenha um mapa `std::unordered_map<const GraphNode*, GraphNode*> clones`:
- Antes de visitar os vizinhos de `u`, crie `clones[u] = new GraphNode(u->val)`.
- Ao encontrar um vizinho `v` já presente em `clones`, basta reutilizar `clones[v]` sem entrar em loop infinito!

---

## 5. Detecção de ciclo e ordenação topológica (Algoritmo de Kahn)

Em grafos **direcionados** (pré-requisitos de cursos, dependências de pacotes), queremos saber se o grafo é um **DAG** (*Directed Acyclic Graph*) e obter uma ordem válida de execução.

**Algoritmo de Kahn (BFS por grau de entrada):**
1. Para cada aresta `pre -> curso`, incremente `grau_entrada[curso]`.
2. Enfileire todos os vértices com `grau_entrada[i] == 0` (sem pendências).
3. Enquanto a fila não estiver vazia:
   - Retire `u`, adicione `u` à ordem topológica.
   - Para cada vizinho `v` de `u`, decremente `grau_entrada[v]`; se zerar, enfileire `v`.
4. Ao final, se o total de vértices processados for igual a `n`, **não há ciclo** e a ordem é válida. Se for menor que `n`, **existe ciclo**!

---

## 6. Casos extremos obrigatórios do módulo

- **Grafo vazio (`n = 0`) ou sem arestas (`E = 0`)**
- **Vértice isolado** (grau 0, conta como componente próprio)
- **Componentes desconexos** (lembre de rodar o loop externo `for (int i = 0; i < n; ++i)`)
- **Auto-laço (`u -> u`) e ciclo simples**
- **Grid 1×1, tudo água ou tudo terra**
- **Destino inalcançável** (retornar `-1` ou `false`)
- **Dependência circular** (A depende de B e B depende de A)

---

## 7. Complexidade esperada

| Algoritmo | Tempo | Espaço extra |
| --- | --- | --- |
| Construção de lista de adjacência | O(V + E) | O(V + E) |
| DFS / BFS / Componentes conexos / Bipartido | O(V + E) | O(V) |
| Ilhas e BFS multi-origem em grid `L × C` | O(L · C) | O(L · C) |
| Clonar grafo com `unordered_map` | O(V + E) | O(V) |
| Ordenação topológica / Kahn (ciclo em DAG) | O(V + E) | O(V + E) |

---

## 8. Mapa do módulo

**Competências (6):** lista de adjacência · DFS/BFS com visitados · componentes conexos e grids 2D · menor caminho não-ponderado (BFS e multi-origem) · clonagem de grafo com mapa de nós · detecção de ciclo e ordenação topológica.

**Bosses LeetCode:**
- #200 — Number of Islands (Medium)
- #133 — Clone Graph (Medium)
- #994 — Rotting Oranges (Medium)
- #207 — Course Schedule (Medium)

**Etapa opcional pós-módulo:** Vida Real — grafos com nomes em `std::unordered_map`, ordenação topológica determinística de builds, Dijkstra com `std::priority_queue` min-heap e análise de impacto em cascata.
