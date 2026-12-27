# @diasgarcia/beremiz

Motor cross-platform e gerador de workspace do **Beremiz** — plataforma agnóstica de linguagem para mentoria progressiva de algoritmos e estruturas de dados guiada por agentes de IA até problemas reais do LeetCode.

## Uso rápido

Crie um workspace de estudos limpo (sem precisar clonar o código-fonte do motor Rust):

```bash
npx @diasgarcia/beremiz new meus-estudos
cd meus-estudos
```

Depois, abra a pasta no seu editor (VS Code, Cursor, Neovim...) junto com seu agente de código compatível com `AGENTS.md` + `.agents/skills/` (OpenCode, Antigravity, Claude Code, Codex) e diga **"oi"** para escolher sua linguagem (Tier 1: Python, C++, Java, TypeScript, JavaScript — ou qualquer linguagem instalada no seu PC via Tier 2).

## Comandos principais

- `beremiz new [pasta]` — cria um workspace limpo de estudos do Beremiz.
- `beremiz doctor --lang <id>` — verifica o runtime/compilador da linguagem escolhida.
- `beremiz init --lang <id>` — materializa `trilhas/<id>/` e inicializa `.beremiz/estado.json`.
- `beremiz run [--file <arquivo>] [--json]` — valida compilação/tipos, executa testes, calcula CCN (`tree-sitter` ou heurístico), aplica lint pedagógico e observa escala Big-O (não bloqueante).
- `beremiz status [--json]` — verifica consistência entre progresso, disco e branch Git.
- `beremiz sync-progresso` — sincroniza `PROGRESSO.md` a partir de `.beremiz/estado.json`.

Documentação completa: https://github.com/diasgarcia/beremiz
