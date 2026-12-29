# Módulo 03 — HashMap e HashSet (Python)

> **Enigma de Abertura — O enigma do catálogo instantâneo**
>
> *"O enigma do catálogo instantâneo: trocar um pouco de memória por uma pergunta respondida em tempo constante transforma O(n²) em O(n)."*

Nos Módulos 01 e 02, toda vez que você precisava responder "este valor já apareceu antes?" ou "existe outro número que complete a soma?", só havia uma saída: percorrer a lista inteira outra vez — um laço dentro do outro, pagando `O(n²)` quando a entrada cresce. Imagine agora um bibliotecário que mantém um catálogo indexado onde o próprio nome do livro indica a prateleira exata: sem varrer corredor nenhum, ele descobre em **um único passo** se o exemplar existe e onde está.

Em Python, esse catálogo instantâneo tem dois nomes nativos: **`set`** (HashSet — guarda chaves únicas para consulta de pertinência em `O(1)` médio) e **`dict`** (HashMap — associa cada chave única a um valor em `O(1)` médio). O segredo do módulo inteiro é uma troca consciente: investir `O(n)` de memória extra para derrubar buscas repetidas de `O(n²)` para `O(n)`.

---

## 1. Como funciona uma tabela hash (intuição)

Por trás de um `set` ou `dict` existe um vetor interno de compartimentos (*buckets*) e uma **função de hash** que transforma uma chave imutável (como `int`, `str` ou `tuple` de imutáveis) em um índice desse vetor:

```python
print(hash("beremiz"))   # inteiro determinístico na sessão
print(hash((2, 0, 1)))   # tuplas de imutáveis são hasháveis
```

Pontos essenciais para trabalhar com `set` e `dict` em Python:

- **Busca, inserção e remoção são `O(1)` no caso médio** (e `O(n)` apenas em colisões extremas).
- **Chaves precisam ser imutáveis (hasháveis):** `int`, `str`, `float`, `bool` e `tuple` (contendo apenas elementos hasháveis) podem ser chaves de `dict` ou elementos de `set`. `list` e `dict` **não** podem (`TypeError: unhashable type`).
- **Atenção ao literal vazio:** `{}` cria um **`dict` vazio**, nunca um `set` vazio! Para criar um conjunto vazio, escreva sempre `set()`.
- **Ordem em `dict` vs `set`:** desde o Python 3.7, `dict` preserva a ordem de inserção das chaves; `set` **não** garante ordem de iteração.

```python
vistos: set[int] = set()       # conjunto vazio (NÃO use {})
contagem: dict[str, int] = {}  # dicionário vazio
```

---

## 2. Operações fundamentais de `set` e `dict`

### 2.1 `set` (HashSet)

```python
autorizados: set[int] = {101, 205, 309}

autorizados.add(412)          # O(1) médio — ignora se já existir
existe = 205 in autorizados   # O(1) médio — muito mais rápido que em list (O(n))
autorizados.discard(999)      # O(1) médio — não levanta erro se ausente
```

### 2.2 `dict` (HashMap)

```python
frequencias: dict[str, int] = {}

for item in ["a", "b", "a"]:
    frequencias[item] = frequencias.get(item, 0) + 1

# frequencias == {"a": 2, "b": 1}
print("a" in frequencias)       # True — verifica CHAVE em O(1)
print(frequencias.get("z", 0))  # 0 — leitura segura sem KeyError
```

Detalhes importantes:

- `chave in dicionario` consulta as **chaves** em `O(1)` (nunca faça `chave in list(dicionario.keys())`, pois converter para lista vira `O(n)`!).
- `dicionario.get(chave, padrao)` evita `KeyError` e deixa contagens bem mais limpas que `if chave in d: ... else: ...`.

---

## 3. Os padrões fundamentais do módulo

Cada padrão abaixo é uma competência atômica que aparece em dezenas de problemas clássicos de entrevistas e sistemas reais.

### 3.1 Pertinência em `O(1)` (`set`)

Sempre que você precisar checar repetidamente se elementos de uma coleção A pertencem a uma coleção B, converta B para `set` uma única vez (`O(m)`) e consulte cada elemento de A em `O(1)` (`O(n)`), totalizando `O(n + m)` em vez de `O(n × m)`:

```python
def contar_presentes(consultas: list[int], catalogo: list[int]) -> int:
    conjunto: set[int] = set(catalogo)
    total: int = 0
    for valor in consultas:
        if valor in conjunto:
            total += 1
    return total
```

### 3.2 Detecção de duplicados e interseção (`set`)

Enquanto percorre a entrada, consulte se o valor já está em `vistos`: se estiver, retorne `True` imediatamente (*early return*); caso contrário, adicione ao conjunto.

```python
def tem_duplicado(valores: list[int]) -> bool:
    vistos: set[int] = set()
    for valor in valores:
        if valor in vistos:
            return True
        vistos.add(valor)
    return False
```

Para calcular interseção ou diferença preservando a ordem original sem repetir itens na saída, combine um `set` de referência com um segundo `set` de já emitidos.

### 3.3 Mapa de frequências genérico (`dict`)

No Módulo 02 usamos `[0] * 26` porque o alfabeto era fixo (`a..z`). Quando os elementos podem ser números arbitrários, strings inteiras ou qualquer caractere Unicode, um `dict` conta frequências sem precisar conhecer o universo de antemão:

```python
def contar_frequencias(itens: list[str]) -> dict[str, int]:
    contagem: dict[str, int] = {}
    for item in itens:
        contagem[item] = contagem.get(item, 0) + 1
    return contagem
```

Para testar se duas strings são anagramas sem ordenar: valide `len(s) == len(t)`, some as frequências de `s` e subtraia as de `t` — se algum caractere faltar ou ficar abaixo de zero, já retorne `False`.

### 3.4 Primeiro elemento único (duas passagens)

Uma única passagem não basta para saber se um elemento voltará a aparecer no final da entrada. A técnica clássica usa **duas passagens lineares**:

1. **Passagem 1:** preenche o mapa de frequências (`O(n)`).
2. **Passagem 2:** percorre a entrada na ordem original e devolve o primeiro elemento cuja contagem é `1` (`O(n)`).

Total: `O(n)` tempo e `O(k)` espaço (onde `k` é a quantidade de chaves distintas).

### 3.5 Complemento em passagem única e proteção de mesmo índice

Para encontrar dois números com soma igual a `alvo`, em vez de testar todos os pares `(i, j)` em `O(n²)`, lembre-se do que você já viu: ao visitar `valor` no índice `i`, pergunte ao mapa se `complemento = alvo - valor` já foi registrado antes.

```python
def two_sum(nums: list[int], target: int) -> list[int]:
    vistos: dict[int, int] = {}
    for i, num in enumerate(nums):
        complemento: int = target - num
        if complemento in vistos:
            return [vistos[complemento], i]
        vistos[num] = i
    return []
```

**Atenção à proteção de mesmo índice:** consultar `complemento in vistos` **antes** de gravar `vistos[num] = i` garante que um elemento nunca se combine consigo mesmo!
- Em `[3, 2, 4]` com `target = 6`: no índice `0` (`num = 3`), `complemento = 3` ainda não está em `vistos`, então `3` não casa consigo mesmo; depois `2` e `4` encontram `[1, 2]`.
- Em `[3, 3]` com `target = 6`: no índice `0`, gravamos `vistos[3] = 0`; no índice `1`, `complemento = 3` está em `vistos` (índice `0`), devolvendo `[0, 1]`.

### 3.6 Isomorfismo e bijeção (dois mapas)

Validar uma correspondência **1 para 1** (bijeção) exige checar os **dois sentidos**:

- `a -> b`: uma mesma chave na origem não pode apontar para dois destinos diferentes (`"aa"` vs `"ab"`).
- `b -> a`: duas chaves diferentes na origem não podem colidir no mesmo destino (`"ab"` vs `"aa"`).

Manter dois dicionários (`origem_para_destino` e `destino_para_origem`) verifica ambos os sentidos em `O(1)` por caractere.

### 3.7 Agrupamento por chave canônica (sem ordenação!)

Para agrupar itens equivalentes (como anagramas: `"eat"`, `"tea"`, `"ate"`), crie uma **chave canônica** imutável que seja idêntica para todos os membros do mesmo grupo.

Para palavras com letras `a..z`, em vez de ordenar cada string em `O(k log k)`, conte as 26 letras em um array fixo e converta para `tuple[int, ...]` em `O(k)`:

```python
contagem: list[int] = [0] * 26
for c in palavra:
    contagem[ord(c) - ord("a")] += 1
chave: tuple[int, ...] = tuple(contagem)
```

Como `tuple` é hashável, ela entra diretamente como chave do `dict` de grupos, atingindo `O(n × k)` total sem nunca ordenar!

### 3.8 Soma de prefixo + HashMap (subarrays com soma `k`)

Seja `prefixo[j]` a soma dos elementos de `0` até `j`. A soma de qualquer subarray contínuo `nums[i..j]` é:

```text
soma(i..j) = prefixo[j] - prefixo[i - 1]
```

Queremos saber quantos índices anteriores satisfazem `prefixo[j] - prefixo[i - 1] == k`, ou seja:

```text
prefixo[i - 1] == prefixo[j] - k
```

Guardando em um dicionário `frequencias: dict[int, int] = {0: 1}` quantas vezes cada soma de prefixo já ocorreu até agora:
1. Somamos `num` em `soma_atual`.
2. Somamos ao total quantas vezes `soma_atual - k` já apareceu em `frequencias`.
3. Incrementamos `frequencias[soma_atual]`.

**Por que `{0: 1}` é indispensável?** Porque representa o prefixo vazio (antes do índice `0`), permitindo contar subarrays que começam exatamente na posição `0` (quando `soma_atual == k`, então `soma_atual - k == 0`). E funciona mesmo com **números negativos e múltiplos zeros** — cenário em que janela deslizante falharia!

---

## 4. Complexidade de forma intuitiva

| Operação | Tempo médio | Espaço extra | Por quê |
| --- | --- | --- | --- |
| `x in conjunto` / `chave in mapa` | `O(1)` | `O(1)` | Acesso direto pelo hash da chave |
| `conjunto.add(x)` / `mapa[k] = v` | `O(1)` amortizado | `O(1)` | Tabela redimensiona geometricamente quando enche |
| Construir `set` ou mapa de frequências | `O(n)` | `O(n)` | Uma passada inserindo até `n` chaves distintas |
| Two Sum em passagem única | `O(n)` | `O(n)` | Uma inserção e uma consulta por elemento |
| Group Anagrams com chave de 26 contagens | `O(n × k)` | `O(n × k)` | `k` = tamanho médio da palavra; sem `O(k log k)` de ordenação |
| Subarray Sum Equals K (prefixo + mapa) | `O(n)` | `O(n)` | Uma passada acumulando prefixos e consultando `soma - k` |
| `x in lista` (para comparação) | **`O(n)`** | `O(1)` | Varredura linear do início ao fim |

---

## 5. Regras do modo `fundamentos` em Python (HashMap e HashSet)

Neste módulo, `dict` e `set` estão **totalmente liberados** — são os protagonistas!

**Permitido e esperado:**
- `set`, `dict`, `.add()`, `.get()`, `in`, `.values()`, `.items()`, `tuple(...)`
- `for`, `while`, `enumerate`, `range`, `len`, `ord`
- Type hints completos (`dict[str, int]`, `set[int]`, `list[list[str]]`, `tuple[int, ...]`)

**Proibido no modo `fundamentos` do Módulo 03:**
- **Ordenação como atalho de hash:** `sorted()`, `.sort()` (ex.: não ordene strings para verificar ou agrupar anagramas, nem ordene listas para detectar duplicados).
- Bibliotecas externas fora da biblioteca padrão.
- Ferramentas prontas de agregação de hash como `collections.Counter` e `collections.defaultdict` ficam reservadas para a etapa **Vida Real**, para que você domine antes o controle explícito com `dict` e `set`.

---

## 6. Armadilhas clássicas (revisão rápida)

1. **Usar `{}` achando que é um `set` vazio** — `{}` é `dict`; use `set()`.
2. **Inserir antes de consultar no Two Sum** — em `[3, 2, 4]` com alvo `6`, inserir `3` antes de procurar `6 - 3` faz o índice `0` casar consigo mesmo (`[0, 0]`).
3. **Checar só uma direção no isomorfismo** — `{"a": "x", "b": "x"}` parece válido olhando só da origem para o destino, mas viola a bijeção.
4. **Esquecer `{0: 1}` no prefixo + HashMap** — subarrays que começam no índice `0` deixam de ser contados.
5. **Usar `list` como chave de `dict`** — levanta `TypeError: unhashable type: 'list'`; converta para `tuple(...)`.
6. **Usar `x in lista` dentro de um laço achando que é `O(1)`** — só `set` e `dict` têm busca `O(1)`.
7. **Mutação acidental da entrada** — nunca altere as listas recebidas pelo enunciado.

---

## 7. Próximo passo

1. Leia o **Exercício 01** em `trilhas/python/exercicios/03_hashmap_e_hashset/exercicio_01.py`.
2. Implemente a função usando `set` e `dict` com clareza e sem ordenação como atalho.
3. Valide com `.\scripts\beremiz.ps1 run` e acompanhe o tempo linear nos testes de escala.
