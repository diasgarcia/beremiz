# Módulo 01 — Vida Real: Arrays e Loops com STL C++20

Depois de dominar os laços manuais no modo `fundamentos`, esta etapa libera a biblioteca padrão do C++20 (`<algorithm>`, `<numeric>` e `<ranges>`). O objetivo não é esquecer o custo por baixo dos panos, mas **expressar intenção com clareza**, reduzir bugs de índice e escolher o algoritmo certo sabendo exatamente sua complexidade.

---

## 1. Mapa: do laço manual para a STL C++20

| Padrão manual (`fundamentos`) | Idioma STL C++20 (`vida_real`) | Cabeçalho | Custo garantido |
| --- | --- | --- | --- |
| Acumular soma / produto | `std::accumulate(v.begin(), v.end(), 0LL)` | `<numeric>` | O(n) tempo, O(1) espaço |
| Contar com condição | `std::ranges::count_if(v, pred)` | `<algorithm>` | O(n) tempo, O(1) espaço |
| Maior e menor em uma passada | `std::ranges::minmax_element(v)` | `<algorithm>` | O(n) tempo (~1.5n comparações), O(1) espaço |
| Maior ou menor isolado | `std::ranges::max_element(v)` / `min_element(v)` | `<algorithm>` | O(n) tempo, O(1) espaço |
| Verificar existência | `std::ranges::any_of(v, pred)` / `std::ranges::find(v, x)` | `<algorithm>` | O(n) tempo com *short-circuit*, O(1) espaço |
| Construir vetor transformado | `std::ranges::transform(v, std::back_inserter(out), fn)` | `<algorithm>` + `<iterator>` | O(n) tempo, O(n) espaço |
| Filtrar elementos | `std::ranges::copy_if(v, std::back_inserter(out), pred)` | `<algorithm>` + `<iterator>` | O(n) tempo, O(n) espaço |
| Soma de prefixo | `std::partial_sum(v.begin(), v.end(), out.begin())` | `<numeric>` | O(n) tempo, O(n) espaço |
| Pipeline preguiçoso (*lazy*) | `v \| std::views::filter(p) \| std::views::transform(f)` | `<ranges>` | O(1) para montar a view; O(n) ao percorrer |

---

## 2. Exemplos idiomáticos em C++20

### 2.1 Soma segura com `std::accumulate`

```cpp
#include <numeric>
#include <vector>

long long soma_segura(const std::vector<int>& valores) {
    // O valor inicial 0LL força acumulação em long long!
    return std::accumulate(valores.begin(), valores.end(), 0LL);
}
```

Também é possível passar uma função binária (lambda) para projetar structs ou aplicar filtros inline:

```cpp
long long total_positivos = std::accumulate(
    valores.begin(), valores.end(), 0LL,
    [](long long acc, int x) { return x > 0 ? acc + x : acc; }
);
```

### 2.2 `std::partial_sum` para somas acumuladas

```cpp
#include <numeric>
#include <vector>

std::vector<long long> somas_prefixo(const std::vector<long long>& v) {
    std::vector<long long> res(v.size());
    std::partial_sum(v.begin(), v.end(), res.begin());
    return res;
}
```

### 2.3 `std::ranges::minmax_element` e `std::ranges::count_if`

```cpp
#include <algorithm>
#include <vector>

// Sempre cheque v.empty() antes de desreferenciar os iteradores!
if (!latencias.empty()) {
    auto [it_min, it_max] = std::ranges::minmax_element(latencias);
    int minima = *it_min;
    int maxima = *it_max;
    auto violacoes = std::ranges::count_if(latencias, [&](int ms) {
        return ms > limite_sla;
    });
}
```

### 2.4 Views preguiçosas com `<ranges>`

Views (`std::views::filter`, `std::views::transform`) **não alocam um vetor intermediário**: cada elemento é filtrado e transformado sob demanda durante a iteração.

```cpp
#include <ranges>
#include <vector>

auto receitas = lancamentos | std::views::filter([](long long x) { return x > 0; });
long long total = 0;
for (long long r : receitas) {
    total += r;
}
```

---

## 3. Armadilhas clássicas da STL em C++20

1. **Overflow silencioso em `std::accumulate(..., 0)`:**
   O tipo do acumulador é deduzido do **terceiro argumento**. Se você passar `0` (`int`) para somar um `std::vector<long long>` ou muitos `int`s grandes, o resultado vai estourar 32 bits! Sempre use `0LL` para somas inteiras amplas ou `0.0` para ponto flutuante.
2. **Desreferenciar iterador `end()` em vetor vazio:**
   `std::ranges::max_element(v)` e `std::ranges::minmax_element(v)` devolvem `v.end()` quando `v.empty()`. Desreferenciar `*it` sem checar causa comportamento indefinido (*Undefined Behavior*).
3. **Underflow de `std::size_t`:**
   `v.size() - 1` em vetor vazio continua perigoso mesmo com STL. Prefira iteradores, `std::ranges` ou `std::ssize(v)` (introduzido no C++20, devolve `std::ptrdiff_t` com sinal!).
4. **`std::ranges::count_if` devolve `std::ptrdiff_t`:**
   Faça `static_cast<int>` (ou guarde em `long long`) ao converter para evitar warnings de narrowing com `-Wall -Wextra`.
5. **Múltiplas passadas vs uma passada:**
   Chamar `accumulate`, `count_if` e `minmax_element` em sequência faz 3 passadas O(n) — ainda é O(n) e costuma ser mais legível e amigável ao cache do que um loop gigante com cinco responsabilidades. Só funda em uma passada manual se um *profiler* provar gargalo de banda de memória.

---

## 4. Quando ainda preferir o laço manual?

- Quando há **múltiplas saídas acopladas** em um fluxo de dados de leitura única (streaming) ou janela móvel com estado complexo.
- Quando precisa comparar **vizinhos ou índices relativos** com lógica condicional específica (`i` e `i - 1`, matrizes com saltos irregulares).
- Quando a condição de parada antecipada depende de um acumulador mutável (ex.: parar assim que o orçamento acabar).

---

> *"Conhecer a fórmula pronta não dispensa entender a conta — mas depois de entender a conta, a fórmula certa poupa erros e revela a estrutura do problema."* — Beremiz
