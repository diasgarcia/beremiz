# Instalação

Você precisa ter instalada **apenas a linguagem que deseja estudar** (por exemplo, só Python, só Node.js ou só JDK). Não é necessário instalar Rust nem as outras linguagens.

## Pré-requisitos

1. **Um editor de código** (VS Code, Cursor, Neovim, IntelliJ ou similar).
2. **Um agente de código compatível com `AGENTS.md` e `.agents/skills/`** (OpenCode, Antigravity, Claude Code, Codex ou Cursor).
3. **O runtime ou compilador da linguagem escolhida:**

| Linguagem | O que instalar | Comando verificado no `doctor` |
| --- | --- | --- |
| Python | Python 3.11+ | `python --version` |
| C++ | `g++` ou `clang++` com C++20 | `g++ --version` |
| Java | JDK 17+ (`javac` e `java`) | `javac -version` |
| TypeScript | Node.js 22.6+ (ou 24 LTS) | `node --version` |
| JavaScript | Node.js 20+ | `node --version` |
| Tier 2 (qualquer outra) | Runtime/compilador da linguagem | Validado no onboarding |

## Opção 1 — Via `npx` (recomendado)

Cria uma pasta limpa de estudos **sem** baixar o código-fonte Rust do motor (`engine/`) nem o histórico Git do repositório principal:

```bash
npx @diasgarcia/beremiz@latest new meus-estudos
# ou informe o agente diretamente (opencode, claude, cursor, copilot, padrao, todos):
npx @diasgarcia/beremiz@latest new meus-estudos --agent opencode
cd meus-estudos
```

Em terminal interativo, `beremiz new` pergunta qual agente de código você vai usar e gera apenas o adaptador fino correspondente (mantendo `AGENTS.md`, `.agents/skills/` e `.beremiz/` como fonte única da verdade):

| Opção `--agent` | O que gera além de `AGENTS.md` + `.agents/skills/` |
| --- | --- |
| `opencode` | `opencode.json` (usa `{file:./.beremiz/agentes/...}`, define `beremiz` como agente padrão e isola permissões dos subagentes) |
| `claude` | `CLAUDE.md` + `.claude/agents/*.md` com `tools` restritas |
| `cursor` | `.cursor/rules/beremiz.mdc` (`alwaysApply: true`) |
| `copilot` | `.github/copilot-instructions.md` |
| `padrao` | Nenhum arquivo extra (nativo para Codex, Antigravity, Pi/OhMyPi e Gemini CLI) |
| `todos` | Todos os adaptadores acima juntos |

Para configurar ou trocar o adaptador depois (inclusive em um Fork/Clone do GitHub), execute `beremiz setup-agent <agente>` dentro do workspace.

Se preferir instalar globalmente para usar o comando `beremiz` direto no terminal (em vez de chamar `.\scripts\beremiz.ps1` ou `./scripts/beremiz.sh` toda vez):

```bash
npm install -g @diasgarcia/beremiz

beremiz new meus-estudos
cd meus-estudos
beremiz run                  # roda o exercício atual
beremiz run <arquivo>        # roda qualquer exercício anterior
beremiz status               # checa consistência do workspace e da branch
beremiz update               # atualiza regras, packs e SDKs preservando seu progresso
```

> Já criou o workspace pelo `npx` antes? Instalar globalmente depois não mexe em nenhum arquivo seu — basta entrar na pasta existente e passar a usar `beremiz run`, `beremiz status` e `beremiz update` normalmente. Se quiser que o launcher local também use a versão global mais recente, apague a pasta `.beremiz/bin/` se ela existir.

> O pacote `@diasgarcia/beremiz` usa `optionalDependencies` por plataforma (`win32-x64`, `linux-x64`, `darwin-arm64`, `darwin-x64`) e baixa apenas o binário nativo do seu sistema operacional (~2,2 MB comprimido), sem scripts `postinstall`.

## Opção 2 — Via Fork ou Clone no GitHub (sem Node.js)

Ideal para quem não usa Node.js ou quer modificar o motor Rust localmente:

```bash
git clone https://github.com/diasgarcia/beremiz.git
cd beremiz
```

Na primeira execução dos launchers (`.\scripts\beremiz.ps1` no Windows ou `./scripts/beremiz.sh` no Linux/macOS):

1. Se o binário já existir em `.beremiz/bin/` ou no `PATH`, o launcher usa imediatamente.
2. Se `cargo` estiver instalado e `engine/Cargo.toml` existir, o launcher compila o motor localmente em modo release.
3. Caso contrário, o launcher baixa automaticamente o binário oficial da [GitHub Release](https://github.com/diasgarcia/beremiz/releases/latest) e valida o checksum SHA-256.

## Próximo passo

Com a pasta criada, siga para o [Início rápido](inicio-rapido.md) para iniciar o onboarding conversacional com o Beremiz.
