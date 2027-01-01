# Módulo 02 — Strings (C++20)

> **Enigma de Abertura**
> *O enigma dos manuscritos selados: uma palavra é um array de símbolos — cada concatenação descuidada multiplica o trabalho invisivelmente.*

---

## 1. Como `std::string` funciona em C++20

Em C++, `std::string` é um contêiner contíguo e **mutável** de `char` (muito parecido com `std::vector<char>`, mas com terminador `'\0'` garantido e otimização de strings curtas — *SSO, Small String Optimization*).

```cpp
std::string palavra = "beremiz";
// índices:            0123456
// palavra[0] == 'b', palavra.back() == 'z', palavra.size() == 7
```

Pontos essenciais em C++20:

- **Passe por referência constante** quando só precisar ler: `const std::string& texto` (ou `std::string_view` na etapa Vida Real). Evite receber `std::string` por valor sem necessidade, pois isso aloca e copia todo o texto.
- **`std::string` mutável vs concatenação quadrática:**
  - `res.push_back(c)` e `res += trecho` acrescentam no final da mesma área de memória em **O(1) amortizado** (crescimento geométrico de capacidade).
  - `res = res + c` cria uma **nova cópia completa** da string a cada iteração do laço, transformando uma tarefa linear O(n) em **O(n²)**!
  - Sempre que souber o tamanho aproximado de saída, chame `res.reserve(tamanho)` antes do laço para evitar realocações.
- **`std::string_view` (C++17/20):** uma visão leve e somente leitura (apenas ponteiro + tamanho) sobre uma `std::string` ou literal existente. Fatiar com `substr` em `std::string_view` custa **O(1)** (sem cópia), mas exige que a string original continue viva enquanto a visão for usada.

---

## 2. Caracteres ASCII e a armadilha do `char` com sinal

Em C++, o tipo `char` pode ser **com sinal** (`-128..127`, padrão em x86/Windows/Linux). Isso traz duas regras importantes:

1. **Aritmética ASCII explícita para letras e dígitos:**
   - Letras minúsculas são contíguas: `'a' <= c && c <= 'z'` (26 posições, índice `c - 'a'`).
   - Letras maiúsculas são contíguas: `'A' <= c && c <= 'Z'` (conversão para minúscula: `static_cast<char>(c - 'A' + 'a')`).
   - Dígitos decimais são contíguos: `'0' <= c && c <= '9'` (valor numérico: `c - '0'`).
2. **Se usar `<cctype>` (`std::isalpha`, `std::isdigit`, `std::tolower`):**
   Sempre converta para `unsigned char` antes (`std::tolower(static_cast<unsigned char>(c))`). Passar um `char` negativo diretamente para funções de `<cctype>` causa comportamento indefinido (*Undefined Behavior*).

---

## 3. O que usar (e o que evitar) no modo `fundamentos`

No modo `fundamentos` deste módulo, construímos cada operação na mão com laços `for`/`while`, índices, `push_back`, `reserve` e arrays fixos `std::array<int, 26>` / `std::array<int, 128>`.

O que continua **proibido** pelo lint pedagógico no modo `fundamentos`:

- `std::accumulate`, `std::transform`, `std::copy_if`, `std::count_if`, `std::max_element`, `std::min_element`
- `std::sort`, `std::stable_sort`
- `std::unordered_map`, `std::unordered_set`, `std::map`, `std::set` (chegam no Módulo 3)
- `<regex>` (`std::regex`, `std::regex_match`, `std::regex_search`)
- `std::binary_search`, `std::lower_bound`, `std::upper_bound`

Todos esses recursos serão liberados na etapa opcional **Vida Real** ao concluir o módulo.

---

## 4. As 9 competências do módulo

### 4.1 Percurso e classificação de caracteres (`percurso_caracteres`)
Percorrer `texto` caractere por caractere, classificar vogais, letras, dígitos ou espaços e normalizar maiúsculas/minúsculas sem mutar a entrada.

### 4.2 Construção eficiente de strings (`construcao_eficiente_string`)
Usar `std::string res; res.reserve(...);` combinado com `push_back` e `append`/`+=` dentro do laço, garantindo tempo **O(n)** em vez de `res = res + ...` (**O(n²)**).

### 4.3 Inversão e palíndromo (`inversao_e_palindromo`)
Usar dois índices nas extremidades (`esq` crescendo a partir de `0` e `dir` recuando a partir do fim). Para evitar underflow de `std::size_t`, uma técnica limpa é iniciar `dir = s.size()` e ler `s[dir - 1]` enquanto `esq < dir`.

### 4.4 Busca e extração manual de substring (`busca_e_substring_manual`)
Localizar uma primeira ocorrência (caractere ou subtexto) com laços aninhados validando limites (`i + m <= n`) e extrair fatias copiando caractere a caractere sem `find`/`substr`.

### 4.5 Máquina de estados para palavras (`maquina_estados_palavras`)
Usar um booleano `dentro_palavra` para detectar **transições** (fora → dentro conta nova palavra; dentro → fora encerra a palavra). Isso trata espaços múltiplos, tabs e bordas vazias de forma natural.

### 4.6 Duplicados consecutivos com sentinela (`duplicados_consecutivos_sentinela`)
Comparar o caractere atual com o último aceito (`resultado.empty() || resultado.back() != c`) para compactar repetições adjacentes em uma única passada.

### 4.7 Prefixo comum (`prefixo_comum`)
Comparar múltiplas strings **coluna a coluna** (`col = 0, 1, 2, ...`), parando assim que qualquer string terminar (`col >= strs[i].size()`) ou divergir da referência (`strs[i][col] != c`).

### 4.8 Frequência ASCII em array fixo (`frequencia_ascii_array_fixo`)
Antes de existir `HashMap`, um `std::array<int, 26>{}` (ou `std::array<int, 128>{}` para ASCII completo) indexado por `c - 'a'` fornece tabela de frequência em **O(1)** por caractere e **O(1)** de espaço extra!

### 4.9 Trim e filtragem manual (`trim_e_filtragem_manual`)
Descartar espaços nas bordas, colapsar espaços internos e ignorar símbolos/pontuação durante comparações (como em palíndromos de frases reais).

---

## 5. Casos extremos obrigatórios do módulo

Sempre verifique seu algoritmo contra estes cenários:

- **string vazia** (`""`) — não acesse `s[0]` nem `s.size() - 1` sem checar.
- **um único caractere** (`"a"`, `" "`, `"!"`) — palíndromo trivial, trim que pode esvaziar a string.
- **apenas espaços** (`"     "`) — contagem de palavras = `0`, trim = `""`.
- **espaços múltiplos e nas bordas** (`"  ola   mundo  "`).
- **maiúsculas e minúsculas misturadas** (`"AbBa"`, `"A man, a plan..."`).
- **pontuação e símbolos** (`".,!?"`, `"0P"` — atenção: dígitos são alfanuméricos!).
- **todos os caracteres iguais** (`"aaaaaa"`).
- **sem match** (subtexto ausente, prefixo comum vazio, não-anagrama).

---

## 6. Complexidade esperada

| Operação | Tempo | Espaço extra |
| --- | --- | --- |
| Percurso / classificação / contagem | O(n) | O(1) |
| Construção com `reserve` + `push_back` | O(n) | O(n) |
| Construção ingênua `s = s + c` em laço | O(n²) | O(n) |
| Dois ponteiros (inversão in-place / palíndromo) | O(n) | O(1) |
| Busca manual de subtexto de tamanho `m` em texto `n` | O(n · m) | O(1) |
| Frequência ASCII em `std::array<int, 26>` | O(n) | O(1) |
| Prefixo comum em `k` strings de tamanho até `m` | O(k · m) | O(m) |

---

## 7. Armadilhas comuns em C++ com strings

1. **Underflow de `std::size_t`:** `s.size() - 1` quando `s` está vazia, ou `haystack.size() - needle.size()` quando `needle.size() > haystack.size()`. Sempre verifique o tamanho antes de subtrair!
2. **Concatenação O(n²):** `res = res + c;` em vez de `res.push_back(c);` ou `res += c;`.
3. **Passar `char` com sinal para `<cctype>`:** sempre usar `static_cast<unsigned char>(c)` ou comparações de intervalo ASCII.
4. **Esquecer que dígitos são alfanuméricos:** em problemas como *Valid Palindrome*, `'0'..'9'` contam junto com letras (`"0P"` não é palíndromo!).
5. **Acessar `s[i]` após o fim:** range-for em literal de string `"abc"` inclui o `'\0'` final (4 iterações!); prefira `std::string_view("abc")` quando iterar sobre literais.

---

## 8. Mapa do módulo

**Competências (9):** percurso de caracteres · construção eficiente de string · inversão e palíndromo · busca e substring manual · máquina de estados para palavras · duplicados consecutivos com sentinela · prefixo comum · frequência ASCII em array fixo · trim e filtragem manual.

**Bosses LeetCode:**
- #344 — Reverse String (Easy)
- #28 — Find the Index of the First Occurrence in a String (Easy)
- #14 — Longest Common Prefix (Easy)
- #125 — Valid Palindrome (Easy)

**Etapa opcional pós-módulo:** Vida Real — manipulação idiomática de strings em C++20 com `std::string_view`, `find`/`substr`, `std::transform`, `std::ostringstream` e `<regex>`.

---

> *"Um único símbolo fora do lugar muda o sentido de toda a inscrição; leia cada letra no seu passo e o pergaminho inteiro se revela."* — Beremiz
