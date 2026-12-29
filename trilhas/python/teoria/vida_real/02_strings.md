# Vida Real — Módulo 02: Strings (Python)

> **Dos manuscritos manuais ao arsenal de processamento de texto da biblioteca padrão**
>
> Nos fundamentos você percorreu cada caractere na mão — montando buffers com `list[str]` + `"".join`, detectando palavras por máquina de estados, comparando extremidades e contando letras em arrays fixos — para enxergar o custo oculto da imutabilidade. Agora que você sabe o que acontece por baixo dos panos, as ferramentas nativas de texto do Python estão liberadas.

Este guia reúne os recursos idiomáticos do **Python** para fatiamento, busca, limpeza, normalização Unicode, expressões regulares e parsing estruturado, com o custo Big-O real e as armadilhas mais comuns em produção.

---

## 1. Mapa: Fundamentos → Biblioteca Padrão (Python)

| Padrão que você fez na mão | Recurso idiomático em Python | Observação rápida |
| --- | --- | --- |
| Quebrar texto em palavras / colunas | `texto.split()`, `texto.rsplit()`, `texto.splitlines()` | `split()` sem argumento colapsa múltiplos espaços e bordas |
| Montar texto a partir de pedaços | `sep.join(partes)` | Aloca uma única string em `O(n)` total |
| Trim manual das bordas | `texto.strip()`, `lstrip()`, `rstrip()` | Remove espaços/quebras ou conjunto de caracteres |
| Remover prefixo / sufixo exato | `texto.removeprefix(p)`, `texto.removesuffix(s)` | Mais seguro que `lstrip`/`rstrip` (Python 3.9+) |
| Testar início ou fim | `texto.startswith(p)`, `texto.endswith(s)` | Aceita tupla de candidatos: `endswith((".py", ".md"))` |
| Buscar ou substituir trecho | `in`, `texto.find(sub)`, `texto.replace(a, b)` | `find` retorna `-1`; `index` lança `ValueError` |
| Normalizar acentos para ASCII | `unicodedata.normalize("NFKD", texto)` | Decompõe caracteres acentuados em base + marca |
| Traduzir/remover muitos símbolos | `str.maketrans(...)` + `texto.translate(tabela)` | Mais rápido que encadear vários `.replace()` |
| Validar, extrair ou mascarar padrões | `re.compile(...)`, `re.search`, `re.sub`, `re.findall` | Compile o padrão fora de laços quando reutilizado |
| Ler linhas CSV com vírgulas e aspas | `csv.reader` / `csv.DictReader` | Lida corretamente com aspas e campos escapados |

---

## 2. Comandos essenciais com exemplos curtos

### 2.1 `split`, `join` e `strip`

```python
linha = "   python   algoritmos   estruturas  "

palavras = linha.split()              # ["python", "algoritmos", "estruturas"]
normalizada = " ".join(palavras)      # "python algoritmos estruturas"
caminho = "src/app/main.py".rsplit("/", 1)  # ["src/app", "main.py"]
```

### 2.2 `startswith`, `endswith`, `removeprefix` e `removesuffix`

```python
arquivo = "relatorio_2026.csv"

eh_csv = arquivo.endswith((".csv", ".tsv"))          # True
sem_extensao = arquivo.removesuffix(".csv")          # "relatorio_2026"
rota = "/api/v1/pedidos".removeprefix("/api/v1")     # "/pedidos"
```

### 2.3 `find`, `replace` e `str.translate`

```python
texto = "Erro 404: recurso 404 não encontrado"

pos = texto.find("404")                     # 5 (-1 se ausente)
atualizado = texto.replace("404", "410", 1) # troca só a primeira ocorrência

# Remoção em lote com translate (uma única passada em C)
tabela = str.maketrans("", "", ".,;:!?")
limpo = "Olá, mundo! Tudo bem?".translate(tabela)  # "Olá mundo Tudo bem"
```

### 2.4 `unicodedata` + `re` para sanitização e mascaramento

```python
import re
import unicodedata

PADRAO_SEP = re.compile(r"[^a-z0-9]+")

def gerar_slug(titulo: str) -> str:
    sem_acento = unicodedata.normalize("NFKD", titulo).encode("ascii", "ignore").decode("ascii")
    return PADRAO_SEP.sub("-", sem_acento.lower()).strip("-")
```

### 2.5 `csv.reader` para dados tabulares reais

Nunca faça `linha.split(",")` quando um campo pode conter vírgulas entre aspas:

```python
import csv

linhas = ['2026-05-10T12:00:00Z,ERROR,"Timeout ao conectar, porta 5432"']
for campos in csv.reader(linhas):
    timestamp, nivel, mensagem = campos
```

---

## 3. Custo real (`Big-O`) por baixo dos panos

Assim como em arrays, métodos de string são implementados em C no CPython, mas respeitam os mesmos limites assintóticos — e **toda transformação retorna uma nova string**:

| Operação | Tempo | Espaço extra | Por quê? |
| --- | --- | --- | --- |
| `len(s)`, `s[i]` | `O(1)` | `O(1)` | Metadado e acesso direto por índice |
| `s.strip()`, `s.lower()`, `s.replace(...)` | `O(n)` | `O(n)` | Varre o texto e aloca uma nova string |
| `s.split()`, `sep.join(partes)` | `O(n)` | `O(n)` | Percorre todos os caracteres uma vez |
| `sub in s`, `s.find(sub)` | `O(n)` típico, `O(n * m)` pior caso | `O(1)` | Algoritmo bidirecional otimizado em C |
| `s.startswith(p)` / `s.endswith(p)` | `O(len(p))` | `O(1)` | Compara apenas o tamanho do prefixo/sufixo |
| `s.translate(tabela)` | `O(n)` | `O(n)` | Uma única passada substituindo/removendo |
| `re.sub(padrao, repl, s)` | `O(n)` para padrões lineares | `O(n)` | Atenção a backtracking catastrófico em regex ambígua |
| `csv.reader(linhas)` | `O(total_chars)` | `O(tamanho_linha)` | Iterador preguiçoso linha a linha |

---

## 4. Armadilhas clássicas da biblioteca padrão

1. **`strip("prefixo")` NÃO remove uma palavra inteira:** `strip`, `lstrip` e `rstrip` recebem um **conjunto de caracteres**. `"teste_ok.py".rstrip(".py")` devolve `"teste_ok"` por sorte, mas `"copia.py".rstrip(".py")` devolve `"copia"` e `"abapy.py".rstrip(".py")` remove também o `p` e o `y` do nome (`"aba"`!). Para prefixo/sufixo literal, use `removeprefix()` / `removesuffix()`.
2. **`split()` sem argumento vs `split(" ")`:** `"a  b ".split()` devolve `["a", "b"]`; já `"a  b ".split(" ")` devolve `["a", "", "b", ""]` preservando cada espaço vazio.
3. **Esquecer que `str` é imutável:** chamar `texto.strip()` sem reatribuir (`texto = texto.strip()`) descarta o resultado silenciosamente.
4. **Recompilar regex complexa dentro de um laço apertado:** use `PADRAO = re.compile(...)` no nível do módulo para evitar overhead de lookup no cache interno e deixar a intenção clara.
5. **Regex vulnerável a ReDoS (backtracking exponencial):** evite quantificadores aninhados ambíguos como `(a+)+$` em entradas externas não confiáveis; prefira classes negadas explícitas (`[^,]+`, `[A-Za-z0-9._%+-]+`).
6. **`split(",")` em CSV real:** quebra assim que uma mensagem de log ou nome de produto contiver vírgula ou aspas. Use sempre o módulo `csv`.
7. **Comparar strings acentuadas sem normalização Unicode:** `"é"` pode ser representado por 1 code point (`NFC`) ou por `"e"` + acento combinante (`NFD`). Normalize antes de comparar ou indexar.

---

## 5. Quando ainda vale manter um percurso manual na Vida Real?

- **Streaming de arquivos enormes ou protocolos binários/texto:** quando carregar ou duplicar strings inteiras consome memória demais e você precisa processar janela por janela.
- **Parsers de gramáticas aninhadas (parênteses, JSON, DSLs):** expressões regulares não contam profundidade arbitrária; uma máquina de estados explícita ou pilha é mais simples, rápida e segura.
- **Restrições estritas de memória (`O(1)` espaço extra):** como verificar um palíndromo sobre uma string de dezenas de megabytes sem alocar uma cópia filtrada ou invertida.
