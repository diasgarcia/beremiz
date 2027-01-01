# Vida Real — Módulo 05: Janela Deslizante em C++20

Nesta etapa opcional, todas as restrições de biblioteca padrão são liberadas. O foco agora é combinar a intuição de janela deslizante com os recursos idiomáticos do **C++20** para construir utilitários próximos do dia a dia de engenharia: séries temporais, limitadores de taxa (*rate limiters*) e monitoramento de logs em streaming.

---

## 1. Ferramentas do C++20 para janelas em produção

### 1.1 `std::span<const T>` (C++20 — `<span>`)
Uma visão leve e sem cópia (*non-owning view*) sobre qualquer sequência contígua (`std::vector`, `std::array`, array C ou fatia `.subspan(inicio, tamanho)`):

```cpp
#include <span>

double soma_fatia(std::span<const double> fatia) {
    return std::accumulate(fatia.begin(), fatia.end(), 0.0);
}
```

- **Por que usar em vez de `const std::vector<T>&`?** Aceita `std::vector`, `std::array` e sub-intervalos sem alocar memória nem copiar dados.
- **Custo:** construir e fatiar com `.subspan(pos, count)` é **O(1)** (apenas ponteiro + tamanho).

### 1.2 `std::deque<T>` (`<deque>`)
Fila de duas pontas alocada em blocos fixos, ideal para janelas deslizantes em **streaming** onde elementos entram por trás (`push_back`) e expiram pela frente (`pop_front`):

```cpp
#include <deque>

std::deque<long long> janela;
janela.push_back(timestamp_atual);
while (!janela.empty() && janela.front() < timestamp_atual - janela_ms) {
    janela.pop_front();
}
```

- **Por que não usar `std::vector::erase(v.begin())`?** Remover do início de um `std::vector` desloca todos os elementos restantes (**O(k)** por remoção → **O(n·k)** no total). Com `std::deque`, `push_back` e `pop_front` são **O(1)** amortizado.

### 1.3 `std::array<T, N>` e buffers circulares
Quando a janela tem tamanho máximo fixo conhecido em tempo de compilação (ex.: últimos 60 segundos de telemetria), um buffer circular sobre `std::array<T, N>` evita qualquer alocação no heap:

```cpp
std::array<double, 60> anel{};
std::size_t pos = 0;
// ao inserir novo valor:
soma -= anel[pos];
anel[pos] = novo_valor;
soma += novo_valor;
pos = (pos + 1) % anel.size();
```

### 1.4 `std::unordered_map<Chave, std::deque<long long>>`
Combinação padrão em sistemas de **rate limiting por usuário ou por chave de API**: cada usuário tem sua própria janela temporal independente, atualizada sob demanda a cada requisição.

---

## 2. Tabela de custos Big-O na STL

| Operação / Recurso | Custo de Tempo | Espaço Extra | Observação |
| --- | --- | --- | --- |
| `std::span::subspan(pos, n)` | O(1) | O(1) | Apenas aritmética de ponteiro |
| `std::accumulate(first, last, init)` | O(k) | O(1) | Ótimo para inicializar a 1ª janela; não chame a cada passo! |
| `std::deque::push_back` / `pop_front` | O(1) amortizado | O(k) | Cada evento entra e sai no máximo 1 vez |
| `std::unordered_map::operator[]` | O(1) médio | O(u) | `u` = quantidade de chaves distintas |
| Buffer circular em `std::array<T, N>` | O(1) exato | O(N) fixo | Zero alocações no heap |

---

## 3. Armadilhas comuns no mundo real

1. **Chamar `std::accumulate` dentro do loop da janela:** usar `<numeric>` para montar a primeira janela é limpo e O(k), mas chamar `std::accumulate` em cada posição transforma O(n) em **O(n·k)**.
2. **Erro acumulado em ponto flutuante (`double`):** em streams muito longos (milhões de amostras), somar e subtrair `double` repetidamente pode acumular pequenos erros de arredondamento. Em finanças, use inteiros (centavos em `long long`); em métricas científicas longas, faça recálculo periódico ou use soma compensada de Kahan.
3. **Limites abertos vs fechados em timestamps:** deixe explícito no contrato se uma janela de `1000 ms` contém `[t - 1000, t]` (fechada nas duas pontas) ou `(t - 1000, t]` (exclusiva no início). Um erro de `<` vs `<=` causa bugs sutis em rate limiters.
4. **Crescimento de memória em `unordered_map`:** em produção, chaves inativas precisam de expiração periódica (TTL) para não vazar memória.

---

## 4. Práticas deste módulo

1. **Prática 01 — Média Móvel de Séries Temporais (`pratica_01.cpp`):** usa `std::span<const double>` e `std::accumulate` na janela inicial com atualização incremental em O(n).
2. **Prática 02 — Rate Limiter de Janela Deslizante por Usuário (`pratica_02.cpp`):** usa `std::unordered_map<std::string, std::deque<long long>>` para aplicar cota por usuário em janelas móveis de tempo.
3. **Prática 03 — Pico de Erros em Stream de Eventos (`pratica_03.cpp`):** usa `std::deque<long long>` para detectar a janela com maior concentração de falhas em um fluxo cronológico de logs.
