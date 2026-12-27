# Solução de problemas

## `DOCTOR FALHOU` no onboarding

O compilador ou runtime da linguagem escolhida não foi encontrado no `PATH`.

- **Python:** instale Python 3.11+ e confirme `python --version`.
- **C++:** instale `g++` (MinGW-w64 / llvm-mingw no Windows, `build-essential` no Linux, Xcode Command Line Tools no macOS) e confirme `g++ --version`.
- **Java:** instale JDK 17+ e confirme `javac -version` e `java -version`.
- **TypeScript / JavaScript:** instale Node.js 22.6+ (ou 24 LTS) e confirme `node --version`.

## `CCN` aparece como `SKIP`, `ALERTA` ou `ERRO`

- **`SKIP`:** algum caso de teste falhou. Corrija os testes primeiro; o CCN só é medido quando todos passam.
- **`ALERTA`:** seu CCN ultrapassou o limite sugerido pelo exercício. **Não reprova** a solução, mas vale avaliar se um *early return* ou remoção de condição redundante deixa o código mais limpo.
- **`ERRO`:** o nome registrado em `metodos` na chamada `iniciar(...)` não bate com o nome da função implementada no arquivo.

## `ESCALA` sinalizou `possível O(n²)+`

A observação empírica de escala é **sempre não bloqueante** (nunca falha os testes), pois ruído de CPU ou aquecimento de JIT podem oscilar medições pontuais. O `revisor` analisa seu código para confirmar se há de fato um laço aninhado ou busca linear oculta e deixa você escolher entre otimizar agora ou avançar.

## `COMMIT BLOQUEADO` pelo `guardiao-git`

O `guardiao-git` bloqueia commits em `main`, `master`, `template` ou qualquer branch diferente de `trilha/<linguagem>/modulo-<NN>-<slug>`. Crie ou troque a branch manualmente no seu terminal:

```bash
git checkout -b trilha/python/modulo-01-arrays-e-loops
```

## Ambiente sem Node.js ou sem acesso à internet

- **Sem Node.js:** clone o repositório do GitHub ou baixe o binário `beremiz-engine` diretamente das [GitHub Releases](https://github.com/diasgarcia/beremiz/releases/latest) e rode `beremiz-engine new meus-estudos`.
- **Modo offline em Fork/Clone:** se você tiver Rust (`cargo`) instalado, `scripts/beremiz.ps1` e `scripts/beremiz.sh` compilam o binário localmente sem precisar acessar a internet.
