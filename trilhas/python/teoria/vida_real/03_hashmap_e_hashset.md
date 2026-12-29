# Vida Real — Módulo 03: HashMap e HashSet (Python)

> **De `dict` e `set` manuais ao ecossistema de coleções hash da biblioteca padrão**
>
> Nos fundamentos você manipulou `dict` e `set` diretamente — contando frequências com `.get(k, 0) + 1`, construindo chaves canônicas sem ordenação, protegendo índices em passagem única e combinando prefixos com mapas — para entender o custo exato de cada tabela hash. Agora, no modo Vida Real, todas as ferramentas idiomáticas de `collections`, operadores de conjunto e utilitários de agrupamento estão liberados.

Este guia mostra como substituir boilerplate repetitivo em Python por `collections.Counter`, `collections.defaultdict`, `dict.setdefault`, operadores de conjunto (`|`, `&`, `-`, `^`) e `itertools.groupby`, destacando o custo Big-O real e as armadilhas clássicas em produção.

---

## 1. Mapa: Fundamentos → Biblioteca Padrão (Python)

| Padrão que você fez na mão | Recurso idiomático em Python | Observação rápida |
| --- | --- | --- |
| Contar frequências com `d[k] = d.get(k, 0) + 1` | `collections.Counter(iteravel)` | Traz `.most_common(k)` e aritmética (`+`, `-`, `&`) |
| Agrupar itens em listas (`if k not in d: d[k] = []`) | `collections.defaultdict(list)` ou `d.setdefault(k, []).append(v)` | `defaultdict` evita `KeyError` em contadores e agrupamentos |
| Agrupar itens únicos por chave | `collections.defaultdict(set)` | Ideal para índices invertidos e grafos de adjacência |
| União, interseção, diferença e diferença simétrica | `a \| b`, `a & b`, `a - b`, `a ^ b` | Legível, expressivo e executado em C |
| Mesclar dois dicionários criando um novo | `d1 \| d2` (Python 3.9+) | Chaves de `d2` sobrescrevem as de `d1` sem mutar `d1` |
| Transformar/filtrar dicionários e conjuntos | `{k: v for ...}` / `{x for ...}` | Dict/set comprehensions em uma passada |
| Agrupar corridas consecutivas já ordenadas | `itertools.groupby(dados, key=...)` | Só agrupa elementos **adjacentes** — exige ordenação prévia |

---

## 2. Comandos essenciais com exemplos curtos

### 2.1 `collections.Counter`

```python
from collections import Counter

requisicoes = ["req-1", "req-2", "req-1", "req-3", "req-1"]
contagem = Counter(requisicoes)

print(contagem["req-1"])          # 3
print(contagem["inexistente"])    # 0 (não levanta KeyError!)
duplicadas = [k for k, v in contagem.items() if v > 1]  # ["req-1"]
top_2 = contagem.most_common(2)   # [("req-1", 3), ("req-2", 1)]
```

### 2.2 `collections.defaultdict` e `dict.setdefault`

```python
from collections import defaultdict

# Agrupamento limpo sem checar "if chave not in mapa"
por_categoria: defaultdict[str, list[str]] = defaultdict(list)
for categoria, sku in [("livros", "A1"), ("jogos", "B2"), ("livros", "A3")]:
    por_categoria[categoria].append(sku)

# Alternativa em dict comum (sem importar defaultdict)
grupos: dict[str, list[str]] = {}
for categoria, sku in [("livros", "A1"), ("livros", "A3")]:
    grupos.setdefault(categoria, []).append(sku)
```

### 2.3 Operadores de conjunto (`|`, `&`, `-`, `^`)

Reconciliar IDs entre dois sistemas (por exemplo, banco de dados local vs gateway de pagamento) fica direto e declarativo:

```python
banco = {"tx-1", "tx-2", "tx-3"}
gateway = {"tx-2", "tx-3", "tx-4"}

conciliados = banco & gateway      # {"tx-2", "tx-3"} (interseção)
somente_banco = banco - gateway    # {"tx-1"}         (diferença)
somente_gateway = gateway - banco  # {"tx-4"}         (diferença)
todos = banco | gateway            # {"tx-1", "tx-2", "tx-3", "tx-4"} (união)
divergentes = banco ^ gateway      # {"tx-1", "tx-4"} (diferença simétrica)
```

### 2.4 `itertools.groupby` (atenção à ordenação!)

`itertools.groupby` **não** usa tabela hash: ele só agrupa elementos **consecutivos** com a mesma chave. Se os dados não estiverem ordenados pela chave, itens com a mesma chave separados no meio viram grupos diferentes!

```python
from itertools import groupby

registros = [("livros", 50), ("jogos", 100), ("livros", 30)]
ordenados = sorted(registros, key=lambda item: item[0])
totais = {
    categoria: sum(valor for _, valor in grupo)
    for categoria, grupo in groupby(ordenados, key=lambda item: item[0])
}
# {"jogos": 100, "livros": 80}
```

Quando a entrada não precisa sair ordenada, `defaultdict(int)` resolve em `O(n)` sem pagar o `O(n log n)` do `sorted`.

---

## 3. Custo real (`Big-O`) por baixo dos panos

| Operação | Tempo médio | Espaço extra | Por quê? |
| --- | --- | --- | --- |
| `Counter(iteravel)` | `O(n)` | `O(k)` | Uma passada inserindo `k` chaves distintas |
| `counter.most_common(m)` | `O(k log m)` (ou `O(k log k)` se `m` omitido) | `O(m)` | Usa heap (`heapq.nlargest`) quando `m` é pequeno |
| `defaultdict` acesso / inserção | `O(1)` | `O(1)` | Mesmo hash table do `dict` nativo |
| `a & b` (interseção) | `O(min(len(a), len(b)))` | `O(min(len(a), len(b)))` | Itera sobre o menor conjunto consultando o maior |
| `a - b` (diferença) | `O(len(a))` | `O(len(a))` | Consulta cada elemento de `a` em `b` |
| `a \| b` (união) | `O(len(a) + len(b))` | `O(len(a) + len(b))` | Copia ambos os conjuntos |
| `sorted(...) + itertools.groupby` | `O(n log n)` | `O(n)` | Dominado pela ordenação prévia |

---

## 4. Armadilhas clássicas da biblioteca padrão

1. **Ler uma chave inexistente em `defaultdict` CRIA a chave!** Fazer `if mapa[chave]:` em um `defaultdict(list)` insere `chave: []` silenciosamente, inflando a memória e poluindo `len(mapa)` e `mapa.keys()`. Para apenas consultar sem criar, use `chave in mapa` ou `mapa.get(chave)` — e converta para `dict` comum ao devolver de funções públicas.
2. **Esquecer que `itertools.groupby` só agrupa itens adjacentes:** usar `groupby` em uma lista não ordenada produz grupos duplicados e quebrados. Se você só precisa agrupar por chave, `defaultdict` é `O(n)` e dispensa ordenação.
3. **`setdefault(k, calculo_caro())` avalia o argumento padrão sempre:** mesmo quando `k` já existe no dicionário, Python avalia a expressão passada como segundo argumento antes de chamar `setdefault`. Para listas vazias (`[]`) o custo é mínimo, mas nunca passe uma chamada pesada ali.
4. **Confiar na ordem de iteração de `set` em saídas determinísticas:** `set` não garante ordem estável entre execuções (por causa do *hash randomization* do Python). Ao devolver listas originadas de conjuntos para APIs, relatórios ou testes, ordene com `sorted(...)` quando a ordem de saída importar.
5. **Modificar um `dict` ou `set` enquanto itera sobre ele:** adicionar ou remover chaves durante `for k in mapa:` levanta `RuntimeError: dictionary changed size during iteration`. Itere sobre `list(mapa)` ou construa um novo dicionário via comprehension.

---

## 5. Quando ainda vale manter `dict` ou `set` explícitos na Vida Real?

- **Interfaces públicas e retornos de função:** devolva sempre `dict` comum (não `defaultdict`), evitando que quem consome o retorno crie chaves acidentalmente ao ler.
- **Lógica com validação ou bijeção:** quando uma chave ausente ou conflitante representa erro de negócio (ex.: verificar idempotência estrita ou esquema de dados), `if chave in mapa:` é mais seguro e explícito do que a criação automática do `defaultdict`.
- **Evitar `O(n log n)` desnecessário:** quando a ordenação não é exigida, prefira agrupar com `dict`/`defaultdict` em `O(n)` em vez de `sorted` + `itertools.groupby`.
