# Módulo 02 — Strings (Python)

> **Enigma de Abertura — O enigma dos manuscritos selados**
>
> *"O enigma dos manuscritos selados: uma palavra é um array imutável de símbolos — cada concatenação descuidada multiplica o trabalho invisivelmente."*

Imagine os escribas de uma biblioteca antiga copiando manuscritos, letra por letra. Uma palavra é uma fila de símbolos selados: você pode ler cada símbolo e sua posição, mas **não pode trocar um símbolo no meio da palavra** — para mudar qualquer coisa, é preciso escrever uma palavra nova. E se o escriba, a cada letra copiada, reescrever todo o pergaminho já produzido, o trabalho cresce de forma invisível e catastrófica.

Em programação, a palavra é uma **string** — uma sequência imutável de caracteres — e o texto deste módulo é percorrê-la símbolo por símbolo, classificando, comparando, invertendo, buscando e construindo novos textos com custo consciente. É o Módulo 01 (arrays e loops) aplicado a caracteres, com uma diferença essencial: **strings não mutam**.

---

## 1. Strings: sequências imutáveis de caracteres

Uma string é uma sequência **ordenada** de caracteres, indexada a partir do **0**, exatamente como uma lista:

```python
titulo = "manuscrito"

print(titulo[0])    # m (primeiro caractere)
print(titulo[1])    # a (segundo caractere)
print(titulo[-1])   # o (último caractere)
print(len(titulo))  # 10 (quantidade de caracteres)
```

Pontos que você precisa ter na ponta da língua:

- O **último índice válido** é `len(texto) - 1`. Acessar `texto[len(texto)]` levanta `IndexError`.
- Uma string pode ser **vazia** (`""`), com `len == 0`.
- Strings são **imutáveis**: `titulo[0] = "M"` levanta `TypeError`. Para transformar um texto, você constrói uma **nova** string (um novo objeto).
- Cada caractere é uma string de tamanho 1 (`titulo[0]` é `"m"`, não um tipo especial).
- Letras ASCII são contíguas: `"a" <= c <= "z"` identifica minúsculas e `"A" <= c <= "Z"` identifica maiúsculas. Também existem `ord(c)` (código do caractere) e `chr(codigo)` (caminho inverso).

```python
print(ord("a"))              # 97
print(chr(97))               # a
print("a" <= "m" <= "z")     # True
print("Z" <= "a" <= "z")     # False (maiúsculas ficam em outra faixa)
```

---

## 2. Como percorrer uma string

### 2.1 `for` direto no caractere — quando só o símbolo importa

```python
for caractere in "manuscrito":
    print(caractere)
```

### 2.2 `for` com índice — quando a posição importa

```python
texto = "manuscrito"
for i in range(len(texto)):
    print(i, texto[i])
```

Use quando precisar do **índice** (para retornar uma posição, comparar vizinhos ou acessar outra string no mesmo índice).

### 2.3 `while` — quando a saída depende de uma condição

```python
i = 0
while i < len(texto) and texto[i] == " ":
    i += 1
```

Esse formato é útil para "pular" caracteres nas bordas (espaços à esquerda, por exemplo). Se esquecer o `i += 1`, o laço fica preso no mesmo símbolo.

### 2.4 Cuidado com a fronteira

`range(n)` nunca inclui `n`. As mesmas regras do Módulo 01 valem para textos:

| Expressão | Valores gerados | Uso típico |
| --- | --- | --- |
| `range(len(texto))` | `0, 1, ..., n - 1` | Percorrer todos os caracteres pelo índice |
| `range(len(texto) - 1, -1, -1)` | `n - 1, ..., 1, 0` | Percorrer de trás para frente |
| `range(0, len(texto) // 2)` | primeira metade | Comparar extremidades (palíndromo) |

---

## 3. Os padrões fundamentais do módulo

Cada padrão abaixo é uma **competência atômica**. Você vai treiná-las separadamente até que se combinem com naturalidade.

### 3.1 Percurso de caracteres e classificação

Percorrer o texto e, para cada caractere, decidir a que categoria ele pertence — vogal, consoante, dígito, espaço, pontuação — lidando com maiúsculas e minúsculas.

```python
def classificar_vogais_e_digitos(texto: str) -> tuple[int, int]:
    vogais = 0
    digitos = 0
    for i in range(len(texto)):
        c = texto[i].lower()
        if c in "aeiou":
            vogais += 1
        elif "0" <= c <= "9":
            digitos += 1
    return vogais, digitos
```

Detalhes que valem ouro:

- `texto[i].lower()` normaliza a caixa do caractere; `"aeiou"` é uma busca em 5 símbolos fixos, `O(1)`.
- Para classificar **somente ASCII**, prefira faixas: `"a" <= c <= "z"` e `"0" <= c <= "9"`. Evite confiar em `isalpha()`/`isdigit()` quando o enunciado fala de ASCII, porque esses métodos aceitam letras e dígitos Unicode (acentos, por exemplo).
- A cadeia `if` / `elif` garante que cada caractere entre em **exatamente uma** categoria.

### 3.2 Construção eficiente de string (lista de partes + `"".join`)

Strings são imutáveis: **não existe `append` em string**. A forma ingênua de construir um resultado é concatenar dentro do laço:

```python
# RUIM — O(n²): a cada passo, uma string nova é copiada inteira
resultado = ""
for i in range(len(texto)):
    resultado += texto[i]
```

Em Python, o "buffer" idiomático é uma **lista de partes** (cada caractere ou pedaço é um elemento `str`) e um único `"".join` no final:

```python
# BOM — O(n): append é O(1) amortizado; join percorre tudo uma vez
def apenas_digitos(texto: str) -> str:
    partes: list[str] = []
    for i in range(len(texto)):
        if "0" <= texto[i] <= "9":
            partes.append(texto[i])
    return "".join(partes)
```

`"".join(partes)` é o `StringBuilder` do Python — pode (e deve) ser usado no modo `fundamentos` como fechamento do laço manual.

### 3.3 Inversão e palíndromo pelas extremidades

Inverter percorrendo de trás para frente:

```python
def inverter_texto(texto: str) -> str:
    partes: list[str] = []
    for i in range(len(texto) - 1, -1, -1):
        partes.append(texto[i])
    return "".join(partes)
```

Verificar palíndromo comparando as **extremidades** em direção ao centro — só metade das comparações:

```python
def e_palindromo(texto: str) -> bool:
    n = len(texto)
    for i in range(n // 2):
        if texto[i] != texto[n - 1 - i]:
            return False
    return True
```

`n // 2` é exato: para texto vazio (`range(0)`) ou de um caractere (`range(0)`) o laço não roda e o retorno é `True` — vazio e unitário são palíndromos. Esse é o primeiro contato com a ideia de **dois ponteiros** (índice indo de fora para dentro / de dentro para fora), que será um módulo inteiro no futuro.

### 3.4 Busca e substring manual

Procurar a primeira ocorrência de um padrão exige **validar o limite** antes de acessar `texto[i + j]`. O laço externo só pode ir até `len(texto) - len(padrao)`:

```python
def primeira_ocorrencia(texto: str, padrao: str) -> int:
    n = len(texto)
    m = len(padrao)
    for i in range(n - m + 1):
        j = 0
        while j < m and texto[i + j] == padrao[j]:
            j += 1
        if j == m:
            return i
    return -1
```

- `range(n - m + 1)`: último `i` válido é `n - m`, onde `i + m - 1 = n - 1` — não sai da estrada.
- Se `m > n`, o `range` é vazio e a resposta é `-1`.
- Custo no pior caso: `O(n × m)` — para cada posição inicial `n`, pode conferir `m` caracteres.
- Retorno antecipado ao encontrar; sentinela `-1` quando não há ocorrência.

### 3.5 Máquina de estados: contar palavras e normalizar espaços

Espaços extras (no início, no fim, repetidos) são um campo minado. A solução elegante é uma **máquina de dois estados**: `dentro` de uma palavra ou `fora`.

```python
def contar_palavras(texto: str) -> int:
    palavras = 0
    dentro = False
    for i in range(len(texto)):
        if texto[i] == " ":
            if dentro:
                palavras += 1
                dentro = False
        else:
            dentro = True
    if dentro:
        palavras += 1
    return palavras
```

A pergunta-chave: **e se o texto terminar no meio de uma palavra?** O `if dentro` depois do laço fecha a última palavra. Sem ele, `"abc"` contaria zero. O mesmo estado serve para construir texto com espaços reduzidos (só emitir um espaço na transição dentro → fora).

### 3.6 Duplicados consecutivos com sentinela

Para remover (ou detectar) caracteres repetidos em sequência, compare cada caractere com o **último mantido** (ou com o anterior), usando uma sentinela para o primeiro:

```python
def sem_repetidos_consecutivos(texto: str) -> str:
    partes: list[str] = []
    anterior = ""  # sentinela: nenhum caractere real é ""
    for i in range(len(texto)):
        if texto[i] != anterior:
            partes.append(texto[i])
            anterior = texto[i]
    return "".join(partes)
```

Alternativa equivalente: `if i == 0 or texto[i] != texto[i - 1]: ...` (cuidado com o `or`: o `i == 0` vem primeiro para não acessar `texto[-1]` indevidamente). A sentinela é excelente quando a lista pode ser vazia.

### 3.7 Prefixo comum entre múltiplas strings

Compare **coluna a coluna** (mesmo índice em todas as strings) até que uma acabe ou um símbolo discorde:

```python
def prefixo_comum(palavras: list[str]) -> str:
    if len(palavras) == 0:
        return ""
    primeira = palavras[0]
    prefixo: list[str] = []
    for i in range(len(primeira)):
        for j in range(1, len(palavras)):
            if i >= len(palavras[j]) or palavras[j][i] != primeira[i]:
                return "".join(prefixo)
        prefixo.append(primeira[i])
    return "".join(prefixo)
```

- A ordem do `or` é obrigatória: **primeiro** checar se `i` ainda cabe na palavra `j` (`i >= len(...)`) e **só depois** acessar `palavras[j][i]`. Invertido, você toma `IndexError`.
- O laço externo percorre os caracteres da primeira palavra (limite máximo do prefixo); portanto não precisa checar o índice contra a primeira.
- Custo: `O(k × m)`, onde `k` é o número de palavras e `m` o tamanho da primeira (o total de caracteres lidos no pior caso).

### 3.8 Frequência com array fixo (sem `dict`)

Antes do Módulo 3, `dict` e `set` estão proibidos. Para contar frequências de letras/dígitos, use um **array fixo** indexado pelo código do caractere:

```python
def frequencia_letras(texto: str) -> list[int]:
    frequencias = [0] * 26
    for i in range(len(texto)):
        c = texto[i].lower()
        if "a" <= c <= "z":
            frequencias[ord(c) - ord("a")] += 1
    return frequencias
```

- `[0] * 26` cria uma lista de 26 zeros em `O(26)` = `O(1)` (tamanho do alfabeto é constante).
- `ord(c) - ord("a")` mapeia `"a" → 0`, `"b" → 1`, ..., `"z" → 25`.
- Para ASCII completo, use `[0] * 128` (ou `256`) e indexe direto por `ord(c)`.
- Custo: `O(n + 26)` → `O(n)` tempo, `O(26)` → `O(1)` espaço extra.

### 3.9 Trim e filtragem manual

**Trim** é remover espaços das duas bordas. Ache o primeiro índice não espaço e o último, e construa a fatia com laço:

```python
def trim_manual(texto: str) -> str:
    inicio = 0
    fim = len(texto) - 1
    while inicio <= fim and texto[inicio] == " ":
        inicio += 1
    while fim >= inicio and texto[fim] == " ":
        fim -= 1
    partes: list[str] = []
    for i in range(inicio, fim + 1):
        partes.append(texto[i])
    return "".join(partes)
```

- `inicio <= fim` protege o texto só com espaços (e o texto vazio): ao final `inicio > fim` e o `range` fica vazio → `""`.
- **Filtragem/normalização** (ignorar pontuação, normalizar caixa) segue a mesma ideia: só copie para `partes` o que interessa, guardando o índice original ou o caractere já normalizado.

---

## 4. Complexidade de forma intuitiva

| Operação | Tempo | Espaço extra | Por quê |
| --- | --- | --- | --- |
| `texto[i]`, `len(texto)` | `O(1)` | `O(1)` | Acesso direto ao caractere / tamanho guardado |
| Percorrer a string uma vez | `O(n)` | `O(1)` | Um laço, um símbolo por vez |
| `resultado += c` dentro de laço | **`O(n²)`** | `O(n)` | Cada `+=` cria e copia uma string inteira |
| Lista de partes + `"".join(partes)` | `O(n)` | `O(n)` | `append` é `O(1)` amortizado; `join` percorre uma vez |
| Palíndromo pelas extremidades | `O(n)` | `O(1)` | Metade das comparações (`n // 2`) |
| Busca de substring manual | `O(n × m)` pior caso | `O(1)` | Para cada início, até `m` comparações |
| Frequência em array fixo | `O(n + Σ)` | `O(Σ)` | `Σ` é o alfabeto (26/128/256) → constante |
| Fatia `texto[i:j]` | `O(j - i)` | `O(j - i)` | Copia os caracteres do trecho |
| `texto[::-1]` | `O(n)` | `O(n)` | Atalho de inversão (proibido no modo fundamentos) |

O motor mede o crescimento de forma **empírica e não bloqueante** quando o exercício inclui casos de escala: se a sua construção de string virar `O(n²)` onde o esperado era `O(n)`, o Beremiz avisa para você decidir se otimiza.

---

## 5. Regras do modo `fundamentos` em Python (Strings)

Neste módulo a regra continua sendo **fazer o percurso com as próprias mãos**, agora sobre caracteres.

**Permitido e esperado:**
- `for`, `while`, `if`/`elif`/`else`, `range`, `len`, indexação `texto[i]`
- `ord()` e `chr()` para classificar/mapinhar caracteres
- `c.lower()` / `c.upper()` para normalizar maiúsculas/minúsculas
- `append` em uma lista de partes + `"".join(partes)` no final (o buffer do Python)
- type hints completos na assinatura (`str`, `int`, `bool`, `list[int]`, `tuple[...]`)
- funções auxiliares quando ajudarem na clareza

**Proibido no modo `fundamentos` (medido por lint AST no motor):**
- Agregações prontas: `sum()`, `min()`, `max()`, `map()`, `filter()`, `reduce()`, `sorted()`
- Ordenação pronta: `sorted()`, `.sort()`
- Estruturas de hash antes do Módulo 3: `dict`, `set`, `defaultdict`, `Counter`
- Expressões regulares: `re`
- `itertools`, `bisect` e bibliotecas externas fora da biblioteca padrão
- **Atalhos de string que escondem o percurso manual** e forem vetados no enunciado: `texto[::-1]`, `reversed(texto)`, `texto.split()`, `texto.strip()`, `texto.find()`, `texto.index()`, `texto.count()`, `texto.replace()`
- **Concatenação `resultado += c` dentro de laço** — custo `O(n²)`

> Observação: o lint AST do motor barra automaticamente os nomes da lista acima (agregações, hash, regex, `itertools`). Os atalhos de string e a concatenação em laço são cobrados no enunciado e na revisão do Beremiz. Quando o enunciado pedir explicitamente um percurso manual, não use o atalho.

**Trap de Python que o revisor também verifica:**
- Nunca use argumento padrão mutável (`def f(partes: list[str] = [])`).
- Compare com `None` usando `is None` / `is not None`.
- Strings são imutáveis: não tente `texto[i] = ...`.

---

## 6. Armadilhas clássicas (revisão rápida)

1. **Concatenar dentro do laço** (`resultado += c`) — vira `O(n²)` invisível; use `partes.append(...)` + `"".join(partes)`.
2. **Tentar mutar string** (`texto[i] = "x"`) — `TypeError`: construa uma nova string.
3. **Off-by-one em vizinhos** — `texto[i + 1]` com `range(len(texto))` estoura no último; use `range(len(texto) - 1)` ou `i == 0 or`.
4. **Esquecer a caixa** — `"A"` não é `"a"`; normalize com `.lower()` ou trate as duas faixas.
5. **Confiar em `isalpha()`/`isdigit()` para ASCII** — esses métodos aceitam Unicode (acentos); para ASCII puro, use `"a" <= c <= "z"` e `"0" <= c <= "9"`.
6. **`while` manual sem incremento** — laço infinito; sempre avance o índice.
7. **Usar atalho proibido** (`texto[::-1]`, `texto.split()`, `texto.find()`...) quando o enunciado pede percurso manual.
8. **Tratar o texto vazio como exceção** — `range` vazio, `len // 2 == 0` e `[0] * 26` lidam com o vazio naturalmente (só não esqueça a guarda quando acessar `palavras[0]`).
9. **Ordem errada no `or` de limites** — em `i >= len(s) or s[i] != ...`, o teste de limite precisa vir primeiro (curto-circuito).

---

## 7. Como seu código será avaliado

Ao rodar `.\scripts\beremiz.ps1 run` (ou dizer "revisa" ao Beremiz), o motor verifica:

- **Compilação sintática** via `py_compile`.
- **Testes** (mínimo de 6, incluindo casos extremos como texto vazio, um caractere, apenas espaços, maiúsculas e minúsculas misturadas, pontuação, todos iguais, sem match).
- **CCN** (complexidade ciclomática) contra o limite definido no exercício — lembre que CCN acima do limite é só alerta educativo, não reprovação automática.
- **Lint pedagógico (AST)** — acusa funções proibidas do modo `fundamentos`.
- **Escala** — observação empírica não bloqueante quando o exercício traz casos de escala.

---

## 8. Próximo passo

1. Leia o enunciado do **Exercício 01** em `trilhas/python/exercicios/02_strings/exercicio_01.py`.
2. Implemente **apenas** a função pedida, respeitando as restrições do modo `fundamentos`.
3. Rode `.\scripts\beremiz.ps1 run` para validar ou diga "revisa" para acionar a revisão completa.
4. Travou? Peça uma **dica** ao Beremiz (em níveis progressivos) ou uma **prova de mesa**.

Boa jornada, e lembre-se do escriba: cada símbolo, uma visita; cada concatenação descuidada, um pergaminho inteiro copiado à toa.
