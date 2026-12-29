# Solução de problemas

## `DOCTOR FALHOU` no onboarding

O compilador ou runtime da linguagem escolhida não foi encontrado no `PATH`.

- **Python:** instale Python 3.11+ e confirme `python --version`.
- **C++:** instale `g++` (MinGW-w64 / llvm-mingw no Windows, `build-essential` no Linux, Xcode Command Line Tools no macOS) e confirme `g++ --version`.
- **Java:** instale JDK 17+ e confirme `javac -version` e `java -version`.
- **TypeScript / JavaScript:** instale Node.js 22.6+ (ou 24 LTS) e confirme `node --version`.

---

## `beremiz update` bloqueou por versão mais antiga

Se aparecer uma mensagem informando que a CLI instalada é mais antiga que `versao_plataforma` registrada em `.beremiz/estado.json`:

1. Atualize a CLI global ou use `npx @diasgarcia/beremiz@latest`:
   ```bash
   npm install -g @diasgarcia/beremiz@latest
   beremiz update
   ```
2. Se você realmente quiser sobrescrever com uma versão anterior (downgrade intencional), passe `--force`:
   ```bash
   beremiz update --force
   ```

---

## `EXECUCAO: INTERROMPIDA` durante os testes

Algum caso de teste lançou uma exceção não tratada (como `IndexError`, `NullPointerException` ou `ZeroDivisionError`) antes de a suíte chegar ao evento `fim`.

- Confira o traceback exibido logo abaixo do status para ver qual caso de teste disparou o erro (comum em listas vazias ou acesso fora dos limites).
- O `RESUMO` aparece como `FAIL` e o `CCN` fica em `SKIP` até que todos os testes concluam sem erro.

---

## `CCN` aparece como `SKIP`, `ALERTA` ou `ERRO`

- **`SKIP`:** algum caso de teste falhou ou a execução foi interrompida. Corrija os testes primeiro; o CCN só é medido quando todos passam.
- **`ALERTA`:** seu CCN ultrapassou o limite sugerido pelo exercício. **Não reprova** a solução, mas vale avaliar se um *early return* ou remoção de condição redundante simplifica o código.
- **`ERRO`:** o nome registrado em `metodos` na chamada `iniciar(...)` no arquivo de testes não corresponde ao nome da função implementada no arquivo de solução.

---

## `ESCALA` sinalizou `possível O(n²)+`

A observação empírica de escala é **sempre não bloqueante** (nunca reprova os testes), pois ruído momentâneo de CPU ou aquecimento de JIT podem oscilar medições pontuais. O `revisor` analisa seu algoritmo para confirmar se existe um laço aninhado ou busca linear oculta e deixa você decidir se otimiza agora ou avança.

---

## `COMMIT BLOQUEADO` pelo `guardiao-git`

O `guardiao-git` bloqueia commits em `main`, `master`, `template` ou qualquer branch diferente de `trilha/<linguagem>/modulo-<NN>-<slug>`. Crie ou troque a branch manualmente no terminal:

```bash
git checkout -b trilha/python/modulo-01-arrays-e-loops
```

Use `beremiz status` para conferir exatamente qual branch o workspace espera.

---

## Agente de código não reconhece os subagentes do Beremiz

Se você criou o workspace com `--agent padrao` ou via Fork/Clone e passou a usar OpenCode, Claude Code, Cursor ou Copilot, rode:

```bash
beremiz setup-agent opencode   # ou claude, cursor, copilot, todos
```

Veja todos os perfis suportados em [Agentes de código e adaptadores](../configuracao/agentes-e-adaptadores.md).

---

## Ambiente sem Node.js ou sem internet

- **Sem Node.js:** clone o repositório ou baixe o binário `beremiz-engine` diretamente das [GitHub Releases](https://github.com/diasgarcia/beremiz/releases/latest) e rode `beremiz-engine new meus-estudos`.
- **Modo offline em Fork/Clone:** com Rust (`cargo`) instalado, `scripts/beremiz.ps1` e `scripts/beremiz.sh` compilam o binário localmente sem acessar a internet.
