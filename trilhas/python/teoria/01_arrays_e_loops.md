# Módulo 01 — Arrays e Loops (Python)

> **Enigma de Abertura — O enigma da caravana em fila**
>
> *"Antes de criar atalhos, é preciso saber caminhar por cada posição sem perder a conta nem sair da estrada."*

Imagine uma caravana de camelos atravessando o deserto em fila indiana. O condutor precisa visitar cada camelo, um por um, mantendo a conta do que já viu e sabendo exatamente onde a fila começa e onde termina. Se ele pular um camelo, a conta erra. Se ele andar um passo além do último, sai da estrada.

Em programação, a caravana é uma **lista** (o array do Python) e o ato de caminhar por ela é o **laço** (`for` ou `while`). Neste módulo você vai construir esse músculo: percorrer posições com precisão, controlar o início e o fim do percurso e usar cada visita para acumular, contar, comparar ou construir um novo resultado.

---

## 1. A caravana: listas em Python

Uma lista é uma sequência **ordenada** de valores, indexada a partir do **0**:

```python
notas: list[int] = [10, 7, 8, 9]

print(notas[0])    # 10 (primeiro elemento)
print(notas[1])    # 7  (segundo elemento)
print(notas[-1])   # 9  (último elemento — atalho do Python)
print(len(notas))  # 4  (quantidade de elementos)
```

Pontos que você precisa ter na ponta da língua:

- O **último índice válido** é `len(notas) - 1`. A tentativa de acessar `notas[len(notas)]` levanta `IndexError`.
- Uma lista pode estar **vazia** (`len == 0`). Nesse caso, o último índice é `-1` (que não existe como posição real!).
- Listas em Python são **mutáveis** (`append`, atribuição por índice, `sort`...). Neste módulo, **não modifique a lista recebida como entrada**: trate-a como somente leitura e construa uma nova lista quando precisar de um resultado.
- O índice negativo (`notas[-1]`) é conveniência da linguagem, mas não use isso para "adivinhar" o fim da lista em laços; prefira raciocinar com `range`.

---

## 2. A estrada: como percorrer a caravana

Existem três formas essenciais de caminhar por uma lista.

### 2.1 `for` com índice — quando a posição importa

```python
for i in range(len(notas)):
    print(i, notas[i])
```

Use quando precisar do **índice** (para retornar uma posição, comparar vizinhos ou acessar outra lista no mesmo índice).

### 2.2 `for` direto no valor — quando só o valor importa

```python
for nota in notas:
    print(nota)
```

Mais limpo quando você só quer processar cada elemento e não precisa saber em que posição ele está.

### 2.3 `while` — quando a saída depende de uma condição

```python
i = 0
while i < len(notas):
    print(notas[i])
    i += 1
```

Use quando quiser controle manual (por exemplo, sair antes do fim ou avançar mais de uma posição por passo). Se você esquecer o `i += 1`, a caravana dá voltas no mesmo lugar (laço infinito).

### 2.4 A fronteira da estrada: `range`

`range` **nunca inclui o fim**. Grave esta tabela:

| Expressão | Valores gerados | Uso típico |
| --- | --- | --- |
| `range(n)` | `0, 1, ..., n - 1` | Percorrer a lista inteira pelo índice |
| `range(1, n)` | `1, 2, ..., n - 1` | Pular o primeiro elemento |
| `range(n - 1)` | `0, 1, ..., n - 2` | Comparar cada posição com a **próxima** |
| `range(n - 1, -1, -1)` | `n - 1, ..., 1, 0` | Percorrer de trás para frente |

Quando `n == 0`, `range(0)` (e qualquer `range` com fim ≤ 0) simplesmente não executa nenhuma iteração. Isso é útil: muitos casos extremos de lista vazia funcionam sozinhos se o laço estiver bem delimitado.

---

## 3. Os padrões fundamentais do módulo

Cada padrão abaixo é uma **competência atômica**. Você vai treiná-las separadamente até que se combinem com naturalidade.

### 3.1 Acumulação linear

Manter uma variável **acumuladora** que começa no **elemento neutro** da operação e recebe cada valor exatamente uma vez.

| Operação | Elemento neutro | Por quê |
| --- | --- | --- |
| Soma | `0` | Não altera o total |
| Produto | `1` | Não altera o produto |
| Contagem | `0` | Ninguém contado ainda |
| Lista de resultados | `[]` | Lista vazia |

Exemplo com produto (repare no neutro `1`):

```python
def produto(valores: list[int]) -> int:
    resultado = 1
    for valor in valores:
        resultado = resultado * valor
    return resultado
```

A soma segue a mesma forma, trocando o neutro para `0` e a operação para `+`. Com o neutro correto, a **lista vazia** produz um resultado consistente (soma vazia = `0`, produto vazio = `1`).

- Tempo: `O(n)` — uma passada pela lista.
- Espaço extra: `O(1)` — só a variável acumuladora.

### 3.2 Contagem condicional

É uma acumulação em que o incremento só acontece quando uma condição é verdadeira:

```python
def contar_pares(valores: list[int]) -> int:
    contador = 0
    for valor in valores:
        if valor % 2 == 0:
            contador += 1
    return contador
```

Ponto de atenção: o `if` deve ficar **dentro** do laço e o `return` **depois** dele. Devolver o contador dentro do laço encerra a contagem na primeira iteração.

### 3.3 Maior e menor valor sem assumir zero

A armadilha clássica é inicializar `maior = 0`. Se a lista contiver **apenas números negativos** (ex.: `[-5, -2, -9]`), o `0` nunca será superado e a resposta sairá errada.

Estratégia segura: tratar a lista vazia primeiro e inicializar o extremo com o **primeiro elemento real**:

```python
def maior_valor(valores: list[int]) -> int | None:
    if len(valores) == 0:
        return None  # decisão de projeto: o enunciado dirá o que fazer no vazio
    maior = valores[0]
    for i in range(1, len(valores)):
        if valores[i] > maior:
            maior = valores[i]
    return maior
```

O mesmo raciocínio vale para o menor (`<`). Se o enunciado exigir o **maior e o menor juntos**, você pode atualizar os dois no mesmo laço.

### 3.4 Busca linear com retorno antecipado

Para responder "existe?" ou "em que posição está?", caminhe até encontrar e **retorne imediatamente**; só retorne o valor de sentinela (`False`, `-1`...) se o laço terminar sem achar:

```python
def contem(valores: list[int], alvo: int) -> bool:
    for valor in valores:
        if valor == alvo:
            return True
    return False
```

Esse retorno antecipado evita percorrer o resto da lista à toa. Note que o `return False` fica **fora** do laço — se ficasse dentro, a função desistiria após o primeiro elemento.

### 3.5 Primeira e última posição de um alvo

- **Primeira ocorrência:** percorra do início ao fim e retorne o índice no primeiro acerto; se nada bater, retorne a sentinela `-1`.
- **Última ocorrência:** percorra do início ao fim **atualizando** a posição encontrada a cada acerto (sem retornar dentro do laço), ou percorra de trás para frente com retorno antecipado.

```python
def ultima_posicao(valores: list[int], alvo: int) -> int:
    posicao = -1
    for i in range(len(valores)):
        if valores[i] == alvo:
            posicao = i
    return posicao
```

Cuidado com a sentinela: `-1` é a escolha habitual em Python e **não** é um índice válido para o resultado (embora seja válido na lista, o leitor entende que significa "ausente").

### 3.6 Construir um novo array sem mutar a entrada

Você pode começar com uma lista vazia e usar `append`, ou pré-alocar e preencher por índice:

```python
def dobrar(valores: list[int]) -> list[int]:
    resultado: list[int] = []
    for valor in valores:
        resultado.append(valor * 2)
    return resultado
```

Para inverter, caminhe os índices de trás para frente e adicione:

```python
def inverter(valores: list[int]) -> list[int]:
    resultado: list[int] = []
    for i in range(len(valores) - 1, -1, -1):
        resultado.append(valores[i])
    return resultado
```

Neste módulo, em modo `fundamentos`, **não use** `valores[::-1]`, `reversed()` ou `list.sort()` — o objetivo é construir o resultado com laço manual. Nunca use `valores.reverse()` na entrada (isso muta a lista original).

- Tempo: `O(n)`.
- Espaço extra: `O(n)` (a nova lista ocupa memória proporcional à entrada).

### 3.7 Comparação de vizinhos sem sair da estrada

Para comparar `valores[i]` com `valores[i + 1]`, o índice `i` só pode ir até **`len(valores) - 2`** — ou seja, o laço usa `range(len(valores) - 1)`. Se usar `range(len(valores))`, no último passo o acesso a `valores[i + 1]` sai da estrada e levanta `IndexError`.

```python
def contar_subidas(valores: list[int]) -> int:
    subidas = 0
    for i in range(len(valores) - 1):
        if valores[i + 1] > valores[i]:
            subidas += 1
    return subidas
```

Com lista vazia ou de um elemento, `range(0)` não itera e o contador sai `0` — o limite está correto.

### 3.8 Rastrear a maior sequência consecutiva

Dois contadores: um para a sequência **atual** e outro para a **melhor** já vista. Quando a condição continua, o atual cresce e pode desafiar o melhor; quando quebra, o atual **reseta**:

```python
def maior_sequencia(valores: list[int], meta: int) -> int:
    melhor = 0
    atual = 0
    for valor in valores:
        if valor == meta:
            atual += 1
            if atual > melhor:
                melhor = atual
        else:
            atual = 0
    return melhor
```

Pergunta de controle: o que acontece com `melhor` se a entrada terminar em uma sequência longa (sem um "quebra" no final)? Se você só atualizasse `melhor` no `else`, perderia justamente o final.

### 3.9 Soma prefixo (prefix sum): esquerda vs direita

A **soma prefixo** no índice `i` é a soma de todos os elementos até `i` inclusive. Ela pode ser construída de uma vez:

```python
def soma_prefixos(valores: list[int]) -> list[int]:
    prefixos: list[int] = []
    acumulado = 0
    for valor in valores:
        acumulado += valor
        prefixos.append(acumulado)
    return prefixos
```

Para `[2, 1, 3]`, os prefixos são `[2, 3, 6]`.

A grande sacada é que, com o **total** da lista em mãos, você consegue a soma de qualquer lado de um índice sem recalcular nada:

- `soma_esquerda(i)` = soma dos elementos **antes** de `i`
- `soma_direita(i)` = `total - soma_esquerda(i) - valores[i]`

Isso permite verificar em `O(n)` se existe um índice que equilibra os dois lados (o famoso "pivô"), em vez de somar tudo de novo para cada `i` (o que custaria `O(n²)`). Guarde a identidade; você a usará em um Boss.

### 3.10 Pares e loops aninhados: compreendendo o `O(n²)`

Para examinar **todos os pares** de posições `(i, j)` com `i < j`, usamos dois laços aninhados. Começar o `j` em `i + 1` evita comparar um elemento com ele mesmo e evita contar o par nas duas ordens:

```python
def ha_dois_iguais(valores: list[int]) -> bool:
    for i in range(len(valores)):
        for j in range(i + 1, len(valores)):
            if valores[i] == valores[j]:
                return True
    return False
```

Custo: o laço de fora roda `n` vezes e o de dentro roda cerca de `n - 1 - i` vezes. No total, são `n(n-1)/2` comparações — **`O(n²)`**. Em listas grandes, isso explode: para `n = 10.000`, são cerca de 50 milhões de comparações. Por isso `O(n²)` é aceitável em entradas pequenas, mas deve acender um alerta quando `n` cresce. Otimizações elegantes virão nos módulos seguintes (HashMap no Módulo 3, dois ponteiros no Módulo 4).

### 3.11 Matrizes 2D: caravanas em fileiras paralelas

Uma matriz em Python é uma **lista de listas**: cada posição `matriz[i]` é uma linha (outra lista). Assumindo matriz retangular:

- número de linhas: `len(matriz)`
- número de colunas: `len(matriz[0])` — **jamais calcule isso antes de verificar que a matriz não está vazia**

Percorrer todas as linhas e acumular cada uma:

```python
def somas_das_linhas(matriz: list[list[int]]) -> list[int]:
    somas: list[int] = []
    for linha in matriz:
        total = 0
        for valor in linha:
            total += valor
        somas.append(total)
    return somas
```

Percorrer por **coluna** exige inverter a ordem dos laços (para cada coluna, visitar todas as linhas):

```python
def somas_das_colunas(matriz: list[list[int]]) -> list[int]:
    if len(matriz) == 0:
        return []
    somas: list[int] = []
    for coluna in range(len(matriz[0])):
        total = 0
        for linha in matriz:
            total += linha[coluna]
        somas.append(total)
    return somas
```

Matriz de `L` linhas por `C` colunas: o custo de percorrer tudo é `O(L × C)`.

---

## 4. Complexidade de forma intuitiva

Você não precisa de cálculo formal para estimar o custo em tempo de execução; conte os **laços**:

| Padrão | Tempo | Espaço extra | Exemplo |
| --- | --- | --- | --- |
| Acesso direto / operação fixa | `O(1)` | `O(1)` | `valores[i]` |
| Um laço pela lista | `O(n)` | `O(1)` | soma, contagem, busca linear |
| Um laço + nova lista | `O(n)` | `O(n)` | construir lista transformada, prefixos |
| Dois laços aninhados sobre a mesma lista | `O(n²)` | `O(1)` | percorrer todos os pares |

O motor mede o crescimento de forma **empírica e não bloqueante** quando o exercício inclui casos de escala. Se o seu código escalar como `O(n²)` onde o esperado era `O(n)`, o Beremiz apontará o aviso para você decidir se otimiza.

---

## 5. Regras do modo `fundamentos` em Python

Neste módulo a regra é **fazer com as próprias mãos**, sem esconder o laço atrás de funções prontas.

**Permitido e esperado:**
- `for`, `while`, `if`/`elif`/`else`, `range`, `len`
- `append` para construir listas novas
- type hints completos na assinatura (`list[int]`, `int | None`, `bool`...)
- funções auxiliares quando ajudarem na clareza

**Proibido no modo `fundamentos` (medido por lint AST no motor):**
- Agregações prontas: `sum()`, `min()`, `max()`, `map()`, `filter()`, `reduce()`, `sorted()`
- Ordenação pronta: `sorted()`, `.sort()`
- Estruturas de hash antes do Módulo 3: `dict`, `set`, `defaultdict`, `Counter`
- Expressões regulares: `re`
- Bibliotecas externas fora da biblioteca padrão
- Atalhos que escondem o percurso manual, como `valores[::-1]` e `reversed()` neste módulo

**Trap de Python que o revisor também verifica:**
- Nunca use argumento padrão mutável (`def f(acc: list[int] = [])`).
- Compare com `None` usando `is None` / `is not None`.
- Não concatene strings em laço (assunto do próximo módulo, mas fica anotado).
- Não use `== None`.

---

## 6. Armadilhas clássicas (revisão rápida)

1. **Inicializar extremo com zero** — quebra com listas todas negativas.
2. **Retornar antes da hora** — `return` dentro do laço encerra a função na primeira iteração.
3. **Off-by-one** — usar `range(len(valores))` ao acessar `valores[i + 1]`.
4. **Esquecer o caso vazio** — calcular `valores[0]` ou `matriz[0]` sem checar `len`.
5. **Mutar a entrada** — `valores.reverse()`, `valores.sort()` ou atribuição em `valores[i]` quando o enunciado pede nova lista.
6. **Achar que a lista está ordenada** — nenhum dos padrões deste módulo pode assumir ordenação.
7. **Neutro errado** — começar soma com `1` ou produto com `0`.
8. **Contar o caso errado** — colocar `if`/`return` no lugar errado dentro do laço.

---

## 7. Como seu código será avaliado

Ao rodar `.\scripts\beremiz.ps1 run` (ou dizer "revisa" ao Beremiz), o motor verifica:

- **Compilação sintática** via `py_compile`.
- **Testes** (mínimo de 6, incluindo casos extremos como lista vazia, um elemento, negativos, zeros, alvo no início/fim/ausente, valores grandes).
- **CCN** (complexidade ciclomática) contra o limite definido no exercício — lembre que CCN acima do limite é só alerta educativo, não reprovação automática.
- **Lint pedagógico (AST)** — acusa funções proibidas do modo `fundamentos`.
- **Escala** — observação empírica não bloqueante quando o exercício traz casos de escala.

---

## 8. Próximo passo

1. Leia o enunciado do **Exercício 01** em `trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py`.
2. Implemente **apenas** a função pedida, respeitando as restrições do modo `fundamentos`.
3. Rode `.\scripts\beremiz.ps1 run` para validar ou diga "revisa" para acionar a revisão completa.
4. Travou? Peça uma **dica** ao Beremiz (em níveis progressivos) ou uma **prova de mesa**.

Boa jornada, e lembre-se da caravana: cada elemento, uma visita; nenhum a mais, nenhum a menos.
