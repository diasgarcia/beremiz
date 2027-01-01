# Módulo 04 — Dois Ponteiros (C++20)

> **Enigma de Abertura**
> *O enigma dos dois viajantes que se encontram no meio da estrada: quando há ordem ou simetria, dois índices coordenados dispensam loops aninhados e memória extra.*

---

## 1. A ideia central

A técnica de **dois ponteiros** (*two pointers*) coordena dois índices que percorrem uma ou duas sequências de maneira disciplinada. Como cada ponteiro avança monotonicamente (no máximo `n` passos no total), problemas que pareciam exigir **O(n²)** ou memória auxiliar **O(n)** passam a rodar em **O(n)** e **O(1)** de espaço extra.

Em C++20, quase sempre usamos **índices inteiros** (`int` ou `std::ptrdiff_t`) em `std::vector` ou `std::string`, mantendo uma **invariante** explícita sobre o que já foi processado e o que falta analisar.

---

## 2. Os quatro padrões fundamentais

### 2.1 Ponteiros opostos convergentes (`ponteiros_opostos_convergentes`)
Um ponteiro nasce no início (`esq = 0`) e outro no fim (`dir = n - 1`), caminhando um em direção ao outro enquanto `esq < dir`:

```cpp
int esq = 0;
int dir = static_cast<int>(v.size()) - 1;
while (esq < dir) {
    // analisa v[esq] e v[dir] e decide qual ponteiro mover
}
```

Usado em: palíndromos, inversões, quadrados de vetor ordenado, soma de par em vetor ordenado e escolha gulosa por extremidades.

### 2.2 Busca de par em vetor ordenado (`busca_par_ordenado`)
Quando o vetor está ordenado em ordem não decrescente:
- Se `v[esq] + v[dir] < alvo`: como `v[dir]` já é o maior disponível, aumentar `esq` é o único jeito de aumentar a soma (`++esq`).
- Se `v[esq] + v[dir] > alvo`: como `v[esq]` já é o menor disponível, diminuir `dir` é o único jeito de reduzir a soma (`--dir`).
- Se igual: par encontrado!

Cada comparação descarta uma linha ou coluna inteira da matriz de pares em O(1).

### 2.3 Leitura e escrita in-place (`leitura_e_escrita_in_place`)
Um ponteiro **lento** (`escrita`) marca onde gravar o próximo elemento válido; um ponteiro **rápido** (`leitura`) explora todo o vetor:

```cpp
std::size_t escrita = 0;
for (std::size_t leitura = 0; leitura < nums.size(); ++leitura) {
    if (manter(nums[leitura])) {
        nums[escrita] = nums[leitura];
        ++escrita;
    }
}
```

**Invariante:** ao final de cada iteração, `nums[0..escrita)` contém exatamente os elementos válidos encontrados em `nums[0..leitura]`, preservando a ordem relativa, com **O(1)** de espaço extra.

### 2.4 Mesclagem de duas sequências ordenadas (`mesclagem_duas_sequencias`)
Com `i` percorrendo `a` e `j` percorrendo `b`, comparamos `a[i]` e `b[j]`, gravamos o menor e avançamos apenas aquele ponteiro. Quando uma das listas termina, copiamos o restante da outra em tempo linear **O(n + m)**.

---

## 3. Escolha gulosa nas extremidades (`escolha_gulosa_extremidades`)

No clássico *Container With Most Water*, a água retida entre `esq` e `dir` é:

`area = (dir - esq) * min(alturas[esq], alturas[dir])`

Por que sempre avançamos o ponteiro da **menor parede**?
- Ao aproximar `esq` e `dir`, a largura `(dir - esq)` **sempre diminui**.
- Se movêssemos a parede **maior**, o mínimo continuaria limitado pela parede menor (ou ficaria ainda menor) — logo a área nunca poderia melhorar.
- Mover a parede **menor** é a única chance de encontrar uma parede mais alta que compense a perda de largura.

---

## 4. Redução k-Sum para 2-Sum e pular duplicados (`pular_duplicados_ordenado`, `reducao_k_sum_para_2_sum`)

Para encontrar todas as triplas únicas `a + b + c == 0` (*3Sum*) sem usar `HashSet`:
1. Ordene uma cópia do vetor em **O(n log n)**.
2. Fixe o primeiro elemento `i`: se `i > 0 && v[i] == v[i - 1]`, **pule** (evita repetir o mesmo `a`).
3. No sufixo `[i + 1, n - 1]`, rode dois ponteiros procurando soma `-v[i]`.
4. Ao encontrar uma tripla válida, registre-a e avance `esq` enquanto `esq < dir && v[esq] == v[esq - 1]` (e o mesmo para `dir`), garantindo unicidade em **O(n²)** total.

---

## 5. Armadilhas comuns em C++20

1. **Underflow de `std::size_t` ao decrementar `dir`:**
   ```cpp
   // PERIGO: se v estiver vazio, v.size() - 1 vira 18446744073709551615!
   std::size_t dir = v.size() - 1;

   // SEGURO: usar int ou std::ptrdiff_t (ou retornar antes se v.size() < 2)
   int dir = static_cast<int>(v.size()) - 1;
   ```
2. **Esquecer `esq < dir` dentro de laços internos** ao pular espaços, pontuação ou elementos duplicados.
3. **Overflow de `int` em somas ou áreas:** `nums[esq] + nums[dir]` ou `(dir - esq) * altura` podem estourar 32 bits; faça o cálculo em `long long`.
4. **Mutar entrada que deveria ser somente leitura:** use `const std::vector<int>&` quando o contrato proibir modificação e `std::vector<int>&` somente em algoritmos explicitamente *in-place*.
5. **Pular duplicados no momento errado:** só pule valores iguais depois de verificar/registrar o candidato atual, nunca antes do primeiro elemento da série.

---

## 6. Casos extremos obrigatórios do módulo

- **Array vazio** (`{}`).
- **Um ou dois elementos** (limites de `esq < dir` e `n - 2` em 3Sum).
- **Todos iguais** (`{0, 0, 0, 0}` em 3Sum deve gerar apenas uma tripla `{0, 0, 0}`).
- **Todos negativos ou todos positivos** (sem solução em 3Sum; quadrados ordenados totalmente invertidos).
- **Duplicados consecutivos no início e no fim** (testa rigor do salto de duplicados).
- **Sem solução** (devolver `{}` ou `0` conforme o contrato).
- **Alturas com zero** (área zero não pode quebrar atualização do máximo).

---

## 7. Complexidade esperada

| Padrão | Tempo | Espaço extra |
| --- | --- | --- |
| Ponteiros convergentes (palíndromo, Two Sum II, Container) | O(n) | O(1) |
| Leitura/escrita in-place (Move Zeroes, remover duplicados) | O(n) | O(1) |
| Mesclagem de duas sequências ordenadas | O(n + m) | O(n + m) saída |
| 3Sum (ordenação + fixar `i` + dois ponteiros) | O(n²) | O(1) auxiliar (ou O(n) se copiar entrada) |

---

## 8. Mapa do módulo

**Bosses LeetCode do módulo:**
- **#283 — Move Zeroes** (Easy)
- **#167 — Two Sum II - Input Array Is Sorted** (Medium)
- **#11 — Container With Most Water** (Medium)
- **#15 — 3Sum** (Medium)

**Etapa opcional pós-módulo:** Vida Real — algoritmos da STL C++20 (`std::stable_partition`, `std::erase_if`, `std::unique`, `std::merge`, `std::span`) aplicados a logs, ETL e livros de ordens.

---

> *"Quando dois viajantes conhecem a ordem da estrada, encontram a resposta na metade do passo."* — Beremiz
