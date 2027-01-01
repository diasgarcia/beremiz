# Módulo 11 — Vida Real: Grafos em Engenharia com C++20

Nos fundamentos, você modelou vértices numerados de `0` a `n - 1` em `std::vector<std::vector<int>>`. Em sistemas reais, os nós são **pacotes, tarefas de build, microserviços ou rotas de rede** identificados por strings, com arestas frequentemente **ponderadas** (latência, custo, tempo).

---

## 1. Mapeando grafos do domínio para a STL do C++20

| Necessidade real | Ferramenta C++20 | Header |
| --- | --- | --- |
| Vértices nomeados (`std::string`) | `std::unordered_map<std::string, std::vector<...>>` | `<unordered_map>` |
| Ordenação topológica determinística (desempate alfabético) | Kahn + `std::priority_queue<std::string, ..., std::greater<>>` | `<queue>` |
| Menor caminho com pesos não negativos (latência/custo) | **Dijkstra** com `std::priority_queue` min-heap | `<queue>` |
| Raio de impacto / propagação reversa de falhas | Grafo transposto (arestas invertidas) + BFS multi-origem | `<queue>` |
| Saída ordenada por chave para relatórios/APIs | `std::map<std::string, int>` | `<map>` |

---

## 2. Algoritmo de Dijkstra com min-heap em C++20

Quando as arestas têm **pesos não negativos** (ex.: latência em ms entre microserviços), a BFS simples não basta porque um caminho com mais saltos pode ter latência total menor.

O algoritmo de **Dijkstra** troca a `std::queue` por uma `std::priority_queue` min-heap ordenada pela menor distância acumulada:

```cpp
using Estado = std::pair<long long, std::string>;  // {distancia, no}
std::priority_queue<Estado, std::vector<Estado>, std::greater<Estado>> pq;
```

**Detalhe essencial (lazy deletion):** como `std::priority_queue` não suporta `decrease_key`, empilhamos uma nova entrada sempre que melhoramos `dist[v]` e ignoramos entradas obsoletas logo após o `pop`:

```cpp
const auto [d, u] = pq.top();
pq.pop();
if (d > dist[u]) {
    continue;  // entrada antiga já superada por um caminho melhor
}
```

---

## 3. Custos reais Big-O

| Algoritmo | Tempo | Espaço extra | Quando usar |
| --- | --- | --- | --- |
| BFS (sem peso) | O(V + E) | O(V) | Saltos mínimos, distância em hops, impacto em cascata |
| Kahn com `std::queue` | O(V + E) | O(V + E) | Qualquer ordem topológica válida |
| Kahn com min-heap | O((V + E) log V) | O(V + E) | Ordem topológica **determinística** (builds reprodutíveis) |
| Dijkstra com min-heap | O((V + E) log V) | O(V + E) | Menor caminho com **pesos >= 0** |

---

## 4. Armadilhas comuns em grafos de produção

1. **Esquecer o check `if (d > dist[u]) continue;` no Dijkstra:** processa o mesmo nó várias vezes e degrada o tempo para exponencial em grafos adversariais.
2. **Arestas com peso negativo no Dijkstra:** Dijkstra pressupõe pesos `>= 0` (para pesos negativos, usa-se Bellman-Ford).
3. **Inverter a direção das dependências:** em sistemas de build, se `app` depende de `lib`, a aresta topológica vai de `lib -> app` (`lib` deve compilar antes); já na análise de impacto de queda, se `db` cai, a falha se propaga no sentido `db -> servico_que_depende_de_db`.
4. **Ciclos silenciosos em configurações de usuário:** sempre verifique se o total de itens ordenados no Kahn é igual ao total de nós; caso contrário, reporte ciclo explícito.
