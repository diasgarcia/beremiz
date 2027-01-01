# Módulo 09 — Vida Real: Listas Encadeadas na STL do C++20

No modo **fundamentos**, você manipulou `ListNode*` manualmente para dominar ponteiros, nó sentinela, inversão in-place, Floyd e janela fixa. Em produção com C++20, raramente você escreve ponteiros crus de lista encadeada: a biblioteca padrão oferece contêineres prontos e seguros, mas escolher **quando** usá-los exige entender hardware e localidade de cache.

---

## 1. De ponteiros manuais para a STL

| Padrão dos Fundamentos | Recurso na STL (C++20) | Header |
| --- | --- | --- |
| Lista duplamente encadeada | `std::list<T>` | `<list>` |
| Lista simplesmente encadeada (menor sobrecarga de memória) | `std::forward_list<T>` | `<forward_list>` |
| Mover nó/faixa entre listas ou para o topo sem realocar | `lista.splice(pos, outra, it)` | `<list>` |
| Fila dupla com bom uso de cache | `std::deque<T>` | `<deque>` |
| Sequência contígua (padrão em 95% dos casos) | `std::vector<T>` | `<vector>` |

---

## 2. O superpoder real de `std::list`: `splice` em O(1) + estabilidade de iteradores

Por que `std::list` ainda existe em C++ moderno apesar de `std::vector` ser mais rápido em quase todas as varreduras?

1. **Estabilidade de iteradores e referências:** inserir ou mover nós em `std::list` **nunca invalida iteradores** para os outros elementos (ao contrário de `std::vector`, que invalida tudo ao realocar).
2. **`splice` em O(1) sem cópia nem alocação:** `lista.splice(lista.begin(), lista, it)` apenas religa ponteiros internos para mover o nó apontado por `it` para o início da lista em tempo constante.

É exatamente essa combinação (`std::unordered_map<Chave, std::list<Item>::iterator>` + `std::list::splice`) que viabiliza um **Cache LRU em O(1)** ou uma **fila com promoção/cancelamento em O(1)** sem ponteiros crus!

```cpp
// Move o nó apontado por 'it' para a frente da lista em O(1), sem copiar nem alocar
ordem.splice(ordem.begin(), ordem, it);
```

---

## 3. Custo real Big-O e localidade de cache

| Operação | `std::vector<T>` | `std::deque<T>` | `std::list<T>` | `std::forward_list<T>` |
| --- | --- | --- | --- | --- |
| Acesso por índice `[i]` | O(1) | O(1) | O(n) | O(n) |
| Inserir/remover no início | O(n) | O(1) | O(1) | O(1) |
| Inserir/remover no fim | O(1) amort. | O(1) | O(1) | O(n) |
| Inserir/remover dado iterador | O(n) | O(n) | O(1) | O(1) (`insert_after`) |
| Mover nó (`splice`) | — | — | O(1) | O(1) (`splice_after`) |
| Estabilidade de iteradores | Não | Parcial | **Sim** | **Sim** |
| Localidade de cache (L1/L2) | Excelente | Boa | Ruim (pointer chasing) | Ruim |

### Quando NÃO usar `std::list`
Se você não precisa de **estabilidade de iteradores** ou **remoção/movimento no meio em O(1) a partir de um iterador já salvo**, prefira `std::vector` (ou `std::deque` para inserções nas duas pontas). Um `std::vector` contíguo aproveita o *prefetcher* da CPU e frequentemente vence `std::list` mesmo quando a complexidade teórica de inserção é pior para `n` pequeno/médio.

---

## 4. Armadilhas comuns com `std::list` em C++

1. **`std::list::erase(it)` invalida `it`:** sempre capture o iterador retornado (`it = lista.erase(it);`) se continuar iterando.
2. **Playlist circular com iteradores:** ao avançar `++it`, se chegar em `lista.end()`, dê a volta para `lista.begin()`; ao voltar `--it`, se `it == lista.begin()`, vá primeiro para `lista.end()` e depois `--it`.
3. **Remover o elemento atual de uma `std::list` vazia:** sempre verifique `lista.empty()` antes de desreferenciar `*atual`.
4. **Cuidado com `splice` de uma lista para ela mesma:** passar `it` como destino e origem (`splice(it, lista, it)`) é seguro (no-op), mas remover o iterador do mapa exige apagar a chave antes de `pop_back()`.
