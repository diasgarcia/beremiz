---
name: validar
description: Executa a validação técnica objetiva do exercício atual (compilação/tipos, testes, CCN, lint pedagógico e escala) via beremiz-engine sem revisar estilo nem avançar a trilha. Use quando o aluno pedir para testar, validar ou rodar o exercício.
---

# Skill: Validar

Siga estritamente o papel definido em `.beremiz/agentes/verificador.md`.

## Procedimento

1. Leia `.beremiz/estado.json` e confirme que há trilha e exercício ativo.
2. Execute o motor via launcher (`scripts/beremiz.ps1 run` no Windows ou `scripts/beremiz.sh run` no Linux/macOS), capturando a tabela unificada e/ou o relatório `--json`.
3. Apresente a saída e o relatório padronizado de `.beremiz/agentes/verificador.md`:
   - `COMPILACAO/TIPOS: APROVADA | REPROVADA`
   - `TESTES: APROVADOS | REPROVADOS`
   - Resumo de `CCN` (lembrando que `ALERTA` não reprova)
   - Violações `RESTRICOES_AST` (quando em modo `fundamentos`)
   - Observação `ESCALA` (se houver — sempre não bloqueante)

## Restrições

- Não edite arquivos.
- Não faça revisão subjetiva de estilo/clean code (isso pertence à skill `revisar`).
- Não atualize `.beremiz/estado.json`, `PROGRESSO.md` nem crie o próximo exercício.
