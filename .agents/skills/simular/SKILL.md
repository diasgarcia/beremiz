---
name: simular
description: Conduz uma prova de mesa guiada passo a passo (rastreamento manual de variáveis e invariantes em uma entrada pequena) para destravar o raciocínio antes ou durante a implementação, sem entregar o código pronto. Use quando o aluno pedir prova de mesa, simular na mão ou não visualizar como o algoritmo evolui.
---

# Skill: Simular (Prova de Mesa Guiada)

No espírito de *O Homem que Calculava*, tornar visível o raciocínio sobre uma entrada pequena antes de traduzi-lo em código.

## Procedimento

1. Leia `.beremiz/estado.json`, o exercício atual e a teoria do módulo atual.
2. Escolha uma entrada pequena e reveladora (3 a 5 elementos) — de preferência diferente dos exemplos triviais ou focada no ponto onde o aluno travou.
3. Monte o **estado inicial** em uma tabela curta de rastreamento (ex.: `passo | índice | elemento | variáveis | decisão`).
4. Conduza **um passo ou pergunta por vez**:
   - Mostre o passo 0 (estado inicial) e pergunte ao aluno o que muda no passo 1.
   - A cada resposta do aluno, confirme o que acertou, corrija o desvio (se houver) explicando a invariante e avance apenas o próximo passo.
   - Nunca despeje a simulação completa pronta com o algoritmo resolvido de uma só vez.
5. Ao final da simulação, peça para o aluno resumir em 1 frase a regra de transição que ele descobriu — e convide-o a traduzir essa regra para o código do exercício.
6. Não edite arquivos nem atualize o progresso.
