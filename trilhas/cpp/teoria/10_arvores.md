# Módulo 10 — Árvores Binárias e BST (C++20)

> **Enigma de Abertura**
> *O enigma das ramificações autossimilares: cada ramo de uma árvore é outra árvore inteira — resolver para um nó e seus dois filhos resolve para a floresta toda.*

---

## 1. A ideia central

Uma **árvore binária** é uma estrutura hierárquica recursiva onde cada nó guarda um valor e ponteiros para no máximo duas subárvores: `left` (esquerda) e `right` (direita).

```cpp
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v, TreeNode* esq = nullptr, TreeNode* dir = nullptr)
        : val(v), left(esq), right(dir) {}
};
```

Terminologia essencial:
- **Raiz:** nó no topo da árvore (sem pai).
- **Folha:** nó sem filhos (`no->left == nullptr && no->right == nullptr`). **Atenção:** um nó com apenas um filho **não é folha**!
- **Altura / profundidade máxima:** número de nós no maior caminho da raiz até uma folha (`nullptr` tem profundidade `0`; apenas a raiz tem profundidade `1`).
- **Árvore degenerada:** quando cada nó tem apenas um filho, a árvore vira uma lista encadeada de altura `h = n` (pior caso para recursão e BST).

---

## 2. DFS: Pré-ordem, Em-ordem e Pós-ordem

A busca em profundidade (*Depth-First Search*) visita toda uma subárvore antes de seguir para a outra. O que muda entre as três ordens é **quando** o nó atual é processado:

| Ordem | Sequência | Uso clássico |
| --- | --- | --- |
| **Pré-ordem** (*preorder*) | Nó → Esquerda → Direita | Clonar/serializar árvore, propagar limites top-down |
| **Em-ordem** (*inorder*) | Esquerda → Nó → Direita | Percorrer BST em ordem crescente |
| **Pós-ordem** (*postorder*) | Esquerda → Direita → Nó | Calcular altura, diâmetro, LCA, liberar memória bottom-up |

```cpp
void dfs_em_ordem(const TreeNode* no, std::vector<int>& saida) {
    if (no == nullptr) {
        return;
    }
    dfs_em_ordem(no->left, saida);
    saida.push_back(no->val);
    dfs_em_ordem(no->right, saida);
}
```

---

## 3. BFS por níveis com `std::queue`

A busca em largura (*Breadth-First Search*) visita a árvore nível por nível usando `std::queue<const TreeNode*>`.

O segredo para separar cada nível em um `std::vector<int>` distinto é **capturar o tamanho da fila no início do nível**:

```cpp
std::queue<const TreeNode*> fila;
if (raiz != nullptr) {
    fila.push(raiz);
}

while (!fila.empty()) {
    const int tamanho_nivel = static_cast<int>(fila.size());
    std::vector<int> nivel;
    nivel.reserve(static_cast<std::size_t>(tamanho_nivel));

    for (int i = 0; i < tamanho_nivel; ++i) {
        const TreeNode* atual = fila.front();
        fila.pop();
        nivel.push_back(atual->val);
        if (atual->left != nullptr) fila.push(atual->left);
        if (atual->right != nullptr) fila.push(atual->right);
    }
    niveis.push_back(std::move(nivel));
}
```

---

## 4. Árvore Binária de Busca (BST) e a invariante `(min, max)`

Em uma **BST válida**:
- **Todos** os nós da subárvore esquerda têm valor **estritamente menor** que o nó atual.
- **Todos** os nós da subárvore direita têm valor **estritamente maior** que o nó atual.

### A armadilha clássica: checar apenas filhos diretos
```text
      10
     /  \
    5    15
        /  \
       6    20   <-- 6 < 15 (filho direto OK), mas 6 < 10 (viola BST!)
```

Para não cair nessa armadilha, propague um intervalo aberto `(minimo, maximo)` de cima para baixo. E em C++, use `long long` (`std::numeric_limits<long long>::lowest()` e `max()`) para evitar overflow quando o nó tem valor `INT_MIN` ou `INT_MAX`:

```cpp
bool validar_intervalo(const TreeNode* no, long long minimo, long long maximo) {
    if (no == nullptr) {
        return true;
    }
    if (no->val <= minimo || no->val >= maximo) {
        return false;
    }
    return validar_intervalo(no->left, minimo, no->val) &&
           validar_intervalo(no->right, no->val, maximo);
}
```

---

## 5. Retorno Bottom-Up: Diâmetro e Menor Ancestral Comum (LCA)

Alguns problemas combinam informações que sobem das duas subárvores:

- **Diâmetro da árvore:** o maior número de arestas entre dois nós quaisquer. Para cada nó, o maior caminho que **passa por ele** tem comprimento `altura(esq) + altura(dir)`, enquanto o valor retornado ao pai é `1 + max(altura(esq), altura(dir))`. Um único DFS pós-ordem resolve tudo em **O(n)**.
- **Menor Ancestral Comum (LCA):** se `raiz` é `nullptr`, `p` ou `q`, retorne `raiz`. Busque na esquerda e na direita: se ambos retornarem não nulo, `raiz` é o LCA; caso contrário, propague o lado não nulo.

---

## 6. Casos extremos obrigatórios do módulo

- **Árvore vazia (`nullptr`)**
- **Apenas raiz** (profundidade 1, diâmetro 0, é folha)
- **Árvore totalmente desbalanceada** (forma de lista)
- **Valores negativos** (incluindo `INT_MIN` e `INT_MAX`)
- **Violação de BST em neto**
- **Valores duplicados em BST** (inválidos sob desigualdade estrita)
- **Nó com apenas um filho** (não confundir com folha)

---

## 7. Complexidade esperada

| Operação | Tempo | Espaço extra |
| --- | --- | --- |
| DFS (pré/em/pós), altura, inversão, diâmetro, LCA | O(n) | O(h) pilha (O(log n) balanceada, O(n) degenerada) |
| BFS por níveis | O(n) | O(w) largura máxima da árvore (até O(n)) |
| Busca em BST | O(h) | O(1) iterativa ou O(h) recursiva |
| Validação de BST | O(n) | O(h) |

---

## 8. Mapa do módulo

**Competências (6):** DFS (pré/em/pós) · altura, profundidade e folhas · transformação e comparação estrutural · BFS por níveis · propriedades de BST com limites `(min, max)` · ancestral comum (LCA) e diâmetro.

**Bosses LeetCode:**
- #104 — Maximum Depth of Binary Tree (Easy)
- #226 — Invert Binary Tree (Easy)
- #102 — Binary Tree Level Order Traversal (Medium)
- #98 — Validate Binary Search Tree (Medium)

**Etapa opcional pós-módulo:** Vida Real — `std::map`/`std::set` (Red-Black Tree), `std::priority_queue` (heap binário), menus hierárquicos, árvores de regras (AST) e auditoria de diretórios.
