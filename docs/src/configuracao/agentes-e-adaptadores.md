# Agentes de código e adaptadores

O Beremiz mantém **uma única fonte da verdade** para instruções e fluxos:

- **`AGENTS.md`** — manual universal do mentor.
- **`.agents/skills/`** — todas as 14 skills no padrão aberto.
- **`.beremiz/agentes/`** — os 5 papéis canônicos (`beremiz`, `verificador`, `revisor`, `criador-exercicio`, `guardiao-git`).

Para agentes que exigem arquivos próprios de descoberta ou controle fino de permissões, o Beremiz gera apenas **adaptadores finos** que apontam para `.beremiz/agentes/` sem duplicar o conteúdo.

## Perfis de adaptador (`--agent`)

Você pode escolher o perfil na criação do workspace (`beremiz new <pasta> --agent <perfil>`) ou adicionar/trocar depois com `beremiz setup-agent <perfil>`:

| Perfil | Agentes atendidos | Arquivos gerados além de `AGENTS.md` + `.agents/skills/` |
| --- | --- | --- |
| `opencode` | OpenCode | `opencode.json` (usa `{file:./.beremiz/agentes/...}`, define `beremiz` como agente padrão e isola permissões dos subagentes) |
| `claude` | Claude Code | `CLAUDE.md` + `.claude/agents/*.md` com lista explícita de `tools` restritas |
| `cursor` | Cursor | `.cursor/rules/beremiz.mdc` (`alwaysApply: true`) |
| `copilot` | GitHub Copilot | `.github/copilot-instructions.md` |
| `padrao` | Codex, Antigravity, Pi/OhMyPi, Gemini CLI | Nenhum arquivo extra (já leem `AGENTS.md` + `.agents/skills/` nativamente) |
| `todos` | Múltiplos agentes no mesmo workspace | Todos os adaptadores acima juntos |

## Configurando ou trocando de agente depois

Criou o workspace com `padrao` (ou clonou o repositório do GitHub) e depois decidiu usar OpenCode, Claude Code ou Cursor? Não precisa recriar o workspace:

```bash
beremiz setup-agent opencode
beremiz setup-agent claude
beremiz setup-agent cursor
```

*(Sem instalação global, rode `.\scripts\beremiz.ps1 setup-agent <perfil>` no Windows ou `./scripts/beremiz.sh setup-agent <perfil>` no Linux/macOS.)*

## Isolamento de permissões nos adaptadores

Quando o agente suporta subagentes nativos (como OpenCode e Claude Code), o adaptador reforça a Regra de Ouro na camada de permissões:

- **`verificador`:** somente leitura + execução do motor (`beremiz-engine run --json`).
- **`revisor`:** leitura + atualização de `.beremiz/estado.json` e `.beremiz/armadilhas.json` — nunca edita o código da solução do aluno.
- **`guardiao-git`:** único papel autorizado a rodar `git add -- <paths>` e `git commit`, sempre após validar a branch ativa.
