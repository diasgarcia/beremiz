# Vida Real — Módulo 03: HashMap e HashSet Idiomático em C++20

Depois de dominar as técnicas fundamentais de tabelas hash, na engenharia de software do dia a dia o foco passa a ser **expressividade, controle de alocações, escolha precisa do contêiner e garantias de complexidade da STL**.

Nesta etapa, toda a biblioteca padrão C++20 (`<algorithm>`, `<map>`, `<set>`, `<unordered_map>`, `<unordered_set>`, `<string_view>`) está liberada.

---

## 1. Inserção e atualização sem desperdício: `try_emplace` e `insert_or_assign`

Em código de produção, evitar construções temporárias desnecessárias faz diferença real:

- **`mapa.try_emplace(chave, args...)`** (C++17+): só constrói o valor se a chave **ainda não existir**. Diferente de `emplace`, não move nem destrói argumentos se a chave já estiver presente.
- **`mapa.insert_or_assign(chave, valor)`** (C++17+): insere se ausente ou sobrescreve se existente, sem exigir que o tipo do valor seja *default-constructible* (ao contrário de `operator[]`).

```cpp
std::unordered_map<std::string, long long> totais;
auto [it, inserido] = totais.try_emplace("livros", 0LL);
it->second += 4990;
```

---

## 2. Movendo nós sem realocar: `extract` e `merge`

Em C++17+, nós internos de mapas e conjuntos podem ser manipulados diretamente sem copiar chaves nem alocar memória no heap:

- **`extract(chave)`**: remove o nó do contêiner mantendo-o vivo em um *node handle*, permitindo inclusive alterar a chave e reinseri-lo sem cópia.
- **`destino.merge(origem)`**: transfere todos os elementos de `origem` cujas chaves não existem em `destino` apenas religando ponteiros internos (O(n) no total, sem realocação de nós).

---

## 3. Lookup heterogêneo transparente em C++20

Um problema clássico em `std::unordered_map<std::string, V>` é consultar com uma `std::string_view` ou literal `"chave"`: por padrão, C++ constrói uma `std::string` temporária (podendo alocar no heap) apenas para fazer a busca.

Desde C++20, `std::unordered_map` e `std::unordered_set` suportam **hash e igualdade transparentes** (`is_transparent`):

```cpp
struct StringHash {
    using is_transparent = void;

    std::size_t operator()(std::string_view sv) const noexcept {
        return std::hash<std::string_view>{}(sv);
    }
    std::size_t operator()(const std::string& s) const noexcept {
        return std::hash<std::string_view>{}(s);
    }
    std::size_t operator()(const char* s) const noexcept {
        return std::hash<std::string_view>{}(s);
    }
};

std::unordered_map<std::string, int, StringHash, std::equal_to<>> indice;
// Agora find(std::string_view) e contains("chave") NÃO alocam std::string!
```

Esse padrão é muito usado em índices invertidos, roteadores HTTP, caches e parsers de alta vazão.

---

## 4. `std::map` ordenado vs `std::unordered_map`

| Cenário de Engenharia | Melhor escolha | Por quê |
| --- | --- | --- |
| Relatório agrupado com saída ordenada por chave | `std::map` | Já mantém chaves em ordem crescente sem ordenação posterior |
| Busca por faixa de chaves (`lower_bound` / `upper_bound`) | `std::map` | Operações de intervalo em O(log n) |
| Alta taxa de consultas pontuais por ID / token | `std::unordered_map` + `reserve()` | O(1) médio e menor número de comparações |
| Deduplicação + diferença de grandes lotes | `std::unordered_set` + `std::sort` | Inserção O(1) médio; ordenação final apenas dos resultados |
| Índice invertido com interseção de listas de IDs | `unordered_map<string, set<int>>` + `std::set_intersection` | Busca de tag em O(1) médio e interseção linear O(a + b) |

---

## 5. Tabela de custos Big-O da STL

| Operação | Complexidade garantida |
| --- | --- |
| `unordered_map::find` / `contains` / `try_emplace` | O(1) médio, O(n) pior caso |
| `unordered_map::reserve(n)` | O(n) médio (evita rehashes futuros) |
| `map::find` / `try_emplace` / `lower_bound` | O(log n) pior caso |
| `std::set_intersection` (em faixas ordenadas) | No máximo `2 * (n + m) - 1` comparações — O(n + m) |
| `std::sort` | O(n log n) |

---

## 6. Práticas desta etapa

1. **Prática 01 — Faturamento por Categoria de Pedidos:** agregação de pedidos filtrados por status usando `std::map` e `try_emplace`.
2. **Prática 02 — Reconciliação de Pagamentos por Idempotency-Key:** deduplicação e diferença simétrica entre banco interno e gateway de pagamento usando `std::unordered_set`, `contains()` e `std::sort`.
3. **Prática 03 — Índice Invertido de Busca por Tags:** catálogo de documentos indexado com hash transparente C++20 (`StringHash` + `std::equal_to<>`), `std::set<int>` e `std::set_intersection`.
