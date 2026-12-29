# Estrutura do workspace e Git

Entender a organização do workspace facilita manter seu progresso seguro ao atualizar a plataforma e ao versionar seus estudos no Git.

## Árvore do workspace

```text
meu-workspace/
├── .agents/skills/          # 14 skills padrão aberto
├── .beremiz/
│   ├── agentes/             # 5 papéis canônicos (beremiz, verificador, revisor, criador, guardiao-git)
│   ├── curriculo/           # Matriz dos 11 módulos, competências e Bosses
│   ├── linguagens/          # Packs oficiais Tier 1
│   ├── linguagens-locais/   # Seus packs locais Tier 2 (se criados)
│   ├── regras/              # Pedagogia, dicas 1–5, CCN e disciplina Git
│   ├── estado.json          # Fonte da verdade do progresso e versão da plataforma
│   └── armadilhas.json      # Registro adaptativo de padrões de erro
├── trilhas/<linguagem>/
│   ├── teoria/              # Guias de fundamentos + subpasta vida_real/ (sob demanda)
│   ├── exercicios/          # Suas soluções limpas em modo fundamentos
│   ├── vida_real/           # Suas práticas idiomáticas em modo vida_real
│   └── testes/              # Suítes paralelas de testes (em Java: src/main/java e src/test/java)
├── scripts/                 # Launchers multiplataforma (beremiz.ps1 e beremiz.sh)
├── AGENTS.md                # Manual universal do agente
├── PROGRESSO.md             # Visão humana sincronizada a partir de estado.json
└── README.md                # README do seu workspace (preservado no update)
```

## O que `beremiz update` atualiza vs. preserva

Quando sai uma versão nova do Beremiz, atualize sua CLI global (`npm install -g @diasgarcia/beremiz@latest`) ou rode via `npx @diasgarcia/beremiz@latest update`:

| Escopo | Comportamento no `beremiz update` |
| --- | --- |
| `AGENTS.md`, `.agents/skills/`, `.beremiz/agentes/`, `.beremiz/regras/`, `.beremiz/curriculo/`, `.beremiz/linguagens/`, `scripts/` | **Atualizados** quando há diferença real de conteúdo (finais de linha CRLF/LF são normalizados) |
| SDKs oficiais dentro de `trilhas/<tier1>/` | **Atualizados** automaticamente para refletir melhorias de protocolo e escala |
| `trilhas/` (teoria, exercícios, testes, Vida Real), `.beremiz/estado.json`, `.beremiz/armadilhas.json`, `.beremiz/linguagens-locais/`, `README.md`, `PROGRESSO.md`, `.gitignore` | **Preservados intactos** |

<div class="beremiz-callout">
  <strong>Proteção contra downgrade silencioso</strong>
  <p>O campo <code>versao_plataforma</code> em <code>.beremiz/estado.json</code> registra a versão do motor usada no workspace. Se você tentar rodar <code>beremiz update</code> com uma CLI mais antiga que o workspace, o comando bloqueia automaticamente e orienta a atualizar a CLI antes (use <code>--force</code> apenas se quiser forçar downgrade deliberadamente).</p>
</div>

## Disciplina Git multi-trilha (`guardiao-git`)

- **Padrão de branch de estudo:** `trilha/<linguagem>/modulo-<NN>-<slug>` (ex.: `trilha/python/modulo-01-arrays-e-loops`).
- **Branches protegidas:** `guardiao-git` bloqueia commits em `main`, `master`, `template` ou qualquer branch diferente da derivada pelo `estado.json`.
- **Staging explícito:** nunca executa `git add .` ou `git push` automático; commita apenas os caminhos do exercício ou progresso quando você chama explicitamente a skill **`commit`**.
- **Conferência rápida:** rode `beremiz status` para validar em segundos se `estado.json`, arquivos no disco e branch Git estão consistentes.
