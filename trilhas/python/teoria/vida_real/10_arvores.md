# Vida Real — Módulo 10: Árvores (Python)

> **De `TreeNode` binário a hierarquias reais de produção**
>
> Nos fundamentos você dominou DFS, BFS, bottom-up e validação de invariantes sobre nós binários (`left` e `right`). Na engenharia do dia a dia, árvores raramente têm exatamente dois filhos — elas modelam **menus de categorias**, **árvores de regras e feature flags (AST)**, **estruturas de diretórios**, **DOM/JSON** e **organogramas**, usando árvores n-árias construídas com `dict`, `dataclasses`, `match/case` e `pathlib`.

Este guia apresenta os padrões idiomáticos do **Python 3.10+** para construir, percorrer e transformar dados hierárquicos em aplicações reais, com seus custos Big-O e armadilhas.

---

## 1. Mapa: Fundamentos → Engenharia em Python

| Padrão dos fundamentos | Equivalente idiomático na Vida Real | Observação prática |
| --- | --- | --- |
| `TreeNode(val, left, right)` | `@dataclass` com `filhos: list[No]` ou `dict` estruturado | Árvores n-árias com quantidade variável de filhos |
| Montar árvore na mão | Indexação em `dict[id, no]` + ligação por `pai_id` em `O(n)` | Evita buscas repetidas `O(n²)` em registros vindos do banco |
| Percurso pós-ordem (bottom-up) | Agregação recursiva (`sum(...)`) de tamanhos, custos ou permissões | Cada subárvore devolve seu resumo para o nó pai |
| Percurso pré-ordem (top-down) | Propagação de caminho (`PurePosixPath / nome`) ou contexto de avaliação | Ideal para caminhos de arquivos, breadcrumbs e escopos |
| Cadeia de `if/elif` em nós de AST | Structural Pattern Matching (`match no: case ...`) | Python 3.10+; legível e expressivo para interpretadores e regras |
| Busca em largura (`deque`) | `collections.deque` para nível de menu ou descoberta rasa | `popleft()` sempre `O(1)` |

---

## 2. Padrões essenciais da biblioteca padrão

### 2.1 Construir árvore a partir de registros planos (`dict` + `defaultdict`)

Bancos relacionais armazenam hierarquias como linhas planas com `(id, nome, pai_id)`. A forma ingênua procura os filhos de cada nó varrendo a lista inteira (`O(n²)`). A forma idiomática faz **duas passadas `O(n)`** usando um dicionário índice:

```python
def montar_menu(registros: list[dict[str, object]]) -> list[dict[str, object]]:
    nos: dict[int, dict[str, object]] = {
        int(reg["id"]): {"id": reg["id"], "nome": reg["nome"], "filhos": []}
        for reg in registros
    }
    raizes: list[dict[str, object]] = []

    for reg in registros:
        no = nos[int(reg["id"])]
        pai_id = reg["pai_id"]
        if pai_id is None:
            raizes.append(no)
        elif int(pai_id) in nos:
            nos[int(pai_id)]["filhos"].append(no)

    return raizes
```

Note que cada `no` é o **mesmo objeto `dict`** em memória: anexar um filho a `nos[pai_id]["filhos"]` atualiza automaticamente toda a árvore, independentemente da ordem em que pais e filhos vieram do banco.

### 2.2 Avaliar AST / árvores de regras com `match/case`

Motores de busca, permissões e *feature flags* representam expressões booleanas como árvores (`AND`, `OR`, `NOT` nos nós internos e predicados nas folhas). Com `match/case` (Python 3.10+) aliado a `all()` e `any()` (que preservam curto-circuito):

```python
def avaliar(no: dict[str, object], contexto: dict[str, object]) -> bool:
    match no:
        case {"op": "AND", "filhos": list(filhos)}:
            return all(avaliar(filho, contexto) for filho in filhos)
        case {"op": "OR", "filhos": list(filhos)}:
            return any(avaliar(filho, contexto) for filho in filhos)
        case {"op": "NOT", "filho": dict(filho)}:
            return not avaliar(filho, contexto)
        case {"op": "EQ", "campo": str(campo), "valor": esperado}:
            return contexto.get(campo) == esperado
        case _:
            raise ValueError(f"Nó de regra desconhecido: {no}")
```

`all()` para no primeiro `False` e `any()` para no primeiro `True` — exatamente o curto-circuito que evita avaliar ramos desnecessários.

### 2.3 Caminhos hierárquicos com `pathlib` (`PurePosixPath` / `Path`)

Evite concatenar caminhos com `"/"` na mão (`base + "/" + nome` facilmente gera `"//"` ou barras duplicadas). Use `pathlib`:

```python
from pathlib import PurePosixPath

caminho_raiz = PurePosixPath("/")
arquivo = caminho_raiz / "var" / "log" / "app.log"
print(str(arquivo))  # /var/log/app.log
```

Em disco real, `Path.rglob("*")` percorre a árvore de diretórios de forma preguiçosa (*generator*); em representações em memória (JSON de auditoria, S3, inventário de storage), `PurePosixPath` mantém a semântica de caminhos limpa e portável entre Windows e Linux.

### 2.4 Modelagem tipada com `dataclasses`

Quando os nós da árvore têm campos fixos, `@dataclass` evita erros de digitação em chaves de dicionário:

```python
from dataclasses import dataclass, field


@dataclass
class Categoria:
    id: int
    nome: str
    filhos: list[Categoria] = field(default_factory=list)
```

Use sempre `field(default_factory=list)` — nunca `filhos: list[Categoria] = []`, que compartilharia a mesma lista entre todas as instâncias!

---

## 3. Custo real (`Big-O`) por baixo dos panos

| Operação | Tempo | Espaço extra | Por quê |
| --- | --- | --- | --- |
| Construir árvore de `n` registros com `dict` | `O(n)` | `O(n)` | Duas passadas lineares + lookup `O(1)` no `dict` |
| Construir árvore filtrando `registros` a cada nó | **`O(n²)`** | `O(n)` | Cada nó varre a lista completa buscando filhos |
| Avaliar AST booleana (`all`/`any` + `match/case`) | `O(n)` pior caso | `O(h)` | Cada nó é visitado no máximo uma vez; curto-circuito pode parar antes |
| Agregar tamanhos de diretórios (pós-ordem) | `O(n)` | `O(h)` | Soma uma única vez na volta da recursão |
| Ordenar `k` arquivos grandes encontrados | `O(k log k)` | `O(k)` | Timsort da biblioteca padrão sobre o subconjunto filtrado |
| `PurePosixPath / nome` | `O(profundidade)` | `O(profundidade)` | Cria objeto imutável com os segmentos do caminho |

---

## 4. Armadilhas clássicas em árvores na Vida Real

1. **Assumir que o pai sempre aparece antes do filho no resultado SQL:** se você montar a árvore em uma única passada sem indexar todos os nós primeiro, filhos que chegarem antes do pai se perdem. Faça sempre em duas passadas (criar nós → ligar arestas).
2. **Registros órfãos ou ciclos nos dados do banco:** um `pai_id` pode apontar para um registro excluído (órfão) ou até para um descendente se o banco não tiver validação; sempre defina uma política clara para órfãos.
3. **Mutação compartilhada de objetos de entrada:** ao transformar registros em árvore, crie novos dicionários/objetos para não poluir os registros originais recebidos por quem chamou a função.
4. **Esquecer a identidade neutra de `AND` e `OR` vazios:** em Python, `all([])` é `True` e `any([])` é `False` — comportamento matematicamente consistente com lógica booleana, mas confirme sempre se o domínio espera isso.
5. **Argumento padrão mutável em `@dataclass` ou funções:** use `field(default_factory=list)` em dataclasses e `None` em funções.
6. **Profundidade extrema em dados não confiáveis:** se a árvore vier de entrada externa arbitrária e puder ter milhares de níveis, converta a travessia recursiva para uma pilha explícita (`list`) para nunca sofrer `RecursionError`.
