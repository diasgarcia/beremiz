# Módulo 07 — Busca Binária (C++20)

> **Enigma de Abertura**
> *O enigma das metades descartadas: se cada pergunta elimina metade das possibilidades, um milhão de opções se resolve em apenas vinte passos.*

---

## 1. A ideia central

Quando um espaço de busca tem **ordem** (ou **monotonicidade**), você não precisa examinar cada elemento um a um. Uma única comparação no elemento do meio permite descartar metade inteira dos candidatos.

Em um vetor com `1.000.000` de elementos:
- Busca linear (`O(n)`): até `1.000.000` comparações.
- Busca binária (`O(log n)`): no máximo `20` comparações (`2^20 = 1.048.576`).

O segredo de implementar busca binária sem bugs está em **escolher um invariante de intervalo e respeitá-lo do início ao fim**.

---

## 2. Os dois invariantes: `[esq, dir]` vs `[esq, dir)`

### 2.1 Intervalo fechado `[esq, dir]` (ideal para busca exata)

Ambos os extremos fazem parte do espaço ativo de busca:

```cpp
int esq = 0;
int dir = static_cast<int>(v.size()) - 1;

while (esq <= dir) {
    int meio = esq + (dir - esq) / 2;
    if (v[meio] == alvo) {
        return meio;
    }
    if (v[meio] < alvo) {
        esq = meio + 1;
    } else {
        dir = meio - 1;
    }
}
return -1;
```

Por que funciona sem loop infinito?
- O espaço tem tamanho `dir - esq + 1`.
- Se `v[meio]` não é o alvo, `meio` é descartado dos dois lados (`esq = meio + 1` ou `dir = meio - 1`).
- Quando `esq > dir`, o intervalo ficou vazio e o laço termina garantidamente.

### 2.2 Intervalo semiaberto `[esq, dir)` (ideal para limites / fronteiras)

`esq` está incluído e `dir` está excluído. Muito limpo para encontrar a **primeira posição** onde uma condição passa a ser verdadeira (como `v[i] >= alvo`):

```cpp
int esq = 0;
int dir = static_cast<int>(v.size());

while (esq < dir) {
    int meio = esq + (dir - esq) / 2;
    if (v[meio] < alvo) {
        esq = meio + 1;
    } else {
        dir = meio;
    }
}
return esq; // primeiro índice onde v[i] >= alvo (ou size() se não existir)
```

Observe a diferença crucial:
- Condição do laço: `esq < dir` (para quando `esq == dir`).
- Quando `v[meio] >= alvo`, `meio` **ainda pode ser a resposta**, então mantemos `dir = meio`.
- Como `meio = esq + (dir - esq) / 2` arredonda para baixo, `meio < dir` sempre vale enquanto `esq < dir` — logo o intervalo sempre encolhe.

---

## 3. O cálculo seguro do meio contra overflow

Em C++, `int` tem 32 bits (máximo `2.147.483.647`). Se `esq` e `dir` forem grandes (por exemplo, numa busca sobre o espaço de respostas até `2 * 10^9`):

```cpp
// PERIGO: esq + dir pode estourar int (comportamento indefinido em C++!)
int meio = (esq + dir) / 2;

// SEGURO: subtração entre limites válidos nunca estoura
int meio = esq + (dir - esq) / 2;
```

Quando os limites podem ultrapassar `int` (ex.: soma de horas, capacidade total ou índice 1D de uma matriz grande), use `long long` para `esq`, `dir` e `meio`.

---

## 4. Restrições do modo `fundamentos`

Neste módulo, o objetivo é dominar cada invariante manualmente. Por isso, em `fundamentos` o lint pedagógico proíbe:
- `std::binary_search`
- `std::lower_bound`
- `std::upper_bound`
- Bibliotecas externas fora da biblioteca padrão

Esses utilitários da `<algorithm>` serão liberados e estudados em detalhe na etapa opcional **Vida Real**.

---

## 5. Competências do módulo (mapa de estudo)

### 5.1 Busca exata em intervalo fechado (`busca_exata_intervalo_fechado`)
Usar `[esq, dir]`, `esq <= dir`, cálculo seguro do meio e `esq = meio + 1` / `dir = meio - 1`. Em vetor vazio (`dir == -1`), o laço nem inicia e retorna `-1` sem underflow de `size_t`.

### 5.2 Limite esquerdo — *lower bound* manual (`limite_esquerdo_lower_bound`)
Encontrar o menor índice `i` tal que `v[i] >= alvo`. Serve tanto para **ponto de inserção** quanto para achar a **primeira ocorrência** de um valor repetido (basta checar ao final se `esq < n && v[esq] == alvo`).

### 5.3 Limite direito — *upper bound* manual (`limite_direito_upper_bound`)
Encontrar o menor índice `i` tal que `v[i] > alvo` (trocando `v[meio] < alvo` por `v[meio] <= alvo`).
A partir dos dois limites:
- **Primeira ocorrência:** `lim_esq` (se estiver dentro do vetor e igual ao alvo).
- **Última ocorrência:** `lim_dir - 1` (se existir).
- **Total de ocorrências:** `lim_dir - lim_esq` em `O(log n)`.

### 5.4 Busca em matriz ordenada (`busca_em_matriz_ordenada`)
Em uma matriz `L x C` onde cada linha é ordenada e `matriz[i][0] > matriz[i - 1][C - 1]`, a matriz inteira equivale a um vetor linear de tamanho `L * C`.
Um índice linear `meio` mapeia diretamente para:

```cpp
int linha = meio / colunas;
int coluna = meio % colunas;
```

Isso resolve a busca em `O(log(L * C))` com `O(1)` de espaço extra. Sempre verifique primeiro se `matriz.empty() || matriz[0].empty()`.

### 5.5 Busca em array rotacionado (`busca_em_array_rotacionado`)
Um vetor ordenado e rotacionado (ex.: `{4, 5, 6, 7, 0, 1, 2}`) tem uma propriedade poderosa: ao escolher `meio`, **pelo menos uma das metades (`[esq, meio]` ou `[meio, dir]`) está estritamente ordenada**.
- Se `v[esq] <= v[meio]`, a metade esquerda está ordenada: teste se `alvo` pertence a `[v[esq], v[meio])`.
- Caso contrário, a metade direita está ordenada: teste se `alvo` pertence a `(v[meio], v[dir]]`.

Com uma comparação extra, ainda descartamos metade do vetor a cada passo (`O(log n)`).

### 5.6 Busca no espaço de respostas (`busca_no_espaco_de_respostas`)
A busca binária não exige um vetor explícito — exige apenas uma **função monotônica de viabilidade** `eh_viavel(x)`:

```text
x:          1   2   3   4   5   6   7   8
viavel(x):  F   F   F   T   T   T   T   T
                        ^
             menor resposta válida!
```

Se `eh_viavel(meio)` é verdadeira, guardamos/encurtamos para a esquerda (`dir = meio`); se é falsa, precisamos de um valor maior (`esq = meio + 1`). É a chave de problemas clássicos como *Koko Eating Bananas*.

---

## 6. Casos extremos obrigatórios do módulo

Verifique sua implementação contra todos estes cenários:
- **Array vazio** (`size() == 0`): cuidado com `size() - 1` em `size_t`! Converta para `int` com `static_cast<int>(v.size())`.
- **Único elemento**: alvo encontrado e alvo ausente (menor e maior).
- **Dois elementos**: onde mais acontecem loops infinitos com `meio == esq`.
- **Alvo menor que todos** e **alvo maior que todos**.
- **Todos os elementos iguais**: testa fronteira esquerda vs fronteira direita.
- **Alvo na primeira posição (`0`) e na última (`n - 1`)**.
- **Limites grandes com risco de overflow**: `esq + dir` ou somas internas exigindo `long long`.

---

## 7. Complexidade esperada

| Padrão | Tempo | Espaço extra |
| --- | --- | --- |
| Busca binária exata / lower / upper bound | `O(log n)` | `O(1)` |
| Busca em matriz `L x C` ordenada | `O(log(L * C))` | `O(1)` |
| Busca em array rotacionado (sem duplicados) | `O(log n)` | `O(1)` |
| Busca no espaço de respostas `[1, M]` com checagem `O(n)` | `O(n log M)` | `O(1)` |

---

## 8. Armadilhas comuns em C++

1. **Usar `std::size_t` para `esq` e `dir`:** quando `dir = meio - 1` com `meio == 0`, um inteiro sem sinal dá a volta para `18446744073709551615` e gera loop infinito ou acesso inválido. Use `int` ou `long long`.
2. **Misturar invariantes:** iniciar `dir = n - 1` com `while (esq < dir)` e `dir = meio` pode ignorar o último elemento.
3. **Loop infinito com `esq = meio`:** se `meio = esq + (dir - esq) / 2` e `dir == esq + 1`, então `meio == esq`. Atualizar `esq = meio` trava o programa!
4. **Overflow na função de viabilidade:** em busca na resposta, somar `(pilha + v - 1) / v` em `int` pode estourar quando há muitas pilhas grandes — acumule em `long long`.
5. **Esquecer o `<=` em array rotacionado:** com 2 elementos (`esq == meio`), `v[esq] <= v[meio]` é necessário para reconhecer a metade esquerda como ordenada.

---

## 9. Mapa do módulo

**Competências (6):** busca exata em intervalo fechado · limite esquerdo (lower bound) · limite direito (upper bound) · busca em matriz ordenada · busca em array rotacionado · busca no espaço de respostas.

**Bosses LeetCode:**
- #704 — Binary Search (Easy)
- #35 — Search Insert Position (Easy)
- #34 — Find First and Last Position of Element in Sorted Array (Medium)
- #33 — Search in Rotated Sorted Array (Medium)
- #875 — Koko Eating Bananas (Medium)

**Etapa opcional pós-módulo:** Vida Real — usando `std::lower_bound`, `std::upper_bound`, `std::equal_range`, `std::partition_point` e `std::ranges` em problemas reais de engenharia.

---

> *"Dividir o problema ao meio não é apenas encurtar a caminhada: é transformar milhões de passos em um punhado de decisões certeiras."* — Beremiz
