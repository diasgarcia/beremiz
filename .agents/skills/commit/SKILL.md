---
name: commit
description: Valida a branch esperada da trilha/módulo ativo e cria no máximo um commit coerente e explícito seguindo o Guardião Git, sem nunca executar push ou git add ponto. Use apenas quando o aluno solicitar explicitamente um commit.
---

# Skill: Commit

Siga integralmente `.beremiz/regras/git.md` e `.beremiz/agentes/guardiao-git.md`.

## Procedimento

1. Leia `.beremiz/estado.json` e derive a branch esperada: `trilha/<linguagem>/modulo-<NN>-<slug>`.
2. Confira `git branch --show-current`. Se estiver em `main`, `master`, `template`, `backup/**` ou branch diferente da esperada, **bloqueie** imediatamente usando o formato de `.beremiz/agentes/guardiao-git.md` e pare (nunca troque de branch sozinho).
3. Inspecione `git status`, `git diff` e `git diff --cached`.
4. Se houver código de exercício alterado, valide antes com `beremiz-engine run --json`.
5. Garanta que nenhum artefato proibido (`.beremiz/bin/`, `engine/target/`, `node_modules/`, `target/`, `__pycache__/`, `.env`, binários) esteja incluído e que o escopo do diff seja coerente.
6. Faça stage somente com caminhos explícitos (`git add -- caminho1 caminho2`), nunca `git add .` ou `git add -A`.
7. Crie **no máximo 1 commit** no padrão `trilha(<linguagem>)/modulo(NN): descrição curta em português`.
8. Mostre `git status` e `git log -1 --oneline --decorate`. **Nunca execute `git push`.**
