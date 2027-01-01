# Módulo 02 — Vida Real: Strings Idiomáticas em C++20

Depois de dominar o percurso manual de caracteres, os dois ponteiros e a construção eficiente no modo `fundamentos`, esta etapa libera os recursos modernos da biblioteca padrão do C++20: `std::string_view`, métodos nativos de `std::string`, `<algorithm>`, `<sstream>` e `<regex>`.

---

## 1. Mapa: do manual para a STL C++20

| Padrão manual (`fundamentos`) | Idioma C++20 (`vida_real`) | Cabeçalho | Custo garantido |
| --- | --- | --- | --- |
| Passar trecho somente leitura | `std::string_view` | `<string_view>` | O(1) para copiar ou fatiar (`substr`) |
| Verificar prefixo / sufixo | `sv.starts_with(...)` / `sv.ends_with(...)` (C++20) | `<string>` / `<string_view>` | O(k) sem alocação |
| Buscar caractere ou subtexto | `sv.find(alvo, pos)` / `find_first_not_of` | `<string>` / `<string_view>` | O(n · m) pior caso (muito otimizado) |
| Converter maiúsculas/minúsculas | `std::ranges::transform` + `std::tolower` | `<algorithm>` + `<cctype>` | O(n) |
| Montar texto formatado complexo | `std::ostringstream` ou `reserve` + `append` | `<sstream>` / `<string>` | O(n) amortizado |
| Normalizar padrões / mascarar PII | `std::regex_replace` / `std::regex_search` | `<regex>` | Depende da regex; compile uma vez (`static const`) |

---

## 2. Ferramentas essenciais de C++20

### 2.1 `std::string_view` — leitura e fatiamento sem alocação

`std::string_view` armazena apenas `(const char* data, std::size_t size)`. Passe-o **por valor** (16 bytes em 64 bits):

```cpp
#include <string_view>

std::string_view aparar_bordas(std::string_view sv) {
    const auto ini = sv.find_first_not_of(" \t\n");
    if (ini == std::string_view::npos) {
        return {};
    }
    const auto fim = sv.find_last_not_of(" \t\n");
    return sv.substr(ini, fim - ini + 1); // O(1), zero alocação!
}
```

### 2.2 `std::ranges::transform` com `<cctype>` seguro

```cpp
#include <algorithm>
#include <cctype>
#include <string>

std::string para_minusculas(std::string s) {
    std::ranges::transform(s, s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}
```

Repare no parâmetro `unsigned char c` na lambda: ele garante conversão segura antes de chamar `std::tolower`, evitando *Undefined Behavior* com bytes negativos.

### 2.3 `std::ostringstream` para composição legível

Quando você precisa combinar textos e números em logs ou relatórios sem se preocupar com conversões manuais:

```cpp
#include <sstream>
#include <string>

std::string formatar_evento(std::string_view nivel, int codigo, std::string_view msg) {
    std::ostringstream oss;
    oss << '[' << nivel << "] (" << codigo << ") " << msg;
    return oss.str();
}
```

### 2.4 `<regex>` com compilação única (`static const`)

Compilar uma `std::regex` é caro (constrói um autômato). Em produção, declare-a como `static const std::regex` (ou membro pré-compilado) para compilar **uma única vez**:

```cpp
#include <regex>
#include <string>

std::string colapsar_hifens(const std::string& texto) {
    static const std::regex nao_alfanum("[^a-z0-9]+");
    return std::regex_replace(texto, nao_alfanum, "-");
}
```

---

## 3. Armadilhas clássicas em C++20 com strings

1. **Dangling `std::string_view` (referência pendente):**
   `std::string_view` **não é dono** da memória. Nunca devolva uma `std::string_view` apontando para uma `std::string` local que será destruída ao sair da função:
   ```cpp
   // ERRADO: dangling pointer!
   std::string_view quebrado() {
       std::string local = "temporaria";
       return local; // 'local' morre no return!
   }
   ```
   Se a função cria um texto novo, devolva `std::string`. Devolva `std::string_view` apenas quando ela for uma fatia de um parâmetro recebido.
2. **`char` com sinal em `<cctype>`:**
   `std::isalpha(c)`, `std::isdigit(c)` e `std::tolower(c)` exigem um valor representável como `unsigned char` ou `EOF`. Sempre converta com `static_cast<unsigned char>(c)` (ou receba `unsigned char` na lambda).
3. **Recompilar `std::regex` dentro de laços ou funções muito chamadas:**
   Transforma operações de microssegundos em milissegundos. Prefira `static const std::regex` — e, para buscas literais simples, `std::string_view::find` é ordens de magnitude mais rápido que regex.
4. **Esquecer que `std::string_view` não garante terminador `'\0'`:**
   Nunca passe `sv.data()` para funções C (`printf("%s")`, `atoi`, `fopen`) esperando uma string terminada em nulo; fatias criadas com `substr` não têm `'\0'` no final.
5. **Ignorar `std::string::npos`:**
   Sempre compare o retorno de `find` com `std::string_view::npos` (ou `std::string::npos`) antes de fazer aritmética de índice.

---

## 4. Quando ainda preferir o laço manual?

- Em **parsers de altíssimo desempenho** (HTTP, JSON, CSV com milhões de linhas/segundo), onde `std::regex` e `std::ostringstream` introduzem sobrecarga significativa.
- Quando a regra de negócio envolve **máquinas de estado com escapes/aspas** difíceis de manter em regex.
- Quando o objetivo é garantir **O(1) espaço extra** sem construir cópias intermediárias.

---

> *"A ferramenta certa reduz o ruído do código, mas só quem conhece a vida útil da memória e o custo oculto do autômato escreve software de produção seguro."* — Beremiz
