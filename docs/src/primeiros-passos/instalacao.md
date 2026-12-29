# Instalação

Você precisa ter instalada **apenas a linguagem que deseja estudar** (por exemplo, só Python, só Node.js ou só JDK). Não é necessário instalar Rust nem as outras linguagens.

## Pré-requisitos

1. **Editor de código:** VS Code, Cursor, Neovim, IntelliJ ou similar.
2. **Agente de código:** OpenCode, Antigravity, Claude Code, Codex, Cursor ou GitHub Copilot (veja [Agentes de código e adaptadores](../configuracao/agentes-e-adaptadores.md)).
3. **Runtime ou compilador da linguagem escolhida:**

| Linguagem | Versão recomendada | Verificação feita pelo `doctor` |
| --- | --- | --- |
| **Python** | Python 3.11+ | `python --version` |
| **C++** | `g++` ou `clang++` com C++20 | `g++ --version` |
| **Java** | JDK 17+ (`javac` e `java`) | `javac -version` |
| **TypeScript** | Node.js 22.6+ (ou 24 LTS) | `node --version` |
| **JavaScript** | Node.js 20+ | `node --version` |
| **Tier 2** | Runtime/compilador de qualquer linguagem | Validado no onboarding |

---

## Opção 1 — Via `npx` ou CLI global (recomendado)

Cria uma pasta limpa de estudos **sem** baixar o código-fonte Rust do motor (`engine/`) nem o histórico Git do repositório principal.

### Criar workspace sob demanda com `npx`

```bash
npx @diasgarcia/beremiz@latest new meus-estudos
cd meus-estudos
```

Para informar o agente de código sem passar pela pergunta interativa:

```bash
npx @diasgarcia/beremiz@latest new meus-estudos --agent opencode
```

Valores aceitos em `--agent`: `opencode`, `claude`, `cursor`, `copilot`, `padrao`, `todos`. Veja o que cada opção gera em [Agentes de código e adaptadores](../configuracao/agentes-e-adaptadores.md).

### Instalar a CLI globalmente (atalho `beremiz`)

Para rodar `beremiz run`, `beremiz status` e `beremiz update` direto no terminal em vez de `.\scripts\beremiz.ps1` ou `./scripts/beremiz.sh`:

```bash
npm install -g @diasgarcia/beremiz
```

<div class="beremiz-callout beremiz-callout-info">
  <strong>Já criou o workspace pelo npx antes?</strong>
  <p>Instalar globalmente depois não altera nenhum arquivo do seu progresso. Basta entrar na pasta existente e rodar <code>beremiz run</code> normalmente. Para atualizar a CLI global no futuro, rode <code>npm install -g @diasgarcia/beremiz@latest</code>.</p>
</div>

O pacote `@diasgarcia/beremiz` usa `optionalDependencies` por plataforma (`win32-x64`, `linux-x64`, `darwin-arm64`, `darwin-x64`) e baixa apenas o binário nativo do seu sistema (~2,2 MB comprimido), sem scripts `postinstall`.

---

## Opção 2 — Via Fork ou Clone no GitHub (sem Node.js)

Indicada se você não usa Node.js ou quer compilar e modificar o motor Rust localmente:

```bash
git clone https://github.com/diasgarcia/beremiz.git
cd beremiz
```

Se quiser configurar o adaptador do seu agente nesse clone, rode:

```powershell
# Windows (PowerShell)
.\scripts\beremiz.ps1 setup-agent opencode
```

```bash
# Linux / macOS
./scripts/beremiz.sh setup-agent opencode
```

### Como os launchers resolvem o binário

Ao chamar `scripts/beremiz.ps1` ou `scripts/beremiz.sh`, a ordem de resolução é:

1. Binário já presente em `.beremiz/bin/` ou `beremiz-engine` disponível no `PATH`.
2. Se `cargo` estiver instalado e `engine/Cargo.toml` existir, compila localmente em modo release.
3. Caso contrário, baixa o binário oficial da [GitHub Release](https://github.com/diasgarcia/beremiz/releases/latest) validando o checksum SHA-256.

---

## Próximo passo

Com o workspace pronto, siga para o [Início rápido](inicio-rapido.md).
