# Módulo 04 — Dois Ponteiros (Python)

> **Enigma de Abertura — O enigma dos dois viajantes**
>
> *"O enigma dos dois viajantes que se encontram no meio da estrada: quando há ordem ou simetria, dois índices coordenados dispensam loops aninhados e memória extra."*

Imagine dois viajantes partindo em direções coordenadas sobre a mesma estrada numerada. Em vez de um único viajante caminhar de ponta a ponta repetidas vezes para cada ponto de partida (um custo quadrático de passos), os dois combinam uma regra simples: a cada encontro de informações, pelo menos um deles sabe com certeza qual passo dar sem nunca precisar voltar atrás.

Em algoritmos, esses viajantes são **dois índices** (chamados de *ponteiros*) percorrendo uma ou duas sequências. Quando existe **simetria**, **ordenação** ou necessidade de **compactar dados no próprio array**, dois ponteiros derrubam soluções `O(n²)` para `O(n)` — ou `O(n³)` para `O(n²)` — mantendo espaço extra `O(1)`.

---

## 1. As três famílias de Dois Ponteiros

Antes de escrever código, identifique qual movimento resolve o problema:

| Família | Posição inicial | Movimento | Uso típico |
| --- | --- | --- | --- |
| **Opostos convergentes** | `esq = 0`, `dir = n - 1` | `esq += 1` e/ou `dir -= 1` até `esq >= dir` | Palíndromo, soma em array ordenado, área máxima entre bordas, emparelhamento guloso |
| **Lento e rápido (leitura/escrita)** | `escrita = 0`, `leitura = 0` | `leitura` avança todo passo; `escrita` só avança quando mantém um elemento | Compactar *in-place*, remover elemento, mover zeros para o fim em `O(1)` espaço |
| **Paralelos em duas sequências** | `i = 0` (em `a`), `j = 0` (em `b`) | Avança `i` ou `j` conforme a comparação entre `a[i]` e `b[j]` | Mesclar listas ordenadas (*merge*), interseção ordenada, diferença de logs |

---

## 2. Invariante: o contrato que impede bugs

A diferença entre um algoritmo de dois ponteiros elegante e um laço cheio de *off-by-one* é a **invariante** — a propriedade verdadeira antes e depois de cada iteração.

### 2.1 Ponteiros opostos convergentes (`esq < dir`)

Ao verificar se uma sequência é espelhada (palíndroma):

- **Invariante:** todos os pares fora do intervalo `[esq, dir]` já foram comparados e são iguais.
- **Condição do laço:** `while esq < dir:` (quando `esq == dir`, o elemento central sempre é igual a si mesmo; se `esq > dir`, todos os pares já foram conferidos).

```python
def eh_espelhada(valores: list[int]) -> bool:
    esq = 0
    dir = len(valores) - 1
    while esq < dir:
        if valores[esq] != valores[dir]:
            return False
        esq += 1
        dir -= 1
    return True
```

- Tempo: `O(n)` — cada posição é lida no máximo uma vez.
- Espaço extra: `O(1)` — não cria cópia invertida da lista.

### 2.2 Busca de par em array ordenado

Quando a lista está ordenada em ordem não-decrescente (`nums[0] <= nums[1] <= ... <= nums[n - 1]`):

- Se `nums[esq] + nums[dir] == alvo`: encontramos o par.
- Se `nums[esq] + nums[dir] < alvo`: mesmo somado com o **maior** elemento disponível (`nums[dir]`), `nums[esq]` ainda é pequeno demais. Logo, `nums[esq]` não serve com ninguém do intervalo — avançamos `esq += 1`.
- Se `nums[esq] + nums[dir] > alvo`: mesmo somado com o **menor** elemento disponível (`nums[esq]`), `nums[dir]` ainda passa do alvo. Logo, `nums[dir]` não serve com ninguém — recuamos `dir -= 1`.

```python
def buscar_par_ordenado(nums: list[int], alvo: int) -> tuple[int, int] | None:
    esq = 0
    dir = len(nums) - 1
    while esq < dir:
        soma = nums[esq] + nums[dir]
        if soma == alvo:
            return (esq, dir)
        if soma < alvo:
            esq += 1
        else:
            dir -= 1
    return None
```

Cada iteração elimina uma linha ou coluna inteira da matriz virtual de pares `(i, j)`. Por isso o total de passos é no máximo `n - 1` (`O(n)`), sem precisar de `dict` ou `set`.

### 2.3 Ponteiro lento (escrita) e rápido (leitura) *in-place*

Quando o enunciado pede para **modificar a própria lista** em `O(1)` espaço extra preservando a ordem relativa:

- **Invariante:**
  - `nums[0 : escrita]` contém apenas os elementos válidos já compactados, na ordem original.
  - `nums[escrita : leitura]` contém elementos já inspecionados que podem ser sobrescritos (ou zeros acumulados).
  - `nums[leitura : n]` ainda não foi lido.

```python
def compactar_nao_nulos(nums: list[int]) -> int:
    escrita = 0
    for leitura in range(len(nums)):
        if nums[leitura] != 0:
            if escrita != leitura:
                nums[escrita], nums[leitura] = nums[leitura], nums[escrita]
            escrita += 1
    return escrita
```

Repare na beleza da troca (*swap*): ao trocar `nums[escrita]` com `nums[leitura]`, os não-zeros mantêm exatamente sua ordem relativa e os zeros vão sendo empurrados automaticamente para o final em uma única passada (`O(n)` tempo, `O(1)` espaço).

### 2.4 Mesclagem de duas sequências ordenadas (*merge*)

Para combinar duas listas ordenadas `a` e `b` sem reordenar o resultado:

1. Enquanto `i < len(a)` e `j < len(b)`, copie o menor entre `a[i]` e `b[j]` e avance apenas o ponteiro escolhido.
2. Quando uma das listas terminar, esvazie o restante da outra (no máximo uma sobrará com elementos).

```python
def mesclar(a: list[int], b: list[int]) -> list[int]:
    i = 0
    j = 0
    saida: list[int] = []
    while i < len(a) and j < len(b):
        if a[i] <= b[j]:
            saida.append(a[i])
            i += 1
        else:
            saida.append(b[j])
            j += 1
    while i < len(a):
        saida.append(a[i])
        i += 1
    while j < len(b):
        saida.append(b[j])
        j += 1
    return saida
```

Usar `<=` garante **estabilidade**: em caso de empate, elementos de `a` aparecem antes dos de `b`.

- Tempo: `O(n + m)`.
- Espaço extra: `O(n + m)` (a nova lista mesclada).

---

## 3. Padrões avançados do módulo

### 3.1 Pular duplicados em array ordenado sem `set` extra

Quando um problema pede **todos os pares ou triplas únicos** (sem repetir resultados), a ordenação coloca valores iguais lado a lado. Depois de registrar uma solução válida:

```python
esq += 1
dir -= 1
while esq < dir and nums[esq] == nums[esq - 1]:
    esq += 1
while esq < dir and nums[dir] == nums[dir + 1]:
    dir -= 1
```

Atenção à ordem das condições no `while`: **`esq < dir` sempre vem antes** de `nums[esq] == nums[esq - 1]` para evitar acesso fora dos limites caso todos os elementos restantes sejam iguais.

### 3.2 Escolha gulosa nas extremidades

Em problemas como *Container With Most Water* (LeetCode 11) ou emparelhamento de pesos em barcos, a resposta depende simultaneamente da **distância** `(dir - esq)` e dos **valores nas pontas**.

Por que avançar sempre a parede **mais baixa** na área `min(h[esq], h[dir]) * (dir - esq)`?

- A distância `(dir - esq)` só diminui a cada passo.
- A altura útil é limitada pelo menor dos dois lados: `min(h[esq], h[dir])`.
- Se você mover o lado **mais alto**, a largura diminui e a altura continua presa no máximo à parede mais baixa — é matematicamente impossível melhorar a área mantendo aquela parede baixa fixa.
- Portanto, a única chance de encontrar uma área maior é descartar o lado mais baixo (em caso de empate, qualquer um dos dois pode avançar).

Essa prova de descarte seguro é o coração da escolha gulosa com dois ponteiros.

### 3.3 Redução de k-Sum para 2-Sum (3Sum em `O(n²)`)

Para achar triplas `a + b + c == 0` em um array arbitrário:

1. **Ordene uma cópia** da entrada (`O(n log n)`) — assim você não muta a lista original do chamador.
2. **Fixe o primeiro elemento** `ordenados[i]` com um `for i in range(n - 2)`.
   - Poda rápida: se `ordenados[i] > 0`, nenhum trio a partir dali pode somar `0` (todos os restantes também são positivos).
   - Pule duplicados do elemento fixo: se `i > 0 and ordenados[i] == ordenados[i - 1]: continue`.
3. **Resolva 2-Sum** no sufixo `[i + 1, n - 1]` buscando `-ordenados[i]` com `esq` e `dir`, pulando duplicados após cada tripla encontrada.

Custo total: `O(n log n)` da ordenação + `O(n²)` da busca = **`O(n²)`** (em vez de `O(n³)` da força bruta).

---

## 4. Complexidade resumida

| Padrão | Tempo | Espaço extra | Observação |
| --- | --- | --- | --- |
| Palíndromo / opostos convergentes | `O(n)` | `O(1)` | Cada índice anda em um único sentido |
| Par em lista ordenada (Two Sum II) | `O(n)` | `O(1)` | Exige entrada já ordenada |
| Compactação *in-place* (Move Zeroes) | `O(n)` | `O(1)` | Muta a própria lista conforme enunciado |
| Merge de duas listas ordenadas | `O(n + m)` | `O(n + m)` | Sem reordenar o resultado |
| Área máxima entre bordas (Container) | `O(n)` | `O(1)` | Descarte guloso da menor altura |
| 3Sum (ordenação + 2-Sum) | `O(n²)` | `O(n)` (cópia ordenada) | Reduz um grau de complexidade frente a `O(n³)` |

---

## 5. Armadilhas clássicas (revisão rápida)

1. **Usar `while esq <= dir` quando os dois índices precisam ser distintos:** em problemas de pares (`Two Sum II`), `esq == dir` somaria o mesmo elemento consigo mesmo. Use `esq < dir`.
2. **Esquecer `esq < dir` ao pular duplicados:** em listas onde todos os valores são iguais (`[2, 2, 2, 2]`), o `while` interno pode estourar os limites se não checar `esq < dir` primeiro.
3. **Mutar a entrada quando o enunciado não pediu *in-place*:** chamar `nums.sort()` diretamente no 3Sum altera a lista do chamador. Use `sorted(nums)` para manter a entrada intacta.
4. **Esquecer o restante no *merge*:** quando `a` termina antes de `b`, o que sobrou em `b` ainda precisa ser copiado.
5. **Reordenar para "facilitar" em problemas que pedem índices originais ou ordem relativa:** em *Move Zeroes*, ordenar destruiria a ordem dos não-zeros.
6. **Errar o caso de 0, 1 ou 2 elementos:** com `n = 0`, `dir = -1`, então `while esq < dir` não executa e o retorno padrão precisa estar certo para vazio e elemento único.

---

## 6. Próximo passo

1. Abra o **Exercício 01** em `trilhas/python/exercicios/04_dois_ponteiros/exercicio_01.py`.
2. Antes de codificar, anote mentalmente a **invariante** dos dois ponteiros e a condição de parada.
3. Valide com `.\scripts\beremiz.ps1 run` e avance até vencer os quatro Bosses do módulo: **Move Zeroes (#283)**, **Two Sum II (#167)**, **Container With Most Water (#11)** e **3Sum (#15)**.
