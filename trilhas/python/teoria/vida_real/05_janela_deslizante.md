# Vida Real — Módulo 05: Janela Deslizante (Python)

> **Da moldura manual aos buffers circulares e contadores da biblioteca padrão**
>
> Nos fundamentos você construiu janelas fixas e variáveis manipulando `esq`, `dir` e dicionários na mão para provar a complexidade `O(n)`. Em produção com Python — séries temporais, telemetria, rate limiting e streams de eventos — a biblioteca padrão oferece estruturas feitas sob medida para janelas móveis sem sacrificar a eficiência.

---

## 1. Mapa: Fundamentos → Biblioteca Padrão (Python)

| Padrão que você fez na mão | Recurso idiomático em Python | Observação rápida |
| --- | --- | --- |
| Buffer de janela fixa de tamanho `k` | `collections.deque(maxlen=k)` | Descarta o elemento mais antigo automaticamente em `O(1)` |
| Encolher fila de eventos expirados | `collections.deque` + `popleft()` | `popleft()` é `O(1)` (diferente de `list.pop(0)`, que é `O(n)`) |
| Preencher janela inicial de um iterador | `itertools.islice(iterador, k)` | Funciona com qualquer stream/generator sem indexação |
| Contar frequências dentro da janela | `collections.Counter` | Suporta incremento/decremento limpo e `most_common(1)` |
| Média aritmética em ponto flutuante | `statistics.fmean(janela)` | Mais rápida e precisa que `sum(x) / len(x)` em CPython |
| Agrupar janelas por chave (ex.: por usuário) | `collections.defaultdict(deque)` | Cria fila vazia sob demanda por usuário/serviço |

---

## 2. Recursos essenciais com exemplos curtos

### 2.1 `collections.deque(maxlen=k)` + `itertools.islice`

Um `deque` com `maxlen=k` funciona como um **buffer circular**: ao inserir um item com `append()` quando já há `k` elementos, o mais antigo da esquerda sai automaticamente em `O(1)`.

```python
from collections import deque
from itertools import islice
from statistics import fmean

def medias_moveis_pequenas(leituras: list[float], k: int) -> list[float]:
    if k <= 0 or k > len(leituras):
        return []
    it = iter(leituras)
    janela = deque(islice(it, k), maxlen=k)
    medias = [fmean(janela)]
    for valor in it:
        janela.append(valor)
        medias.append(fmean(janela))
    return medias
```

**Atenção à escala:** se `k` for pequeno e constante (ex.: 7 dias), `fmean(janela)` é excelente. Se `k` puder crescer proporcionalmente a `n`, mantenha `soma` incremental (`soma += valor - janela[0]`) antes do `janela.append(valor)` para continuar estritamente `O(n)`!

### 2.2 `collections.deque` + `defaultdict` para Rate Limiting por usuário

Em um *sliding window log* de API, cada usuário mantém apenas os timestamps aceitos dentro da janela `(agora - janela_s, agora]`:

```python
from collections import defaultdict, deque

historico: dict[str, deque[int]] = defaultdict(deque)

def permitir(usuario: str, agora: int, janela_s: int, limite: int) -> bool:
    fila = historico[usuario]
    corte = agora - janela_s
    while fila and fila[0] <= corte:
        fila.popleft()
    if len(fila) < limite:
        fila.append(agora)
        return True
    return False
```

Cada timestamp entra uma vez (`append`) e sai no máximo uma vez (`popleft`) — `O(1)` amortizado por requisição.

### 2.3 `collections.Counter` em streams com janela temporal

Quando cada evento traz uma categoria (ex.: código de erro HTTP), combinamos um `deque` para controlar quem entra/sai no tempo com um `Counter` para consultar rapidamente o erro predominante:

```python
from collections import Counter, deque

janela: deque[tuple[int, str]] = deque()
contagem: Counter[str] = Counter()

# Ao entrar (ts, codigo):
janela.append((ts, codigo))
contagem[codigo] += 1

# Ao expirar (ts_antigo, codigo_antigo):
_, codigo_antigo = janela.popleft()
contagem[codigo_antigo] -= 1
if contagem[codigo_antigo] == 0:
    del contagem[codigo_antigo]
```

Remover a chave quando a contagem zera mantém o `Counter` enxuto e evita que chaves zeradas poluam `len(contagem)` ou iterações.

---

## 3. Custo real (`Big-O`) por baixo dos panos

| Operação | Tempo | Espaço extra | Por quê? |
| --- | --- | --- | --- |
| `deque.append` / `deque.popleft` | `O(1)` | `O(1)` | Lista duplamente encadeada de blocos em C |
| `list.pop(0)` (anti-padrão!) | `O(n)` | `O(1)` | Desloca todos os elementos restantes na memória |
| `deque(maxlen=k)` | `O(1)` por inserção | `O(k)` | Armazena no máximo `k` referências |
| `itertools.islice(it, k)` | `O(k)` | `O(1)` | Consome exatamente `k` itens do iterador |
| `statistics.fmean(janela)` | `O(k)` | `O(1)` | Soma todos os `k` elementos em C com precisão estendida |
| `Counter[chave] += 1` | `O(1)` médio | `O(\|chaves\|)` | Tabela hash especializada |
| `Counter.most_common(1)` | `O(\|chaves\|)` | `O(1)` | Percorre todas as chaves distintas do contador |

---

## 4. Armadilhas clássicas da biblioteca padrão

1. **Usar `list.pop(0)` no lugar de `deque.popleft()`:** em um rate limiter sob carga, `pop(0)` transforma um código `O(n)` em `O(n²)`.
2. **Chamar `fmean(janela)` ou `sum(janela)` dentro do laço com `k` grande:** se `k = n / 2`, o custo vira `O(n²)`. Para `k` arbitrário, atualize `soma_atual` incrementalmente ao inserir/expirar do `deque`.
3. **Deixar contagens zeradas no `Counter`:** `contagem[c] -= 1` mantém `c: 0` no dicionário! Se depois você fizer `len(contagem)` ou `min(contagem)`, chaves zeradas ainda aparecem. Delete quando chegar a `0`.
4. **Confundir borda inclusiva e exclusiva em timestamps:** em rate limiting, defina claramente se `(t - janela, t]` (estritamente maior que `t - janela`) ou `[t - janela, t]` é o contrato — um `<` trocado por `<=` muda a decisão na fronteira exata.
5. **Comparar floats com `==` sem tolerância:** acumulação incremental de floats pode introduzir ruído de `1e-12`; arredonde apenas na apresentação ou compare com `delta`/`math.isclose` nos testes.

---

## 5. Quando manter a janela manual com índices `esq`/`dir`?

- **Entrada já está em memória (`list` ou `str`) e espaço extra precisa ser `O(1)`:** índices inteiros `esq` e `dir` não alocam `deque` nem copiam elementos.
- **Você precisa do índice exato de início/fim da janela** (como em busca de anagramas ou subarrays mínimos): trabalhar direto com índices `esq`/`dir` é mais direto e limpo do que empacotar tuplas `(indice, valor)` num `deque`.
- **Alta frequência com `k` variável grande:** atualização incremental em soma/contadores combinada com `deque` (para streams) ou `esq`/`dir` (para sequências indexáveis) entrega sempre `O(n)`.
