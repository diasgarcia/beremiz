# Módulo 01 — Arrays e Loops (C++20)

> **Enigma de Abertura**
> *O enigma da caravana em fila: antes de criar atalhos, é preciso saber caminhar por cada posição sem perder a conta nem sair da estrada.*

---

## 1. A ideia central

Um array é uma **fileira ordenada de posições numeradas**. Em C++, a ferramenta idiomática para isso é o `std::vector<T>`:

```cpp
std::vector<int> numeros = {10, 20, 30, 40};
//  posição (índice):          0   1   2   3
//  numeros[0] == 10, numeros[3] == 40
//  numeros.size() == 4
```

Pontos que você vai usar em **todos** os exercícios do módulo:

- Os índices começam em **0** e vão até `size() - 1`.
- `v.size()` devolve `std::size_t` (um inteiro **sem sinal**). Guarde isso no bolso: é a origem da maior parte dos bugs de loop em C++.
- Para percorrer sem modificar, leia pelo índice: `v[i]`.
- Para **não copiar à toa**, toda função que recebe um vetor e não o altera deve usar `const std::vector<int>&`:

```cpp
// idiomático: sem cópia, somente leitura
int minhaFuncao(const std::vector<int>& v) {
    // ...
}
```

- Para devolver um vetor novo, devolva `std::vector<int>` (por valor; o compilador move/elide).
- Matriz 2D em C++ é um vetor de vetores: `std::vector<std::vector<int>>`.

### 1.1 A armadilha do `size_t` em loop reverso

```cpp
// PERIGO: quando v está vazio, v.size() - 1 "dá a volta" e vira um número gigante.
for (std::size_t i = v.size() - 1; i >= 0; --i) { /* ... */ }

// SEGURO: índice com sinal (convertendo o tamanho) ou condição bem pensada.
for (int i = static_cast<int>(v.size()) - 1; i >= 0; --i) { /* ... */ }
```

Em vetor vazio, o primeiro loop tenta acessar memória inválida. O segundo simplesmente não executa nenhuma iteração.

---

## 2. O laço manual é o protagonista

No modo `fundamentos` deste módulo, o objetivo é **construir o músculo do percurso manual**. Continue usando:

```cpp
for (int i = 0; i < static_cast<int>(v.size()); ++i) {
    // acesso por índice
}

for (int x : v) {   // range-for: ótimo quando só precisa do valor
    // ...
}
```

O que **não** usar ainda neste módulo (o lint pedagógico do motor sinaliza):

- `std::accumulate`, `std::transform`, `std::copy_if`, `std::count_if`, `std::max_element`, `std::min_element`
- `std::sort`, `std::stable_sort`
- `std::unordered_map`, `std::unordered_set`, `std::map`, `std::set` (antes do Módulo 3)
- `<regex>` e `std::binary_search` / `std::lower_bound` / `std::upper_bound`
- Bibliotecas externas fora da biblioteca padrão

Esses atalhos serão liberados na etapa opcional **Vida Real**, depois que você dominar o custo real de cada operação.

---

## 3. As competências do módulo (mapa de estudo)

### 3.1 Acumulação linear (`acumulacao_linear`)
Guardar um acumulador e atualizá-lo a cada elemento com o **elemento neutro correto**:

| Operação | Elemento neutro | Vetor vazio devolve |
| --- | --- | --- |
| Soma | `0` (ou `0LL` se puder estourar) | `0` |
| Produto | `1` | `1` |
| Concatenação | vazio | vazio |

### 3.2 Contagem condicional (`contagem_condicional`)
Contador começa em `0`; incremente quando a condição do elemento for verdadeira. Um único laço, uma única passada.

### 3.3 Extremos: máximo e mínimo (`extremos_max_min`)
**Nunca** inicialize o máximo em `0` nem o mínimo em `0`: assim você erra quando todos os valores são negativos.
O jeito robusto é validar entrada vazia e inicializar com o **primeiro elemento** (`v[0]`), ou usar `std::numeric_limits<int>::lowest()` / `max()` quando fizer sentido.

### 3.4 Busca linear: existência (`busca_linear_existencia`)
Encontrou o alvo? **Retorne imediatamente** (*early return*). Terminou o laço sem achar? Retorne `false`.

### 3.5 Busca linear: índice (`busca_linear_indice`)
- **Primeira posição:** percorra do início e retorne o índice no primeiro casamento.
- **Última posição:** percorra do fim para o início **ou** atualize a resposta a cada casamento.
- Alvo ausente: use uma **sentinela**, tipicamente `-1` (índice válido nunca é negativo). Documente isso na assinatura/enunciado.

### 3.6 Construção de novo array (`construcao_novo_array`)
Transforme/inverta **sem mutar a entrada**. Em C++, duas formas limpas:

```cpp
std::vector<int> res;
res.reserve(v.size());      // evita realocações
for (int x : v) {
    res.push_back(/* valor transformado */);
}
// ou pré-dimensionar: std::vector<int> res(v.size()); e preencher res[i]
```

Cuidado com o tamanho fixo: se usar `std::vector<int> res(v.size());` e depois `push_back`, o vetor cresce **mais** que o original (ficam zeros no início).

### 3.7 Comparação de vizinhos (`comparacao_vizinhos`)
Para comparar `v[i]` com o vizinho anterior, comece o índice em `1` (e trate o caso de vetor vazio/unitário). Para comparar com o próximo, pare em `size() - 2`.
A regra de ouro: **nenhum acesso fora de `[0, size() - 1]`**; cada limite merece uma checagem mental.

### 3.8 Sequência consecutiva (`sequencia_consecutiva`)
Padrão de **contador de correnteza** (*streak*):

- condição verdadeira → `atual++`;
- condição quebra → `atual = 0`;
- a cada passo, `melhor = max(melhor, atual)`.

Pense também em vetor vazio: a maior sequência é `0`.

### 3.9 Soma de prefixo (`soma_prefixo`)
`prefixo[i]` guarda a soma de `v[0]` até `v[i]`. Com uma passada você preenche o vetor de soma acumulada; com a soma total você calcula a **soma à direita** de cada posição (soma total menos a soma à esquerda menos o próprio elemento). Esse raciocínio abre portas para problemas como *Find Pivot Index*.

Use `long long` quando a soma dos valores puder passar de `INT_MAX` (~2,1 bilhões).

### 3.10 Pares por força bruta (`pares_forca_bruta`)
Loops aninhados com `j` começando em `i + 1` visitam cada par `(i, j)` exatamente uma vez:

```cpp
for (int i = 0; i < n; ++i) {
    for (int j = i + 1; j < n; ++j) {
        // analisa o par v[i], v[j]
    }
}
```

Isso custa **O(n²)**. É a base para entender por que a versão com hash (Módulo 3) será O(n).

### 3.11 Matriz 2D básica (`matriz_2d_basica`)
`std::vector<std::vector<int>>` tem **linhas** (`matriz.size()`) e **colunas** (`matriz[0].size()`, sempre checando se há linhas).
- Soma de cada **linha**: loop externo em `i`, interno em `j`.
- Soma de cada **coluna**: a mesma travessia, acumulando por `j`.

---

## 4. Casos extremos obrigatórios do módulo

Todo exercício será testado nestes territórios — pense neles **antes** de escrever o loop:

- **array vazio** — `size() == 0`: não acesse `v[0]` sem checar.
- **único elemento** — loops que comparam vizinhos e contadores precisam funcionar com `n = 1`.
- **todos negativos** — nunca inicialize extremos com `0`.
- **todos zeros** — cuidado com divisão por zero e condições de produto/tamanho.
- **todos iguais** — primeira vs última posição, e reset de sequência.
- **alvo no início** — *early return* deve pegar índice `0`.
- **alvo no fim** — o laço deve incluir `n - 1`.
- **alvo ausente** — sentinela correta (`-1` para índice, `false` para existência).
- **valores grandes** — somas/produtos podem estourar `int`: use `long long` quando o enunciado permitir.

---

## 5. Complexidade esperada

| Padrão | Tempo | Espaço extra |
| --- | --- | --- |
| Acesso/atualização por índice | O(1) | O(1) |
| Uma passada com acumulador/contador | O(n) | O(1) |
| Construir vetor novo do mesmo tamanho | O(n) | O(n) |
| Pares `(i, j)` com `i < j` | O(n²) | O(1) |
| Matriz 2D com `L` linhas e `C` colunas | O(L·C) | O(1) |

**Regra prática de CCN:** o motor mede a Complexidade Ciclomática e cada exercício define um `limite_ccn` calculado a partir da solução ideal + margem. Laços e `if` contam; prefira funções curtas e *early returns* em vez de `if` aninhados.

---

## 6. Armadilhas comuns em C++ (fique de olho)

1. **Underflow de `size_t`**: `v.size() - 1` quando `v` está vazio. Converta para `int` em loops com índice.
2. **Off-by-one**: `i <= v.size()` em vez de `i < v.size()`; ou parar o loop em `n - 1` sem razão.
3. **Acessar o vizinho além do limite**: `v[i + 1]` com `i = size() - 1`.
4. **Estouro de `int`**: soma de muitos valores grandes → `long long`.
5. **Cópia desnecessária**: `std::vector<int> v` por valor em vez de `const std::vector<int>&`.
6. **Mutar a entrada sem querer** quando o enunciado pede vetor novo.
7. **Esquecer o `return`** em algum caminho da função (o compilador avisa com `-Wall -Wextra`; trate os warnings com seriedade).
8. **Inicializar extremos com 0** e errar em `todos_negativos`.
9. **`std::vector<int> res(n)` + `push_back`**: tamanho final dobra.

---

## 7. Como testar seu código

No Windows (PowerShell), a partir da raiz do workspace:

```powershell
.\scripts\beremiz.ps1 run
```

No Linux/macOS:

```bash
./scripts/beremiz.sh run
```

- Para validar um exercício específico (inclusive anteriores): `run trilhas/cpp/exercicios/01_arrays_e_loops/exercicio_01.cpp` (ou `--file <caminho>`).
- O relatório mostra: **compilação/tipos**, **testes**, **CCN**, **lint pedagógico** e uma observação **não-bloqueante** de **escala** (Big-O empírico).
- Sempre que quiser: acione `validar` para rodar só os testes, `dica` para dicas progressivas, `simular` para uma prova de mesa guiada e `revisar` quando terminar.

---

## 8. Mapa do módulo

**Competências (11):** acumulação linear · contagem condicional · extremos max/min · busca linear (existência) · busca linear (índice) · construção de novo array · comparação de vizinhos · sequência consecutiva · soma de prefixo · pares por força bruta · matriz 2D básica.

**Bosses LeetCode (liberados quando 100% das competências exigidas estiverem dominadas):**
- #1480 — Running Sum of 1d Array (Easy)
- #1672 — Richest Customer Wealth (Easy)
- #485 — Max Consecutive Ones (Easy)
- #724 — Find Pivot Index (Easy)

**Etapa opcional pós-módulo:** Vida Real — problemas reais de engenharia usando os métodos prontos da biblioteca padrão.

---

> *"Cada posição da caravana tem seu lugar e sua conta; quem caminha com atenção descobre que o labirinto é só uma fila bem contada."* — Beremiz
