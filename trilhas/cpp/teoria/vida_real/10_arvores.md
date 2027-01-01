# Módulo 10 — Vida Real: Árvores na STL do C++20 e Engenharia

Nos fundamentos, você construiu travessias DFS/BFS, validação de BST e agregações bottom-up diretamente sobre `TreeNode*`. No dia a dia em C++20, árvores aparecem tanto **escondidas dentro da STL** (árvores rubro-negras e heaps) quanto **explícitas no domínio** (menus hierárquicos, árvores de diretórios, DOM, JSON e ASTs de regras/expressões).

---

## 1. Árvores prontas na biblioteca padrão (C++20)

| Estrutura de Árvore | Contêiner STL | Header | Garantia interna |
| --- | --- | --- | --- |
| BST auto-balanceada (chave → valor) | `std::map<K, V>` | `<map>` | Árvore Rubro-Negra (altura O(log n)) |
| BST auto-balanceada (chaves únicas ordenadas) | `std::set<T>` | `<set>` | Árvore Rubro-Negra |
| BST com chaves repetidas | `std::multimap` / `std::multiset` | `<map>` / `<set>` | Árvore Rubro-Negra |
| Heap binário (fila de prioridade) | `std::priority_queue<T, Container, Cmp>` | `<queue>` | Árvore binária completa sobre `std::vector` |

---

## 2. Custos reais Big-O na STL

| Operação | `std::map` / `std::set` | `std::unordered_map` | `std::priority_queue` |
| --- | --- | --- | --- |
| Inserir | O(log n) garantido | O(1) médio / O(n) pior | O(log n) |
| Buscar chave exata | O(log n) | O(1) médio | — |
| Menor / maior elemento | O(1) (`begin()`/`rbegin()`) | O(n) | O(1) (`top()`) |
| Busca por intervalo (`lower_bound`, `upper_bound`) | **O(log n)** | O(n) | — |
| Percurso em ordem crescente | **O(n)** (em-ordem na RB-Tree) | Precisa ordenar O(n log n) | O(n log n) removendo |

### Quando escolher `std::map` em vez de `std::unordered_map`
- Quando você precisa de **chaves sempre ordenadas** (ex.: renderizar filhos de um menu em ordem alfabética sem reordenar a cada consulta).
- Quando precisa de **consultas de faixa** (`lower_bound`, `upper_bound`, antecessor/sucessor).
- Quando precisa de **pior caso garantido O(log n)** sem risco de degradação por colisão de hash.

### Min-heap para Top-K com `std::priority_queue`
Por padrão, `std::priority_queue<T>` é um **max-heap** (`std::less<T>`). Para manter os **K maiores itens** de uma árvore de arquivos em **O(n log k)** tempo e **O(k)** memória, use um **min-heap** (`std::greater<T>`) e descarte o menor sempre que o tamanho ultrapassar `k`.

---

## 3. Árvores explícitas no domínio de software

Em sistemas reais, nós têm **N filhos** (`std::vector<No>` ou índice por ID em `std::unordered_map`):
1. **Hierarquias vindas de banco relacional:** tabelas com `(id, pai_id, nome)` montam uma floresta agrupando filhos por `pai_id` e percorrendo em pré-ordem.
2. **Motores de regras e ASTs (feature flags, filtros SQL/busca):** nós operadores (`AND`, `OR`, `NOT`) e folhas predicado (`campo == valor`) avaliados recursivamente com curto-circuito.
3. **Sistemas de arquivos e árvores de custo:** agregação pós-ordem (`tamanho(dir) = soma(tamanho(filhos))`) calcula subtotais em uma única passada.

---

## 4. Armadilhas comuns em C++20

1. **Comparador invertido no `std::priority_queue`:** `std::greater<>` gera **min-heap** (o menor fica no `top()`), ao contrário de `std::sort`.
2. **`operator[]` em `std::map` insere chave padrão:** ao apenas consultar sem querer criar entradas vazias, prefira `find()` ou `contains()` (C++20).
3. **Recursão muito profunda em dados não confiáveis:** árvores vindas de entrada externa podem ter ciclos ou profundidade maliciosa; valide referências antes de percorrer.
