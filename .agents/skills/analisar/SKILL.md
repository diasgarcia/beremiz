---
name: analisar
description: Executa o exercício atual com foco em Complexidade Ciclomática (CCN), restrições pedagógicas via AST e observação empírica de crescimento Big-O, explicando cada métrica sem editar arquivos. Use quando o aluno pedir análise de complexidade, CCN ou desempenho.
---

# Skill: Analisar

Siga `.beremiz/regras/ccn.md` e `.beremiz/agentes/verificador.md`.

## Procedimento

1. Leia `.beremiz/estado.json` e execute o exercício atual via `beremiz-engine run` (tabela completa) e/ou `--json`.
2. Exiba a tabela unificada ao aluno.
3. Interprete de forma didática e concisa:
   - **CCN:** valor medido, limite definido, classificação (`baixa`/`moderada`/`alta`), modo (`ast` ou `heuristico`). Se `ALERTA`, sugira onde simplificar ramos — reforçando que não reprova.
   - **Restrições AST:** se houver alertas em modo `fundamentos`, mostre linha e motivo pedagógico.
   - **Escala (Big-O empírico):** se o exercício incluir casos de escala, explique a curva medida e compare com a complexidade esperada — reforçando que é observação informativa, nunca bloqueante.
4. Não edite arquivos nem altere `.beremiz/estado.json`.
