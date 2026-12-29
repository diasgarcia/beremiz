# Módulo 07 — Busca Binária (Python)

> **Enigma de Abertura — O enigma das metades descartadas**
>
> *"O enigma das metades descartadas: se cada pergunta elimina metade das possibilidades, um milhão de opções se resolve em apenas vinte passos."*

Imagine procurar uma palavra em um dicionário de 1.000 páginas. Ninguém começa pela página 1 virando folha por folha (`O(n)`). Você abre no meio: se a palavra procurada vem depois daquela página, descarta **todas** as 500 páginas da esquerda de uma única vez; se vem antes, descarta toda a metade direita. Com apenas 10 aberturas você reduz 1.000 páginas a uma só — e com apenas 20 passos você reduz **1.048.576** elementos a um único candidato!

A busca binária não serve apenas para "achar um número em uma lista ordenada". Ela funciona em qualquer problema com **monotonicidade**: sempre que existir um ponto de virada claro dividindo o espaço em "ainda não serve" (`False`) e "já serve" (`True`), você pode encontrar essa fronteira em **`O(log n)`**.

---

## 1. O pré-requisito invisível: monotonicidade

Para descartar metade do espaço com segurança, você precisa de uma garantia matemática:

- **Em um array ordenado:** se `nums[meio] < alvo`, então **todos** os elementos à esquerda de `meio` também são menores que `alvo` — logo podem ser descartados.
- **Em uma função booleana monotônica `viavel(x)`:** se `viavel(meio)` é `True` e todo `x > meio` também é `True`, podemos descartar a metade direita e continuar procurando um `x` ainda menor que satisfaça a condição.

Se não houver monotonicidade (ex.: lista bagunçada), a busca binária dá respostas erradas silenciosamente.

---

## 2. Busca binária exata com intervalo fechado `[esq, dir]`

O contrato mais claro e seguro para busca exata é o **intervalo fechado `[esq, dir]`**: tanto `esq` quanto `dir` são índices ainda candidatos à resposta.

```python
def busca_exata(nums: list[int], alvo: int) -> int:
    esq = 0
    dir = len(nums) - 1

    while esq <= dir:
        meio = esq + (dir - esq) // 2
        if nums[meio] == alvo:
            return meio
        if nums[meio] < alvo:
            esq = meio + 1
        else:
            dir = meio - 1

    return -1
```

Observe os **três pilares** que garantem que nunca haverá loop infinito nem índice fora dos limites:

1. **Condição `while esq <= dir:`** — quando `esq == dir`, ainda há 1 elemento candidato no intervalo fechado; precisamos testá-lo!
2. **Cálculo seguro do meio `esq + (dir - esq) // 2`:** em Python inteiros têm precisão arbitrária, mas em C++, Java ou Rust `(esq + dir) // 2` pode causar **overflow** quando `esq` e `dir` estão perto de `2³¹ - 1`. Adotar `esq + (dir - esq) // 2` é um hábito de ouro para qualquer linguagem.
3. **Progresso estrito (`meio + 1` e `meio - 1`):** como `nums[meio]` já foi testado e não é o alvo, ele **sai** do intervalo. O intervalo `[esq, dir]` encolhe estritamente a cada iteração e inevitavelmente termina.

---

## 3. Lower bound e Upper bound (fronteiras com duplicados)

Quando o array contém **duplicados** ou queremos achar o **ponto de inserção**, parar no primeiro acerto não basta. Precisamos das duas fronteiras fundamentais:

### 3.1 Lower bound: primeira posição onde `nums[i] >= alvo`

É o índice onde `alvo` começa (se existir) ou onde deveria ser inserido para manter a ordenação (se não existir). O resultado pode ir de `0` até `len(nums)`:

```python
def limite_esquerdo(nums: list[int], alvo: int) -> int:
    esq = 0
    dir = len(nums)  # intervalo semi-aberto [esq, dir)

    while esq < dir:
        meio = esq + (dir - esq) // 2
        if nums[meio] < alvo:
            esq = meio + 1
        else:
            dir = meio

    return esq
```

Repare na beleza do intervalo semi-aberto `[esq, dir)`:
- Quando `nums[meio] < alvo`, `meio` certamente **não** é a resposta → `esq = meio + 1`.
- Quando `nums[meio] >= alvo`, `meio` **pode** ser a resposta (mas pode haver outro igual à esquerda) → mantemos `meio` fazendo `dir = meio`.
- Como `meio = esq + (dir - esq) // 2` sempre satisfaz `esq <= meio < dir` enquanto `esq < dir`, os dois ramos **sempre** diminuem `dir - esq`. Quando o laço termina, `esq == dir` é exatamente a fronteira!

### 3.2 Upper bound: primeira posição onde `nums[i] > alvo`

Basta trocar `<` por `<=`:

```python
def limite_direito(nums: list[int], alvo: int) -> int:
    esq = 0
    dir = len(nums)

    while esq < dir:
        meio = esq + (dir - esq) // 2
        if nums[meio] <= alvo:
            esq = meio + 1
        else:
            dir = meio

    return esq
```

Com `esq = limite_esquerdo(nums, alvo)` e `dir = limite_direito(nums, alvo)`:
- **Quantidade de ocorrências de `alvo`:** `dir - esq` em `O(log n)`!
- **Primeira e última ocorrência:** se `esq < dir`, o intervalo é `[esq, dir - 1]`; caso contrário, `[-1, -1]`.

---

## 4. Busca em matriz ordenada 2D

Se uma matriz `L × C` tem cada linha ordenada e o primeiro valor de cada linha é maior que o último da linha anterior, ela se comporta exatamente como um único array ordenado de tamanho `L * C`!

Não precisamos achatar a matriz (o que custaria `O(L * C)` em tempo e memória). Basta traduzir um índice linear `meio` em `(linha, coluna)` em `O(1)`:

```python
linha = meio // num_colunas
coluna = meio % num_colunas
valor = matriz[linha][coluna]
```

- Tempo: `O(log(L * C))`
- Espaço extra: `O(1)`
- Lembre sempre de tratar `len(matriz) == 0` ou `len(matriz[0]) == 0` antes de calcular `num_colunas`!

---

## 5. Busca em array rotacionado

Imagine um array ordenado sem duplicados `[0, 1, 2, 4, 5, 6, 7]` que foi rotacionado no pivô: `[4, 5, 6, 7, 0, 1, 2]`. Ele não está globalmente ordenado, mas preserva uma **propriedade invariante poderosa**:

> Ao cortar em `meio`, **pelo menos uma das duas metades** (`[esq..meio]` ou `[meio..dir]`) está estritamente ordenada!

Como decidir qual metade descartar:
1. Se `nums[meio] == alvo`, retorne `meio`.
2. Teste se a **metade esquerda está ordenada**: `nums[esq] <= nums[meio]` (note o `<=` para cobrir o caso de 2 elementos em que `esq == meio`!).
   - Se `nums[esq] <= alvo < nums[meio]`, o alvo só pode estar na esquerda → `dir = meio - 1`.
   - Caso contrário, descarte a esquerda → `esq = meio + 1`.
3. Senão, a **metade direita está ordenada**:
   - Se `nums[meio] < alvo <= nums[dir]`, o alvo só pode estar na direita → `esq = meio + 1`.
   - Caso contrário, descarte a direita → `dir = meio - 1`.

---

## 6. Busca no espaço de respostas (*Binary Search on Answer*)

Muitos problemas de otimização perguntam: *"qual é o **menor** valor `k` (velocidade, capacidade, tempo, custo) que permite cumprir a tarefa?"*.

Quando testar se um candidato `k` funciona (`viavel(k)`) é fácil em `O(n)` e tem comportamento monotônico:

```text
k:          1    2    3    4    5    6    7
viavel(k):  F    F    F    T    T    T    T
                           ^
                   menor resposta válida!
```

Basta aplicar **lower bound** no intervalo `[menor_possivel, maior_possivel]` chamando `viavel(meio)`:
- Se `viavel(meio)` for `True`, `meio` serve — guarde-o como limite superior (`dir = meio`) e tente diminuir.
- Se `viavel(meio)` for `False`, `meio` é pequeno demais — avance (`esq = meio + 1`).

Se `viavel(meio)` custa `O(n)` e o intervalo de respostas tem amplitude `M`, o tempo total é **`O(n log M)`** — rápido o suficiente mesmo para `M = 10⁹` (`log₂(10⁹) ≈ 30` chamadas!).

---

## 7. Complexidade e regras do modo `fundamentos`

| Padrão | Tempo | Espaço extra |
| --- | --- | --- |
| Busca binária exata | `O(log n)` | `O(1)` |
| Lower bound / Upper bound | `O(log n)` | `O(1)` |
| Busca em matriz `L × C` | `O(log(L * C))` | `O(1)` |
| Busca em array rotacionado | `O(log n)` | `O(1)` |
| Busca no espaço de respostas | `O(n log M)` | `O(1)` |

**Restrição importante no modo `fundamentos`:**
- Proibido usar `bisect`, `bisect_left` e `bisect_right` da biblioteca padrão (validado pelo lint AST do motor). Você deve escrever os ponteiros `esq`, `dir` e `meio` manualmente para internalizar os invariantes. Na etapa **Vida Real**, o módulo `bisect` será liberado e explorado a fundo.

---

## 8. Armadilhas clássicas

1. **Loop infinito com `dir = meio` e `esq = meio`:** se `esq + 1 == dir`, `meio` iguala `esq`; atribuir `esq = meio` trava para sempre. Garanta que pelo menos um ramo avance com `meio + 1` (ou recue com `meio - 1`).
2. **Trocar `<=` por `<` na busca exata:** quando `len(nums) == 1`, `esq = 0` e `dir = 0`; `while esq < dir` pularia o único elemento!
3. **Esquecer `<=` em `nums[esq] <= nums[meio]` no array rotacionado:** com 2 elementos `[3, 1]`, `esq == meio == 0`; usar `<` classificaria a metade esquerda erroneamente como desordenada.
4. **Acessar `nums[idx]` sem checar `idx < len(nums)`:** o *lower bound* pode retornar `len(nums)` quando o alvo é maior que todos os elementos.
5. **Esquecer o caso de divisão inteira para cima em problemas de capacidade/velocidade:** o teto de `p / k` com inteiros é `(p + k - 1) // k`, sem imprecisão de ponto flutuante.

---

## 9. Próximo passo

1. Comece pelo **Exercício 01** em `trilhas/python/exercicios/07_busca_binaria/exercicio_01.py` (Boss `#704`).
2. Valide cada solução com `.\scripts\beremiz.ps1 run` até dominar todas as competências e vencer os cinco Bosses (`#704`, `#35`, `#34`, `#33` e `#875`).
3. Ao finalizar o módulo, siga para `trilhas/python/teoria/vida_real/07_busca_binaria.md` para dominar `bisect` com `key=` em cenários reais de engenharia.
