# Módulo 08 — Recursão e Backtracking na Vida Real (C++20)

Depois de construir subconjuntos, permutações e combinações na mão, vale conhecer o que a biblioteca padrão C++20 oferece — e, principalmente, **quando substituir a recursão por abordagens iterativas** para garantir estabilidade em produção.

---

## 1. Geradores prontos de permutações (`<algorithm>`)

Quando você precisa iterar sobre todas as permutações únicas de uma coleção pequena (ex.: roteamento com poucos pontos, testes exaustivos de ordem de eventos), `std::next_permutation` faz tudo *in-place* e já trata elementos duplicados automaticamente:

```cpp
#include <algorithm>
#include <vector>

std::vector<int> itens = {3, 1, 2};
std::sort(itens.begin(), itens.end()); // OBRIGATÓRIO para visitar todas!

do {
    // processa a permutação atual em itens
} while (std::next_permutation(itens.begin(), itens.end()));
```

### Detalhes importantes
- **Ordem lexicográfica:** `std::next_permutation` avança para a próxima permutação estritamente maior e retorna `false` ao dar a volta para a menor.
- **Armadilha clássica:** se você esquecer `std::sort` antes do laço `do { ... } while`, perderá todas as permutações lexicograficamente menores que a entrada inicial.
- **Custo:** cada chamada custa `O(n)` no pior caso, mas **O(1) amortizado** ao percorrer todas as `n!` permutações (em média, pouquíssimos elementos no sufixo mudam).
- **Simétrico:** `std::prev_permutation` percorre da maior para a menor.

---

## 2. Memoização idiomática em C++20

Quando uma recursão visita os mesmos subproblemas repetidamente:
- **Domínio inteiro denso (`0..n`):** prefira `std::vector<long long>` inicializado com sentinela (ex.: `-1`). Acesso `O(1)` real, contíguo em cache e sem custo de hashing.
- **Chaves esparsas ou compostas (ex.: pares `(estado, mascara)` ou strings):** use `std::unordered_map` (ou `std::map` se não quiser definir hash customizado).

---

## 3. Evitando *Stack Overflow*: recursão -> pilha explícita

Em serviços de produção, a *call stack* de uma thread é limitada (tipicamente `1 MB` no Windows e `8 MB` no Linux). Uma árvore de diretórios, um documento JSON ou um grafo linear com `50.000` níveis de profundidade derruba facilmente uma função recursiva com *segmentation fault / stack overflow*.

A conversão para **pilha explícita no heap** (`std::vector`) é direta e idiomática:

```cpp
std::vector<int> pilha;
pilha.push_back(raiz);

while (!pilha.empty()) {
    int atual = pilha.back();
    pilha.pop_back();
    // processa atual e empilha filhos
    for (int filho : filhos[atual]) {
        pilha.push_back(filho);
    }
}
```

Como `std::vector` aloca no heap, suporta milhões de níveis sem risco de estourar a pilha do processo — além de ser fácil de inspecionar e pausar.

---

## 4. Produto cartesiano iterativo (variantes de catálogo)

Gerar combinações entre múltiplos atributos independentes (ex.: `cor x tamanho x voltagem`) pode ser feito iterativamente camada por camada, reservando exatamente o tamanho final com `reserve()` para evitar realocações repetidas.

---

## 5. Tabela de custos e critérios de escolha

| Técnica | Complexidade | Quando usar em produção |
| --- | --- | --- |
| `std::next_permutation` | `O(1)` amortizado por passo (`O(n! · n)` se copiar tudo) | Enumeração exaustiva de ordens para `n <= 10` |
| Memoização em `std::vector` | `O(estados · transições)` | Subproblemas sobrepostos com índices inteiros densos |
| Pilha explícita (`std::vector`) | `O(V + E)` tempo e memória no heap | Travessia de árvores/JSON/diretórios de profundidade arbitrária |
| Backtracking manual com poda | Depende do corte de ramos | Problemas com restrições fortes (horários, Sudoku, alocação) onde gerar tudo antes seria inviável |

> **Regra de ouro:** use `std::next_permutation` quando precisa testar todas as ordens possíveis de um conjunto pequeno; use **backtracking com poda** quando pode descartar prefixos inválidos cedo; e use **pilha explícita** sempre que a profundidade vier de entrada externa não confiável.
