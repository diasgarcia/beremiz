# Roadmap dos 11 módulos

O currículo completo está definido em `.beremiz/curriculo/modulos/` e soma **11 módulos**, **79 competências atômicas**, **46 Bosses reais do LeetCode** e **33 cenários opcionais de Vida Real**.

<div class="beremiz-stats">
  <div class="beremiz-stat"><strong>11</strong><span>Módulos progressivos</span></div>
  <div class="beremiz-stat"><strong>79</strong><span>Competências atômicas</span></div>
  <div class="beremiz-stat"><strong>46</strong><span>Bosses LeetCode</span></div>
  <div class="beremiz-stat"><strong>33</strong><span>Práticas Vida Real</span></div>
</div>

| # | Módulo | Competências centrais | Bosses reais (LeetCode) |
| :-: | --- | --- | --- |
| 01 | **Arrays e loops** | Acumulação, contagem, extremos sem assumir zero, busca linear, prefix sum, vizinhos, matriz 2D | `#1480` Running Sum · `#1672` Richest Customer Wealth · `#485` Max Consecutive Ones · `#724` Find Pivot Index |
| 02 | **Strings** | Percurso de caracteres, construção `O(n)`, palíndromo, máquina de estados, sentinela, prefixo comum, frequência ASCII | `#344` Reverse String · `#14` Longest Common Prefix · `#125` Valid Palindrome · `#28` First Occurrence |
| 03 | **HashMap e HashSet** | Pertinência `O(1)`, duplicados, frequência genérica, complemento em passagem única, bijeção, agrupamento canônico, prefix sum + hash | `#217` Contains Duplicate · `#242` Valid Anagram · `#1` Two Sum · `#49` Group Anagrams · `#560` Subarray Sum Equals K |
| 04 | **Dois ponteiros** | Ponteiros convergentes, par ordenado, escrita in-place `O(1)`, mesclagem, pular duplicados, escolha gulosa, redução k-Sum | `#283` Move Zeroes · `#167` Two Sum II · `#11` Container With Most Water · `#15` 3Sum |
| 05 | **Janela deslizante** | Janela fixa `k`, expansão/encolhimento com invariante, unicidade na janela, menor janela válida, orçamento de `k` substituições | `#121` Best Time to Buy/Sell Stock · `#209` Minimum Size Subarray Sum · `#3` Longest Substring · `#424` Repeating Character Replacement |
| 06 | **Pilha e fila** | LIFO segura, pares aninhados, RPN, pilha auxiliar `min O(1)`, pilha monotônica, fila real/deque `O(1)`, fila com duas pilhas | `#20` Valid Parentheses · `#155` Min Stack · `#150` Evaluate RPN · `#739` Daily Temperatures |
| 07 | **Busca binária** | Intervalo fechado sem loop infinito, `lower_bound`, `upper_bound`, matriz ordenada, array rotacionado, busca no espaço de respostas | `#704` Binary Search · `#35` Search Insert Position · `#34` First/Last Position · `#33` Rotated Sorted Array · `#875` Koko Eating Bananas |
| 08 | **Recursão e backtracking** | Caso-base convergente, divisão e conquista, árvore incluir/excluir, cópia de estado na folha, permutações com visitados, poda | `#509` Fibonacci Number · `#78` Subsets · `#46` Permutations · `#39` Combination Sum |
| 09 | **Lista encadeada** | Percurso seguro com nulo, nó sentinela (`dummy`), inversão in-place, mesclagem, ponteiro lento/rápido (Floyd), distância fixa `n` | `#206` Reverse Linked List · `#21` Merge Two Lists · `#141` Linked List Cycle · `#19` Remove Nth Node From End |
| 10 | **Árvores** | DFS (pré/em/pós-ordem), altura/folhas, inversão/simetria, BFS por níveis, validação BST com limites `(min, max)`, LCA e diâmetro | `#104` Maximum Depth · `#226` Invert Binary Tree · `#102` Level Order Traversal · `#98` Validate BST |
| 11 | **Grafos** | Lista de adjacência, DFS/BFS com visitados, grids 2D/componentes conexos, menor caminho não ponderado (BFS multi-origem), clonagem, ordenação topológica | `#200` Number of Islands · `#133` Clone Graph · `#994` Rotting Oranges · `#207` Course Schedule |

> Quer ver todos os 11 módulos implementados e validados na prática? Explore os [Exemplos reais (`exemplo-py` e `exemplo-cpp`)](../primeiros-passos/exemplo-real.md).
