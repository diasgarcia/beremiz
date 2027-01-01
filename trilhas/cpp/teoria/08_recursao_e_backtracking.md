# Módulo 08 — Recursão e Backtracking (C++20)

> **Enigma de Abertura**
> *O enigma dos espelhos que se diminuem: todo problema recursivo se sustenta em dois pilares — saber exatamente quando parar e garantir que cada passo encolhe o caminho.*

---

## 1. A ideia central

**Recursão** é resolver um problema expressando-o em termos de uma versão menor de si mesmo. Toda função recursiva correta tem duas partes obrigatórias:

1. **Caso-base:** a menor instância que pode ser respondida diretamente, sem nova chamada.
2. **Passo recursivo convergente:** reduz o problema em direção ao caso-base.

Cada chamada empilha um *stack frame* na **pilha de chamadas (call stack)** contendo parâmetros, variáveis locais e endereço de retorno. Quando o caso-base retorna, a pilha se desenrola resolvendo cada nível pendente.

```cpp
long long fatorial(int n) {
    if (n <= 1) {
        return 1;                  // caso-base
    }
    return n * fatorial(n - 1);    // redução estrita: n -> n - 1
}
```

Se o caso-base faltar ou o argumento não encolher, o programa causa **estouro de pilha (*stack overflow*)**.

---

## 2. Divisão e conquista

Em vez de diminuir o problema de `n` para `n - 1` (profundidade `O(n)`), a **divisão e conquista** parte o problema em frações (geralmente metades), reduzindo a profundidade para `O(log n)`.

Exemplo clássico — exponenciação rápida:
- `a^0 = 1`
- Se `e` é par: `a^e = (a^(e/2)) * (a^(e/2))`
- Se `e` é ímpar: `a^e = (a^(e/2)) * (a^(e/2)) * a`

Atenção à armadilha clássica: **calcule `metade = potencia(a, e / 2)` uma única vez**. Chamar `potencia(a, e / 2) * potencia(a, e / 2)` duas vezes transforma um algoritmo `O(log e)` em `O(e)`!

---

## 3. Backtracking: escolher -> explorar -> desfazer

Quando o objetivo é listar **todas** as configurações válidas (subconjuntos, combinações, permutações), modelamos as escolhas como uma **árvore de decisão**.

Em C++20, o padrão idiomático mantém um único vetor mutável `atual` passado por **referência** (`std::vector<int>&`), evitando cópias caras em cada nó interno:

```cpp
void explorar(int indice,
              const std::vector<int>& nums,
              std::vector<int>& atual,
              std::vector<std::vector<int>>& resultados) {
    if (indice == static_cast<int>(nums.size())) {
        resultados.push_back(atual); // cópia do estado na folha!
        return;
    }

    // Ramo 1: excluir nums[indice]
    explorar(indice + 1, nums, atual, resultados);

    // Ramo 2: escolher -> explorar -> desfazer
    atual.push_back(nums[indice]);
    explorar(indice + 1, nums, atual, resultados);
    atual.pop_back();
}
```

### Por que a cópia na folha é segura em C++?
Em C++, `resultados.push_back(atual)` faz uma **cópia por valor** do vetor `atual` no instante exato em que chegamos à folha. Assim, os `pop_back()` posteriores nunca corrompem os resultados já armazenados — ao contrário de linguagens onde listas são armazenadas por referência compartilhada (onde esquecer `.copy()` deixa todos os resultados vazios).

Ainda assim, o erro equivalente em C++ existe: guardar ponteiros ou referências para `atual` ou esquecer o `atual.pop_back()` na volta da recursão!

---

## 4. Restrições do modo `fundamentos`

No modo `fundamentos` deste módulo, queremos construir a mecânica de recursão e backtracking manualmente. O lint pedagógico proíbe:
- `std::next_permutation`
- `std::prev_permutation`
- Bibliotecas externas fora da biblioteca padrão

Observe que `std::sort` já é permitido aqui quando necessário para ordenar candidatos antes de aplicar poda ou eliminar duplicados.

---

## 5. Competências do módulo (mapa de estudo)

### 5.1 Caso-base e redução (`caso_base_e_reducao`)
Garantir parada clara e redução monotônica do parâmetro. Em subproblemas sobrepostos (como Fibonacci), observar a diferença entre recursão pura `O(2^n)` e recursão com memoização `O(n)`.

### 5.2 Divisão e conquista (`divisao_e_conquista`)
Quebrar o tamanho do problema pela metade e combinar os resultados sem recalcular o mesmo subproblema duas vezes.

### 5.3 Árvore de decisão incluir/excluir (`arvore_decisao_incluir_excluir`)
A cada índice, bifurcar entre incluir ou não o elemento atual, gerando `2^n` subconjuntos.

### 5.4 Cópia de estado na folha (`copia_estado_folha`)
Registrar uma cópia imutável do estado atual ao atingir uma solução completa e manter o estado mutável limpo via `pop_back()` no retorno.

### 5.5 Permutações com vetor de visitados (`permutacoes_com_visitados`)
Para permutações, qualquer elemento ainda não utilizado pode ocupar a próxima posição. Usamos `std::vector<bool>& usados` (ou `std::vector<char>& usados`) com o par simétrico:

```cpp
usados[i] = true;
atual.push_back(nums[i]);
explorar(...);
atual.pop_back();
usados[i] = false;
```

Quando a entrada tem **duplicados**, ordenamos uma cópia primeiro e ignoramos `nums[i] == nums[i - 1]` sempre que `!usados[i - 1]` — garantindo que elementos iguais só entrem em uma única ordem relativa por nível.

### 5.6 Combinações e poda (`combinacoes_e_poda`)
Em combinações, a ordem não importa (`{2, 3}` é o mesmo que `{3, 2}`). Passamos um parâmetro `inicio` para que o laço só escolha índices `i >= inicio`:
- Sem reutilização do mesmo elemento: chamar recursivamente com `i + 1`.
- Com reutilização permitida (ex.: *Combination Sum*): chamar recursivamente com `i`.

**Poda (pruning):** se o vetor de candidatos estiver ordenado e `candidatos[i] > restante`, nenhum elemento posterior servirá — podemos encerrar o laço imediatamente com `break`, cortando ramos inteiros da árvore.

---

## 6. Casos extremos obrigatórios do módulo

- **Caso-base zero ou entrada vazia:** `n == 0` ou `nums = {}` (lembre-se: o conjunto das partes de `{}` é `{{}}`, com 1 subconjunto — o conjunto vazio!).
- **Único elemento:** `nums = {7}` gera `{{}, {7}}` em subconjuntos e `{{7}}` em permutações.
- **Sem combinação válida:** quando nenhum caminho atinge o alvo, retornar lista vazia `{}`.
- **Elementos duplicados na entrada:** evitar gerar resultados repetidos.
- **Alvo exato em um único elemento:** garantir que o caso `restante == 0` registra a folha imediatamente.
- **Profundidade de recursão:** evitar recomputação exponencial onde há memoização ou divisão pela metade.

---

## 7. Complexidade esperada

| Padrão | Tempo | Espaço extra (pilha + estado) |
| --- | --- | --- |
| Redução linear simples (ex.: dígitos) | `O(log10 n)` | `O(log10 n)` |
| Fibonacci com memoização | `O(n)` | `O(n)` |
| Exponenciação rápida | `O(log e)` | `O(log e)` |
| Subconjuntos (`2^n` folhas) | `O(n · 2^n)` | `O(n)` (excluindo saída) |
| Permutações (`n!` folhas) | `O(n · n!)` | `O(n)` (excluindo saída) |
| Combinações `C(n, k)` com poda | `O(k · C(n, k))` | `O(k)` (excluindo saída) |

---

## 8. Armadilhas comuns em C++

1. **Esquecer o `pop_back()` ou `usados[i] = false`:** polui todos os ramos irmãos da árvore.
2. **Passar `std::vector<int>` por valor em vez de referência no backtracking:** cria cópias `O(n)` em cada nó da árvore, degradando memória e tempo.
3. **Chamar duas vezes o mesmo subproblema na divisão e conquista:** destrói o ganho logarítmico.
4. **Confundir `i + 1` com `inicio + 1` em combinações:** passar `inicio + 1` gera combinações repetidas e elementos reutilizados indevidamente.
5. **Recursão profunda sem limite:** a pilha padrão no Windows/Linux costuma ter 1 MB a 8 MB; dezenas de milhares de chamadas encadeadas podem causar *stack overflow* (na etapa Vida Real veremos como converter para pilha explícita).

---

## 9. Mapa do módulo

**Competências (6):** caso-base e redução · divisão e conquista · árvore de decisão incluir/excluir · cópia de estado na folha · permutações com visitados · combinações e poda.

**Bosses LeetCode:**
- #509 — Fibonacci Number (Easy)
- #78 — Subsets (Medium)
- #46 — Permutations (Medium)
- #39 — Combination Sum (Medium)

**Etapa opcional pós-módulo:** Vida Real — usando `std::next_permutation`, geração iterativa de variantes e conversão de recursão profunda para pilha explícita.

---

> *"Toda jornada ramificada parece infinita até que aprendemos a dar um passo, medir o terreno e recuar com a mochila exatamente como estava."* — Beremiz
