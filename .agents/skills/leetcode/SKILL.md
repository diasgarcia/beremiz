---
name: leetcode
description: Conecta o progresso do aluno na trilha Beremiz a problemas reais do LeetCode compatíveis com as competências e módulos já concluídos, filtrando por easy, medium ou hard sem antecipar estruturas nem entregar soluções. Use quando o aluno pedir recomendações de LeetCode, Bosses do módulo ou filtrar problemas por dificuldade.
---

# Skill: LeetCode

Montar uma ponte segura entre as competências dominadas no Beremiz e problemas reais do LeetCode, sem antecipar estruturas de módulos futuros nem entregar soluções.

## Preparação

1. Leia `AGENTS.md`, `.beremiz/estado.json` e o currículo do módulo solicitado em `.beremiz/curriculo/modulos/`.
2. Considere elegível somente um módulo concluído — ou, dentro do módulo atual, apenas Bosses cujas **100% das competências exigidas** já estejam marcadas como dominadas em `estado.json`.
3. Interprete filtros de dificuldade quando informados: `easy`/`fácil` → Easy; `medium`/`médio` → Medium; `hard`/`difícil` → Hard.
4. Não edite arquivos, não altere progresso e não execute operações Git.

## Seleção e Apresentação

1. Priorize os `bosses_leetcode` definidos no currículo do módulo e problemas extras compatíveis com as competências já dominadas.
2. Respeite estritamente o filtro de dificuldade solicitado — se não houver problema compatível naquele nível e módulo, informe isso diretamente sem completar com outro nível ou módulo futuro.
3. Liste no máximo **3 problemas** em ordem crescente de dificuldade pedagógica, informando para cada um:
   - número e título oficial (verificando link oficial se houver acesso web, ou sinalizando claramente caso não tenha sido verificado online — nunca invente URLs ou metadados);
   - dificuldade;
   - quais competências já dominadas ele combina;
   - qual restrição pedagógica deve ser mantida (e se alguma otimização avançada depende de módulo futuro).
4. Não forneça solução, código, pseudocódigo nem passos que revelem o algoritmo.
5. Encerre sugerindo a ordem de tentativa e oferecendo criar o Boss no formato Beremiz se ele ainda não foi resolvido no módulo.
