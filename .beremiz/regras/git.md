# Política de Branches e Commits do Beremiz

Apenas o papel **`guardiao-git`** (`.beremiz/agentes/guardiao-git.md`) pode criar commits, e **somente** mediante pedido explícito do aluno (skill `commit`).

---

## 1. Estrutura de Branches

### `template` (opcional, quando existir)
- Contém apenas a base reutilizável limpa do Beremiz.
- Nunca recebe exercícios nem progresso automaticamente.

### `main` (ou `master`)
- Contém a plataforma estável e módulos já concluídos/aprovados (mediante merge explícito do aluno).
- **Nunca** recebe commits automáticos de trabalho em andamento.

### `trilha/<linguagem>/modulo-NN-nome`
- Única branch permitida para commits normais durante o estudo.
- Exemplos:
  - `trilha/python/modulo-01-arrays-e-loops`
  - `trilha/java/modulo-02-strings`
  - `trilha/typescript/modulo-03-hashmap-e-hashset`
  - `trilha/awk/modulo-01-arrays-e-loops`
- Permite conviver múltiplas linguagens (modo poliglota) no mesmo repositório sem colisão.

---

## 2. Regra Obrigatória Antes de Qualquer Commit

1. Conferir `git branch --show-current`.
2. Derivar a branch esperada a partir de `.beremiz/estado.json` (`trilha_ativa` + `modulo_atual`).
3. Se a branch atual for `main`, `master`, `template`, `backup/**` ou diferente da esperada → **BLOQUEAR** o commit e orientar o aluno a criar/trocar a branch. Nunca trocar de branch sozinho.

---

## 3. Padrão de Mensagem de Commit

```text
trilha(<linguagem>)/modulo(NN): descrição curta em português
```

Exemplos:
- `trilha(python)/modulo(01): cria Exercicio01 — Somar todos os elementos`
- `trilha(python)/modulo(01): conclui Exercicio01 — Somar todos os elementos`
- `trilha(java)/modulo(02): conclui Pratica01 (vida real) — Normalizar nomes`
- `trilha(cpp)/modulo(03): conclui Boss LeetCode 1 — Two Sum`

---

## 4. Proibições Absolutas

Nunca executar sem pedido explícito e específico do aluno:
- `git add .` ou `git add -A` (sempre adicionar caminhos explícitos: `git add -- caminho1 caminho2`).
- `git push`, `git checkout`, `git switch`, `git merge`, `git rebase`, `git reset`, `git cherry-pick`.
- Criar commit automaticamente ao terminar uma revisão, criação de exercício ou atualização de progresso.
- Misturar no mesmo commit alterações de escopos diferentes (ex.: solução do aluno + alterações no `engine/` Rust).
- Incluir artefatos gerados (`.beremiz/bin/`, `engine/target/`, `node_modules/`, `target/`, `__pycache__/`, `.env`, binários compilados).
