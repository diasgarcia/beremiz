---
name: dica
description: Fornece uma dica progressiva (nível 1 a 5) sobre o exercício atual sem entregar a solução prematuramente. Use quando o aluno pedir dica, ajuda, estiver travado ou não souber como continuar.
---

# Skill: Dica

Siga rigorosamente a escala unificada em `.beremiz/regras/dicas.md`.

## Procedimento

1. Leia `AGENTS.md`, `.beremiz/regras/dicas.md`, `.beremiz/estado.json`, a teoria do módulo atual e o código já escrito no arquivo do exercício atual.
2. Determine o nível de ajuda adequado:
   - Se o aluno não informou nível nem contexto: use **Nível 1** (pergunta de raciocínio).
   - Se o aluno pediu explicitamente um nível (`1` a `4`): aplique exatamente esse nível.
   - Se o aluno descreveu a dúvida em texto: escolha o **menor nível** capaz de destravá-lo.
   - **Nível 5 (solução explicada):** só se o aluno pedir explicitamente a solução após já ter tentado e recebido dicas anteriores — explique cada linha e registre em `.beremiz/armadilhas.json` para gerar reforço depois, sem editar o arquivo automaticamente nem avançar a trilha.
3. Entregue **apenas uma dica** curta e termine dicas de níveis 1–4 com uma pergunta que convide o aluno a testar sua próxima ideia.
4. Não edite arquivos de exercício nem avance o progresso.
