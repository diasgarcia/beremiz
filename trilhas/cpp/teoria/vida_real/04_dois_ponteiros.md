# Vida Real — Módulo 04: Algoritmos de Dois Ponteiros na STL C++20

Em projetos reais de C++20, muitos laços manuais de dois ponteiros já existem implementados, testados e vetorizados na biblioteca padrão (`<algorithm>` e `<span>`). Conhecer o algoritmo exato da STL elimina erros de off-by-one e comunica a intenção diretamente no código.

---

## 1. Particionamento e compactação in-place

### `std::stable_partition`
Reorganiza uma faixa colocando todos os elementos que satisfazem um predicado antes dos demais, **preservando a ordem relativa** de ambos os grupos.
Por exemplo, *Move Zeroes* em produção vira uma única expressão:

```cpp
std::stable_partition(nums.begin(), nums.end(), [](int x) { return x != 0; });
```

- **Complexidade:** O(n) quando há memória temporária disponível; O(n log n) com O(1) de espaço caso contrário.
- Quando a ordem relativa não importa, `std::partition` é sempre O(n) tempo e O(1) espaço.

### `std::remove_if` e `std::erase_if` (C++20)
Antes de C++20, filtrar elementos in-place exigia o idioma *erase-remove*:
```cpp
v.erase(std::remove_if(v.begin(), v.end(), predicado), v.end());
```
Em **C++20**, `std::erase_if(v, predicado)` encapsula exatamente o padrão de ponteiro leitura/escrita + `erase` em uma chamada limpa e O(n).

---

## 2. Deduplicação em sequências ordenadas: `std::unique`

`std::unique(first, last, pred)` compacta elementos **consecutivos** equivalentes usando dois ponteiros internos (leitura e escrita) e devolve o iterador para o novo fim lógico. Em seguida, basta truncar o vetor com `erase`:

```cpp
auto novo_fim = std::unique(lote.begin(), lote.end(), [](const auto& a, const auto& b) {
    return a.id == b.id;
});
lote.erase(novo_fim, lote.end());
```

- **Pré-requisito:** a faixa precisa estar ordenada pelo critério de equivalência (`std::sort` ou `std::stable_sort`).
- **Complexidade:** exatamente `n - 1` comparações — **O(n)** tempo e **O(1)** espaço.

---

## 3. Mesclagem e operações de conjunto em faixas ordenadas

- **`std::merge(a1, a2, b1, b2, out, comp)`**: funde duas sequências ordenadas em tempo **O(n + m)** com garantia de **estabilidade** (em empate, elementos da primeira faixa precedem os da segunda).
- **`std::inplace_merge(first, mid, last, comp)`**: funde duas metades adjacentes já ordenadas no mesmo contêiner.
- **`std::set_intersection` / `std::set_union` / `std::set_difference`**: executam varredura simultânea de dois ponteiros em faixas ordenadas em **O(n + m)**.

---

## 4. `std::span<const T>` (C++20): fatias sem cópia

Quando uma função lê uma sequência contígua (seja `std::vector`, `std::array`, subfatia ou buffer C), receber `std::span<const T>` evita cópias e desacopla a função do contêiner concreto:

```cpp
#include <span>

std::vector<Evento> mesclar(std::span<const Evento> a, std::span<const Evento> b);
```

`std::span` custa apenas dois campos (ponteiro + tamanho) e suporta `.subspan(offset, count)` em O(1).

---

## 5. Tabela de custos Big-O da STL

| Algoritmo | Tempo | Espaço extra | Estável? |
| --- | --- | --- | --- |
| `std::erase_if` / `std::remove_if` | O(n) | O(1) | Sim |
| `std::unique` | O(n) | O(1) | Sim (mantém o primeiro) |
| `std::partition` | O(n) | O(1) | Não |
| `std::stable_partition` | O(n) ou O(n log n) | O(n) ou O(1) | Sim |
| `std::merge` | O(n + m) | O(1) auxiliar (além da saída) | Sim |
| `std::set_intersection` | O(n + m) | O(1) auxiliar | Sim |
| `std::stable_sort` | O(n log n) | O(n) (ou O(n log² n) em O(1)) | Sim |

---

## 6. Práticas desta etapa

1. **Prática 01 — Fusão Estável de Logs Ordenados por Timestamp:** uso de `std::span` e `std::merge` preservando a ordem de origem em empates.
2. **Prática 02 — Compactação e Deduplicação de Fluxo ETL:** pipeline com `std::erase_if`, `std::stable_sort` e `std::unique` + `erase`.
3. **Prática 03 — Emparelhamento de Ofertas em Livro de Ordens:** combinação de `std::span`, `std::sort` e dois ponteiros convergentes entre compras e vendas dentro de um orçamento alvo.
