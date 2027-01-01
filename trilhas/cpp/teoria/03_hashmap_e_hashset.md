# Módulo 03 — HashMap e HashSet (C++20)

> **Enigma de Abertura**
> *O enigma do catálogo instantâneo: trocar um pouco de memória por uma pergunta respondida em tempo constante transforma O(n²) em O(n).*

---

## 1. A ideia central

Nos módulos anteriores, responder perguntas como *"esse elemento já apareceu?"* ou *"quantas vezes cada valor ocorre?"* exigia percorrer o vetor inteiro novamente — levando a soluções **O(n²)**.

Tabelas hash quebram essa barreira oferecendo inserção, busca e remoção em **O(1) amortizado (caso médio)**. Em C++20, a biblioteca padrão oferece dois contêineres hash fundamentais:

- `std::unordered_set<K>` — guarda **chaves únicas** (perguntas de pertinência e duplicados).
- `std::unordered_map<K, V>` — associa cada **chave única `K`** a um **valor `V`** (frequências, índices vistos, agrupamentos, prefixos).

```cpp
#include <string>
#include <unordered_map>
#include <unordered_set>

std::unordered_set<int> vistos;
vistos.reserve(100);
vistos.insert(42);
bool existe = vistos.contains(42);  // C++20: legível e sem efeitos colaterais

std::unordered_map<std::string, int> contagem;
contagem.reserve(100);
++contagem["canela"];
```

---

## 2. `std::unordered_map` vs `std::map`

C++ possui **duas** famílias de mapas e conjuntos. Saber quando escolher cada uma é essencial:

| Característica | `std::unordered_map` / `unordered_set` | `std::map` / `std::set` |
| --- | --- | --- |
| Estrutura interna | Tabela hash (baldes / *buckets*) | Árvore rubro-negra balanceada |
| Busca, inserção, remoção | **O(1) médio**, O(n) pior caso | **O(log n) garantido** |
| Ordem de iteração | Arbitrária (não ordenada) | Ordenada pela chave (`operator<`) |
| Requisito na chave `K` | `std::hash<K>` e `operator==` | `operator<` (ordem estrita fraca) |
| Uso típico em algoritmos | Frequência, complemento, agrupamento, prefixo | Consultas por intervalo, predecessor/sucessor |

No Módulo 03, o foco principal é `std::unordered_map` e `std::unordered_set` para atingir **O(n)**.

---

## 3. Fator de carga, colisões e `reserve()`

Uma tabela hash calcula `indice = hash(chave) % bucket_count()`. Quando duas chaves diferentes caem no mesmo balde, ocorre uma **colisão**, resolvida internamente por encadeamento de nós no balde.

- **Fator de carga (*load factor*):** razão `size() / bucket_count()`.
- Quando `load_factor()` ultrapassa `max_load_factor()` (por padrão `1.0`), o contêiner executa **rehash**: aloca mais baldes e recalcula a posição de todos os elementos em O(n).
- **Boa prática em C++:** se você já conhece ou consegue estimar o número de chaves (ex.: `v.size()`), chame `mapa.reserve(v.size())` antes do laço. Isso evita múltiplos rehashes e reduz drasticamente a latência real.

---

## 4. A armadilha clássica do `operator[]` em C++

Esta é uma das fontes de bug mais frequentes em `std::unordered_map`:

```cpp
std::unordered_map<int, int> mapa;

// CUIDADO: consultar com operator[] INSERE a chave com valor 0 se ela não existir!
if (mapa[10] == 0) {
    // Agora mapa.size() == 1 e a chave 10 passou a existir no mapa!
}
```

Use sempre o método apropriado para a sua intenção:

- **Apenas verificar existência (C++20):** `if (mapa.contains(chave))`
- **Verificar e ler sem inserir (uma única busca hash):**

```cpp
if (auto it = mapa.find(chave); it != mapa.end()) {
    int valor = it->second;
    // usa valor com segurança, sem inserir nada
}
```

- **Incrementar contador de frequência:** `++contagem[chave];` — aqui a inserção com `0` seguida de incremento é **exatamente** o comportamento desejado.
- **Inserir em conjunto verificando se já existia (uma única busca):**

```cpp
// insert() retorna std::pair<iterator, bool>; .second é false se já estava lá
if (!vistos.insert(valor).second) {
    return true;  // duplicado encontrado
}
```

---

## 5. Restrições pedagógicas do módulo (`fundamentos`)

No modo `fundamentos` deste módulo:
- `std::unordered_map` e `std::unordered_set` estão **liberados** — eles são o assunto do módulo.
- **Não** use ordenação (`std::sort`) como atalho para substituir técnicas de hash (por exemplo, prefira assinatura de frequência em O(k) em vez de ordenar cada string, ou uso de conjunto em O(n) em vez de ordenar para detectar duplicados).
- **Não** use bibliotecas externas fora da biblioteca padrão C++20.

---

## 6. As 9 competências do módulo

### 6.1 Pertinência em O(1) (`set_pertinencia_o1`)
Carregar o universo permitido em um `std::unordered_set` e consultar cada candidato com `contains()` em O(1) médio.

### 6.2 Duplicados e interseção (`set_duplicados_e_intersecao`)
- Detectar repetição checando `vistos.insert(x).second` em passagem única.
- Calcular interseção sem repetição construindo um conjunto da primeira coleção e removendo (`erase`) cada elemento encontrado ao percorrer a segunda.

### 6.3 Frequência genérica (`map_frequencia_generica`)
Contar ocorrências de inteiros arbitrários, strings ou caracteres com `std::unordered_map<K, int>`. Para anagramas, verificar primeiro `s.size() != t.size()` economiza trabalho e garante que basta decrementar as contagens e checar se alguma fica ausente ou negativa.

### 6.4 Primeiro elemento único (`map_primeiro_unico`)
Como `std::unordered_map` não preserva ordem de inserção, resolvemos em **duas passagens**:
1. Primeira passagem: contar frequências no mapa.
2. Segunda passagem na entrada original: o primeiro elemento com contagem `1` é a resposta.

### 6.5 Complemento em passagem única (`map_complemento_uma_passagem`)
Para encontrar `a + b == alvo`, ao visitar `x`, procuramos `complemento = alvo - x` entre os elementos **já vistos**. Use `long long` ao calcular `alvo - x` se houver risco de overflow em `int`.

### 6.6 Proteção contra o mesmo índice (`map_protecao_mesmo_indice`)
Sempre consulte o complemento no mapa **antes** de inserir o elemento atual:
- Em `[3]` com `alvo = 6`: ao visitar `3`, o mapa está vazio, então `3` não se combina consigo mesmo.
- Em `[3, 3]` com `alvo = 6`: no primeiro `3` o mapa está vazio (inserimos `3 -> 0`); no segundo `3` encontramos `3` no índice `0` e devolvemos `{0, 1}`.

### 6.7 Isomorfismo / bijeção (`map_isomorfismo_bijeccao`)
Validar mapeamento 1-para-1 exige checar **ambas as direções**: `origem -> destino` e `destino -> origem`. Apenas um mapa falha em casos como `"ab"` -> `"aa"` (duas letras diferentes apontando para `'a'`).

### 6.8 Agrupamento por chave canônica (`map_agrupamento_chave_canonica`)
Itens equivalentes (como anagramas) produzem a mesma **chave canônica** — por exemplo, a contagem das 26 letras `'a'..'z'` serializada com separador (`#c0#c1...#c25`).
Para manter a ordem de saída determinística sem ordenar, mapeie `chave -> indice_do_grupo` em um `std::vector<std::vector<std::string>>`.

### 6.9 Soma de prefixo + HashMap (`map_soma_prefixo_subarray`)
Se `prefixo[j] - prefixo[i] == k`, então o subarray `(i, j]` soma `k`.
Mantendo um mapa `freq_prefixos` inicializado com `freq_prefixos[0] = 1`, a cada elemento `x`:
1. `soma += x;`
2. Se `soma - k` existe em `freq_prefixos`, somamos sua frequência à resposta.
3. Incrementamos `++freq_prefixos[soma];`.

Isso funciona inclusive com **números negativos e zeros** (onde janela deslizante falharia).

---

## 7. Casos extremos obrigatórios do módulo

- **Entrada vazia** (`{}` ou `""`).
- **Único elemento** (nunca pode formar par consigo mesmo).
- **Todos iguais** (frequência máxima, múltiplos subarrays com soma 0 ou `k`).
- **Valores negativos** (quebram heurísticas de soma monotônica e exigem mapa de prefixos).
- **Zeros múltiplos** (`{0, 0, 0}` com `k = 0` gera `n * (n + 1) / 2` subarrays).
- **Mesmo elemento igual à metade do alvo** (`[3, 2, 4]` com alvo `6` vs `[3, 3]` com alvo `6`).
- **Sem solução** (retornar `false`, `-1`, `{}` ou `0` conforme o contrato).
- **Colisão de chaves ou tamanhos diferentes** (ex.: chaves como `"11"` + `"2"` vs `"1"` + `"12"` exigem separador na chave canônica; strings de tamanhos diferentes nunca são anagramas nem isomórficas).

---

## 8. Complexidade esperada

| Padrão | Tempo médio | Espaço extra |
| --- | --- | --- |
| Consulta em `unordered_set` / `unordered_map` | O(1) | O(n) |
| Duplicados / interseção / frequência | O(n) | O(n) |
| Two Sum em passagem única | O(n) | O(n) |
| Isomorfismo com dois mapas | O(n) | O(k) |
| Agrupamento por assinatura de frequência | O(n · k) | O(n · k) |
| Contagem de subarrays com soma `k` | O(n) | O(n) |

---

## 9. Mapa do módulo

**Bosses LeetCode do módulo:**
- **#217 — Contains Duplicate** (Easy)
- **#242 — Valid Anagram** (Easy)
- **#1 — Two Sum** (Easy)
- **#49 — Group Anagrams** (Medium)
- **#560 — Subarray Sum Equals K** (Medium)

**Etapa opcional pós-módulo:** Vida Real — padrões idiomáticos de `std::unordered_map`, `std::map`, `try_emplace`, lookup transparente em C++20 e reconciliação de dados em engenharia.

---

> *"Guardar o nome certo no lugar certo vale mais do que percorrer mil vezes o mesmo deserto."* — Beremiz
