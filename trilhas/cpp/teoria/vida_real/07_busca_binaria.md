# Módulo 07 — Busca Binária na Vida Real (C++20)

Com os fundamentos de busca binária dominados na mão, chegou a hora de usar o arsenal da biblioteca padrão `<algorithm>` e `<ranges>` do C++20. No código de produção, reescrever busca binária do zero para consultas padrão aumenta o risco de erros *off-by-one* e reduz a legibilidade.

---

## 1. Mapa: do laço manual à STL C++20

| Padrão manual (`fundamentos`) | Equivalente idiomático em C++20 | Retorno |
| --- | --- | --- |
| Verificar se `alvo` existe | `std::binary_search(begin, end, alvo)` | `bool` |
| Primeiro índice com `v[i] >= alvo` | `std::lower_bound(begin, end, alvo)` | iterador |
| Primeiro índice com `v[i] > alvo` | `std::upper_bound(begin, end, alvo)` | iterador |
| Primeira e última ocorrência juntas | `std::equal_range(begin, end, alvo)` | `std::pair<It, It>` |
| Primeiro ponto onde predicado vira `false` | `std::partition_point(begin, end, pred)` | iterador |
| Busca por campo de struct/par | `std::ranges::lower_bound(v, alvo, {}, &Item::chave)` | iterador |

### Convertendo iterador para índice com segurança

```cpp
auto it = std::lower_bound(v.begin(), v.end(), alvo);
int indice = static_cast<int>(std::distance(v.begin(), it));
// ou, para std::vector (RandomAccessIterator):
int indice_direto = static_cast<int>(it - v.begin());
```

Se `it == v.end()`, nenhum elemento satisfez a condição.

---

## 2. Projeções com `std::ranges` (C++20)

Antes do C++20, buscar um objeto por um de seus campos exigia criar um comparador customizado verboso. Com `<algorithm>` + `std::ranges`, basta passar uma **projeção**:

```cpp
#include <algorithm>
#include <utility>
#include <vector>

// Tabela ordenada por peso máximo: {peso_max, tarifa}
auto it = std::ranges::lower_bound(
    tabela,
    peso_gramas,
    {},
    &std::pair<int, int>::first
);
```

- O comparador `{}` usa `std::ranges::less{}` por padrão.
- A projeção `&std::pair<int, int>::first` extrai automaticamente o primeiro campo de cada elemento antes de comparar.

---

## 3. `std::partition_point`: busca binária para qualquer predicado monotônico

`std::partition_point(begin, end, pred)` assume que todos os elementos que satisfazem `pred` vêm antes de todos os que não satisfazem (`true, true, ..., true, false, false, ...`) e devolve o iterador para o **primeiro elemento onde `pred(x)` é `false`**.

É a ferramenta exata para cenários tipo `git bisect` sobre coleções em memória:

```cpp
auto it = std::partition_point(
    status_builds.begin(),
    status_builds.end(),
    [](bool passou) { return passou; }
);
```

---

## 4. Complexidade real e armadilhas da STL

| Algoritmo | Comparações | Avanços de iterador (Random Access) | Avanços de iterador (`std::list` / `std::set`) |
| --- | --- | --- | --- |
| `std::lower_bound` | `O(log n)` | `O(log n)` | **`O(n)`!** |
| `std::upper_bound` | `O(log n)` | `O(log n)` | **`O(n)`!** |
| `std::equal_range` | `O(log n)` | `O(log n)` | **`O(n)`!** |
| `std::binary_search` | `O(log n)` | `O(log n)` | **`O(n)`!** |
| `std::partition_point` | `O(log n)` | `O(log n)` | **`O(n)`!** |

### Armadilhas importantes em produção

1. **Iterador não-*random-access*:** chamar `std::lower_bound` em um `std::list` ou `std::set` faz `O(log n)` comparações, mas `O(n)` passos de `std::advance` para achar o meio! Em `std::set`/`std::map`, use sempre os **métodos membros** `s.lower_bound(x)` e `m.upper_bound(x)` que navegam direto na árvore em `O(log n)`.
2. **Entrada não ordenada:** a STL **não valida** se o intervalo está ordenado (por custo de performance). Passar um vetor desordenado produz resultados silenciosamente errados.
3. **`std::binary_search` não retorna posição:** ele só responde `true`/`false`. Se você precisa do valor ou do índice, use `std::lower_bound` e verifique `it != v.end() && *it == alvo`.
4. **Comparador inconsistente:** se você ordenou com `std::greater<>`, a busca binária também precisa receber `std::greater<>`.

---

## 5. Quando ainda preferir busca binária manual?

Mesmo em código de produção em C++20, a busca binária manual continua sendo a melhor escolha em dois casos:
- **Busca no espaço de respostas** (ex.: minimizar taxa, capacidade ou tempo em um intervalo numérico `[1, 10^12]` sem materializar um vetor).
- **Estruturas com ordem parcial ou rotacionada** (ex.: pico em vetor bitônico ou array rotacionado), onde o critério depende da comparação entre `v[meio]` e os limites dinâmicos `v[esq]`/`v[dir]`.
