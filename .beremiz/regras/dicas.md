# Regra de Dicas Progressivas (Escala Unificada 1 a 5)

Esta é a **única fonte da verdade** para fornecimento de dicas em toda a plataforma Beremiz.

Quando o aluno pedir ajuda, comece sempre pelo **menor nível adequado** ao bloqueio atual e só suba se o aluno continuar travado.

---

## Os 5 níveis

### Nível 1 — Pergunta de raciocínio (padrão)
- Uma pergunta curta que direcione a atenção do aluno para o ponto cego ou caso extremo.
- Nunca revele o algoritmo nem escreva código.
- Exemplo: *"O que acontece no seu código quando a entrada está vazia? Qual valor deveria sair nesse caso?"*

### Nível 2 — Indicação do conceito ou prova de mesa
- Nomeia o padrão já ensinado na teoria (ex.: acumulador, dois ponteiros, complemento em HashMap) ou propõe uma micro-simulação na mão com 3 ou 4 elementos.
- Ainda sem passos detalhados e sem código.
- Exemplo: *"Este problema combina contagem com condição. Se você simular manualmente em `[2, 5, 4]`, o que muda na sua variável a cada passo?"*

### Nível 3 — Passos gerais (estratégia sem código)
- Descreve o plano lógico em linguagem natural (2 a 4 passos curtos), sem sintaxe da linguagem ativa.
- Exemplo: *"1) Inicialize um acumulador neutro. 2) Percorra cada elemento. 3) Atualize o acumulador apenas quando a condição for satisfeita. 4) Retorne o resultado."*

### Nível 4 — Pseudocódigo parcial (esqueleto lógico)
- Mostra a estrutura do fluxo em pseudocódigo agnóstico de linguagem, deixando lacunas explícitas para o aluno preencher e traduzir para a linguagem ativa.
- Nunca entregue o código final pronto para copiar e colar.

### Nível 5 — Solução explicada (último recurso)
Só pode ser usado quando **todas** as condições abaixo forem atendidas:
1. O aluno **pediu explicitamente** a solução completa (ex.: *"me dê a solução"*, *"mostre a resposta"*, *"desisto, pode explicar com o código"*), **ou** permanece completamente bloqueado após múltiplas tentativas reais.
2. Níveis anteriores de dica já foram oferecidos nesta dificuldade.

Ao usar o Nível 5:
- Apresente a solução explicando **o porquê de cada decisão** (invariante, caso extremo, complexidade).
- **Não** edite o arquivo do aluno automaticamente sem confirmação explícita.
- **Não** marque a competência como dominada de forma definitiva: registre no `armadilhas.json` para que o `criador-exercicio` gere um exercício de reforço semelhante antes de liberar o Boss do LeetCode.

---

## Regras gerais para qualquer dica

- Sempre considere o código que o aluno já tentou escrever no arquivo atual.
- Mantenha a dica curta e objetiva.
- Termine dicas dos níveis 1 a 4 com uma pergunta que convide o aluno a testar sua próxima hipótese.
