# Módulo 05 — Janela Deslizante (Python)

> **Enigma de Abertura — O enigma da moldura móvel**
>
> *"O enigma da moldura móvel: em vez de recalcular toda uma faixa do zero a cada passo, basta somar quem entra pela direita e subtrair quem sai pela esquerda."*

Imagine uma moldura de madeira apoiada sobre uma longa fileira de ladrilhos numerados. Se você precisa saber a soma dos ladrilhos visíveis dentro da moldura a cada posição, recalcular todos os números de dentro a cada deslocamento desperdiça trabalho repetido. Muito melhor: quando a moldura desliza uma casa para a direita, **um único ladrilho entra pela direita e um único ladrilho sai pela esquerda**.

Em programação, a **janela deslizante** (*sliding window*) é uma especialização de dois ponteiros (`esq` e `dir`) que mantém uma **faixa contígua** `[esq, dir]` de um array ou string e atualiza seu estado incrementalmente. Com ela, problemas sobre subarrays e substrings que pareceriam `O(n²)` ou `O(n · k)` caem para **`O(n)`**.

---

## 1. Quando usar Janela Deslizante

Desconfie de janela deslizante sempre que o enunciado falar em:

- **Subarray contíguo** ou **substring** (elementos adjacentes, sem pular posições).
- **Tamanho fixo `k`** (maior soma, média móvel, anagrama de tamanho `len(padrao)`).
- **Maior ou menor trecho** que satisfaz uma propriedade **monótona** (ex.: soma `<= orçamento`, soma `>= alvo` com números positivos, sem caracteres repetidos, no máximo `k` substituições).

**Pré-condição crucial para janela variável com somas:** quando o problema envolve soma alvo (`<=` ou `>=`), a monotonicidade exige **números não-negativos** (ou positivos). Com números negativos, expandir a janela pode diminuir a soma e encolher pode aumentá-la — nesses casos, usa-se soma prefixa + HashMap (Módulo 3), não janela deslizante pura.

---

## 2. Os dois moldes fundamentais

### 2.1 Janela de tamanho fixo `k`

A largura `dir - esq + 1` permanece igual a `k`.

1. Valide o caso impossível (`k <= 0` ou `k > len(nums)`).
2. Calcule o estado inicial da primeira janela `[0, k - 1]`.
3. Para cada `dir` de `k` até `n - 1`:
   - adicione `nums[dir]` (quem entra pela direita);
   - remova `nums[dir - k]` (quem sai pela esquerda);
   - atualize a melhor resposta.

```python
def maior_soma_fixa(nums: list[int], k: int) -> int | None:
    if k <= 0 or k > len(nums):
        return None
    soma = 0
    for i in range(k):
        soma += nums[i]
    melhor = soma
    for dir in range(k, len(nums)):
        soma += nums[dir] - nums[dir - k]
        if soma > melhor:
            melhor = soma
    return melhor
```

- Tempo: `O(n)` — independente do valor de `k`.
- Espaço extra: `O(1)`.

### 2.2 Janela variável: expandir pela direita, encolher pela esquerda

Aqui o tamanho da moldura cresce e encolhe conforme a invariante do problema:

1. **Expansão:** o `for dir in range(n)` incorpora o novo elemento `entrada[dir]` ao estado da janela.
2. **Encolhimento:** um `while` avança `esq` e remove `entrada[esq]` do estado enquanto a invariante estiver **violada** (em problemas de maximizar) ou enquanto a condição continuar **satisfeita** (em problemas de minimizar).
3. **Registro da resposta:** atualiza o melhor comprimento/valor no ponto exato em que a janela é válida.

```python
# Molde de MAXIMIZAR (encolhe enquanto INVÁLIDA)
def maior_janela_ate_limite(nums: list[int], limite: int) -> int:
    esq = 0
    soma = 0
    melhor = 0
    for dir in range(len(nums)):
        soma += nums[dir]
        while soma > limite and esq <= dir:
            soma -= nums[esq]
            esq += 1
        tamanho = dir - esq + 1
        if tamanho > melhor:
            melhor = tamanho
    return melhor
```

```python
# Molde de MINIMIZAR (encolhe enquanto VÁLIDA)
def menor_janela_atingindo_alvo(nums: list[int], alvo: int) -> int:
    esq = 0
    soma = 0
    melhor = len(nums) + 1
    for dir in range(len(nums)):
        soma += nums[dir]
        while soma >= alvo:
            tamanho = dir - esq + 1
            if tamanho < melhor:
                melhor = tamanho
            soma -= nums[esq]
            esq += 1
    return 0 if melhor == len(nums) + 1 else melhor
```

**Por que `for` + `while` ainda é `O(n)` e não `O(n²)`?**
Porque `esq` **nunca anda para trás**. Ao longo de toda a execução, `dir` avança `n` vezes e `esq` avança no máximo `n` vezes. No total, são no máximo `2n` movimentos — complexidade linear amortizada **`O(n)`**.

---

## 3. Estado auxiliar dentro da janela

Nem sempre o estado é uma soma inteira. Nos problemas mais ricos, a janela carrega um pequeno resumo:

### 3.1 Janela sem duplicados (`set` ou mapa de última posição)

- **Com `set`:** enquanto `c in vistos`, remova `s[esq]` do conjunto e faça `esq += 1`; depois adicione `c`.
- **Com `dict` de última posição (`ultima_pos[c]`):** se `c` já apareceu em um índice `>= esq`, salte `esq` diretamente para `ultima_pos[c] + 1` (evita o `while` de encolhimento e nunca deixa `esq` voltar para trás!).

```python
def maior_sem_repeticao(s: str) -> int:
    ultima_pos: dict[str, int] = {}
    esq = 0
    melhor = 0
    for dir, char in enumerate(s):
        if char in ultima_pos and ultima_pos[char] >= esq:
            esq = ultima_pos[char] + 1
        ultima_pos[char] = dir
        tamanho = dir - esq + 1
        if tamanho > melhor:
            melhor = tamanho
    return melhor
```

Cuidado clássico: sem a checagem `ultima_pos[char] >= esq`, uma ocorrência antiga fora da janela atual faria `esq` retroceder e corromperia o resultado.

### 3.2 Frequências e orçamento de `k` substituições

Em problemas como *Longest Repeating Character Replacement* (LeetCode 424), queremos que todos os caracteres da janela fiquem iguais trocando no máximo `k` deles.

Em uma janela de tamanho `tam = dir - esq + 1` cujo caractere mais frequente aparece `maior_freq` vezes:

- Precisamos substituir exatamente `tam - maior_freq` caracteres.
- A janela é válida se e somente se `tam - maior_freq <= k`.
- Se `tam - maior_freq > k`, removemos `s[esq]` da contagem e avançamos `esq += 1`.

**Sacada elegante:** não é preciso recalcular `maior_freq` ao encolher a janela! Como só queremos saber o **maior** comprimento já alcançado, um `maior_freq` histórico só permite que a janela cresça novamente quando uma nova frequência realmente o superar. Isso mantém cada passo em `O(1)` real.

### 3.3 Anagrama e cobertura com contador `atendidos` em `O(1)`

Para achar todos os anagramas de `padrao` (tamanho `m`) dentro de `texto` (tamanho `n`):

- Comparar dois dicionários inteiros a cada passo custaria `O(|alfabeto|)` por passo.
- Mantendo um inteiro `atendidos` que conta **quantos caracteres distintos** da janela estão com a frequência exatamente igual à exigida por `padrao`:
  - Quando entra um caractere `c` que está em `exigidos`: se `janela[c]` era igual a `exigidos[c]`, perde o match (`atendidos -= 1`); incrementa `janela[c]`; se agora ficou igual, ganha o match (`atendidos += 1`).
  - O mesmo vale de forma simétrica quando um caractere sai pela esquerda.
  - A janela é um anagrama se e somente se `atendidos == len(exigidos)` — checagem em **`O(1)`**!

---

## 4. Complexidade resumida

| Padrão | Tempo | Espaço extra | Observação |
| --- | --- | --- | --- |
| Janela fixa de soma | `O(n)` | `O(1)` | Um entra, um sai |
| Compra e venda (Best Time to Buy/Sell) | `O(n)` | `O(1)` | `esq` salta quando acha preço menor |
| Menor subarray com soma `>= alvo` | `O(n)` | `O(1)` | Encolhe enquanto válida (positivos) |
| Maior substring sem repetição | `O(n)` | `O(min(n, \|Σ\|))` | `set` ou mapa de última posição |
| Substituições limitadas (`k`) | `O(n)` | `O(\|Σ\|)` | `tam - maior_freq <= k` |
| Anagramas / cobertura | `O(n + m)` | `O(\|Σ\|)` | Contador `atendidos` em `O(1)` por passo |

---

## 5. Armadilhas clássicas (revisão rápida)

1. **Recalcular a janela inteira a cada passo:** chamar `sum(nums[esq:dir+1])` dentro do laço transforma `O(n)` em `O(n²)` ou `O(n · k)`.
2. **Errar o momento de atualizar a resposta:**
   - Para **maximizar**, atualize a resposta **depois** do `while` (quando a janela voltou a ser válida).
   - Para **minimizar**, atualize a resposta **dentro** do `while` (enquanto a janela ainda é válida, antes de remover `nums[esq]`).
3. **Deixar `esq` retroceder no mapa de última posição:** sempre verifique `ultima_pos[c] >= esq` (ou use `esq = max(esq, ultima_pos[c] + 1)`).
4. **Esquecer `k > len(entrada)` ou entrada vazia:** trate antes de inicializar a janela fixa para evitar `IndexError`.
5. **Esquecer resposta encostada no final:** em janelas fixas, o último passo `dir = n - 1` também precisa ser avaliado; nunca pare em `n - 1` exclusivo por engano.
6. **Usar `0` como sentinela ao minimizar sem cuidado:** ao buscar o menor comprimento, inicialize `melhor = len(nums) + 1` (ou `None`), e converta para `0` só no retorno se nenhuma janela serviu.

---

## 6. Próximo passo

1. Abra o **Exercício 01** em `trilhas/python/exercicios/05_janela_deslizante/exercicio_01.py`.
2. Identifique em cada problema: a janela é **fixa** ou **variável**? O objetivo é **maximizar** ou **minimizar**? Qual estado entra e qual estado sai?
3. Valide com `.\scripts\beremiz.ps1 run` e avance até vencer os quatro Bosses do módulo: **Best Time to Buy and Sell Stock (#121)**, **Minimum Size Subarray Sum (#209)**, **Longest Substring Without Repeating Characters (#3)** e **Longest Repeating Character Replacement (#424)**.
