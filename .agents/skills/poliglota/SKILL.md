---
name: poliglota
description: Permite abrir uma nova trilha em outra linguagem, alternar a trilha ativa ou revisitar Bosses/módulos já concluídos em outra linguagem dentro do mesmo repositório Beremiz (em trilhas/<linguagem>/). Use quando o aluno pedir para trocar de linguagem, adicionar outra linguagem ou refazer um módulo/Boss em outro idioma.
---

# Skill: Poliglota (Multi-Linguagem no Mesmo Repositório)

Permite provar que o domínio é de **algoritmo e raciocínio**, e não de sintaxe de uma única linguagem.

## Procedimento

1. Leia `.beremiz/estado.json` para listar todas as trilhas já iniciadas e a `trilha_ativa` atual.
2. Identifique a intenção do aluno:
   - **Alternar para uma trilha já existente:** atualize `trilha_ativa` em `.beremiz/estado.json`, execute `beremiz-engine sync-progresso` e informe o estado e a branch esperada (`trilha/<lang>/modulo-NN-slug`).
   - **Abrir uma nova linguagem (Tier 1 ou Tier 2):**
     1. Valide o ambiente via `beremiz-engine doctor --lang <id> --json` (ou crie o pack local em `.beremiz/linguagens-locais/<id>/` para Tier 2).
     2. Execute `beremiz-engine init --lang <id>` para materializar `trilhas/<id>/` preservando intactas todas as trilhas anteriores.
     3. Pergunte se o aluno quer:
        - **(a) Trilha completa desde o Módulo 1** na nova linguagem; ou
        - **(b) Modo Desafio Cruzado (Bosses):** revisitar apenas os Bosses reais do LeetCode (ou exercícios-chave) de módulos que ele já concluiu em outra linguagem!
3. Nunca apague nem sobrescreva arquivos de outras trilhas em `trilhas/`.
4. Lembre o aluno de trocar para a branch correspondente (`trilha/<nova_lang>/modulo-NN-slug`) antes de fazer commits.
