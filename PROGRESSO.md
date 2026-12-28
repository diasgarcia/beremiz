# Progresso — Beremiz

> Arquivo sincronizado automaticamente a partir de `.beremiz/estado.json`.

## Estado atual

- Trilha ativa: `python` (oficial)
- Módulo atual: 01 — Arrays e loops
- Modo atual: vida_real
- Branch esperada: `trilha/python/modulo-01-arrays-e-loops`
- Exercício atual: Prática 02 — Métricas de SLA de um Lote de Requisições
- Arquivo atual: `trilhas/python/vida_real/01_arrays_e_loops/pratica_02.py`
- Arquivo de teste: `trilhas/python/testes/vida_real/01_arrays_e_loops/test_pratica_02.py`
- Função atual: `metricas_sla`
- Status: aprovado

## Competências do módulo (11/11)

- [x] `acumulacao_linear` — Acumular valores (soma/produto) em um único laço com elemento neutro correto
- [x] `contagem_condicional` — Contar elementos que atendem a uma condição
- [x] `extremos_max_min` — Encontrar maior e menor valor sem assumir zero como inicial (suportando negativos)
- [x] `busca_linear_existencia` — Verificar existência de um alvo com retorno antecipado (early return)
- [x] `busca_linear_indice` — Encontrar primeira e última posição de um alvo retornando sentinela quando ausente
- [x] `construcao_novo_array` — Construir novo array transformado ou invertido sem mutar a entrada
- [x] `comparacao_vizinhos` — Comparar elementos adjacentes controlando limites (evitando off-by-one)
- [x] `sequencia_consecutiva` — Rastrear maior sequência consecutiva resetando contador quando a condição quebra
- [x] `soma_prefixo` — Construir soma acumulada (prefix sum) e usar soma esquerda vs direita
- [x] `pares_forca_bruta` — Percorrer pares (i < j) com loops aninhados e compreender o custo O(n²)
- [x] `matriz_2d_basica` — Percorrer matrizes 2D acumulando linhas e colunas

## Bosses LeetCode do módulo (4/4)

- [x] #1480 — Running Sum of 1d Array (Easy)
- [x] #1672 — Richest Customer Wealth (Easy)
- [x] #485 — Max Consecutive Ones (Easy)
- [x] #724 — Find Pivot Index (Easy)

## Módulos

- [x] 01 — Arrays e loops *(Vida Real: 2 concluída(s))*
- [ ] 02 — Strings
- [ ] 03 — HashMap e HashSet
- [ ] 04 — Dois ponteiros
- [ ] 05 — Janela deslizante
- [ ] 06 — Pilha e fila
- [ ] 07 — Busca binária
- [ ] 08 — Recursão e backtracking
- [ ] 09 — Lista encadeada
- [ ] 10 — Árvores
- [ ] 11 — Grafos

## Histórico

| Data | Módulo | Exercício | Modo | Status | Observações |
|---|---|---|---|---|---|
| 2026-12-27 | 01_arrays_e_loops | Exercício 01 — O Balanço da Caravana | fundamentos | concluido | Competência acumulacao_linear dominada. Casos extremos: lista vazia, um elemento, negativos, zeros, todos iguais, valores grandes. Armadilha indice_vs_valor corrigida após dica Nível 1. CCN 3/3 OK (ast); restrições AST ok; escala linear (~1.00). |
| 2026-12-27 | 01_arrays_e_loops | Exercício 02 — O Painel de Sobrecarga da Caravana | fundamentos | concluido | Competência contagem_condicional dominada. Casos extremos: listas vazias, um elemento, igual ao limite (não conta), negativos, zeros, todos iguais, duplicados, valores grandes. Comparação estrita leituras[i] > limites[i] por índice nas duas listas; entrada somente leitura. CCN 3/4 OK (ast); restrições AST ok; escala linear (~0.98). Polimento pós-revisão: laço em range(len(leituras)) e linha em branco antes do return removida. |
| 2026-12-27 | 01_arrays_e_loops | Exercício 03 — Os Fardos da Caravana | fundamentos | concluido | Competência extremos_max_min dominada. Casos extremos: lista vazia (None), um elemento, apenas negativos, zeros, todos iguais, extremos no início/fim, valores grandes, duplicados. Armadilha indice_vs_valor não reapareceu (laço por índice com valores[i]). CCN 5/6 OK (ast); restrições AST ok; escala linear (~0.99). Polimento pós-revisão: adotada a guarda com early return (if not valores: return None) e removido o bloco comentado. |
| 2026-12-27 | 01_arrays_e_loops | Exercício 04 — O Fardo Procurado | fundamentos | concluido | Competência busca_linear_existencia dominada. Casos extremos: lista vazia, um elemento, alvo no início/meio/fim, ausente, negativos, zero, duplicados, todos iguais, valores grandes. Retorno antecipado ao encontrar o alvo e return False fora do laço; sem operador in; laço por índice com valores[i]. CCN 3/4 OK (ast); restrições AST ok; escala linear (~1.00). |
| 2026-12-27 | 01_arrays_e_loops | Exercício 05 — As Pegadas do Fardo | fundamentos | concluido | Competência busca_linear_indice dominada. Casos extremos: lista vazia, um elemento, ocorrência única, duplicados, alvo no início/fim, ausente, negativos, zero, todos iguais, valores grandes. Sentinela -1 para ausente; índices devolvidos (não valores). CCN 4/5 OK (ast); restrições AST ok; escala linear (~0.99). Polimento pós-revisão: removida a condição redundante if i > ultima, atualizando ultima = i a cada acerto. |
| 2026-12-27 | 01_arrays_e_loops | Exercício 06 — O Espelho da Caravana | fundamentos | concluido | Competência construcao_novo_array dominada. Casos extremos: lista vazia, um elemento, duplicados, negativos/zero, palíndromo, todos iguais, valores grandes; verificado que a entrada permanece intacta e que a saída é nova lista (identidade). Laço por índice de trás para frente (range(len-1, -1, -1)) com append; sem fatiamento/reversed. CCN 2/3 OK (ast); restrições AST ok; escala linear (~0.97). |
| 2026-12-27 | 01_arrays_e_loops | Exercício 07 — As Subidas da Estrada | fundamentos | concluido | Competência comparacao_vizinhos dominada com apoio de dicas níveis 1, 2 e 3 (off-by-one no range(len) ao acessar i+1 e comparação invertida na 1ª tentativa; armadilha registrada). Solução final: range(len(valores) - 1) com valores[i] < valores[i + 1]. Casos extremos: vazia, um elemento, dois iguais, todos subindo/descendo/iguais, alternado, negativos, zeros, valores grandes. CCN 3/4 OK (ast); restrições AST ok; escala linear (~1.01). |
| 2026-12-27 | 01_arrays_e_loops | Exercício 08 — A Ladeira Mais Longa | fundamentos | concluido | Competência sequencia_consecutiva dominada. Reforço de off_by_one bem-sucedido: já usou range(len(valores) - 1) e comparação estrita de vizinhos desde a 1ª tentativa. Precisou de dicas (nível 3 explícito e nível 1) para corrigir contador += 0 e incluir o registro do melhor. Solução com dois contadores (atual e melhor) e reset do atual na quebra. Casos extremos: vazia, um elemento, todos subindo/descendo/iguais, alternado, empate quebrando, negativos, valores grandes, sequência no início/fim. CCN 4/5 OK (ast); restrições AST ok; escala linear (~1.01). |
| 2026-12-27 | 01_arrays_e_loops | Exercício 09 — Max Consecutive Ones (LeetCode 485) | fundamentos | concluido | Boss LeetCode 485 vencido (competências exigidas já dominadas: contagem_condicional, extremos_max_min, sequencia_consecutiva). Solução com dois contadores (atual e melhor), reset do atual no zero, laço por índice em range(len(nums)); devolve 0 para vazia/sem 1. Casos extremos: vazia, apenas zeros, um elemento (0 e 1), todos uns, exemplos do LeetCode, sequência no início/fim/meio, alternado, duas sequências iguais, cem uns. CCN 4/5 OK (ast); restrições AST ok; escala linear (~0.97). |
| 2026-12-27 | 01_arrays_e_loops | Exercício 10 — O Peso Acumulado da Caravana | fundamentos | concluido | Competência soma_prefixo dominada (soma prefixa estrita / soma esquerda). Acerto na 1ª tentativa, sem dicas. Um único laço for valor in valores: append do acumulado antes de somar o valor corrente; nova lista devolvida sem mutar a entrada. Casos extremos: vazia, um elemento, negativos/zero, palíndromo, todos iguais, todos zeros, valores grandes, duplicados, cem valores; entrada preservada e identidade da nova lista verificadas. Reforço de indice_vs_valor ok (acumulou valores, não índices). CCN 2/3 OK (ast); restrições AST ok; escala linear (~0.94). |
| 2026-12-27 | 01_arrays_e_loops | Exercício 11 — Running Sum of 1d Array (LeetCode 1480) | fundamentos | concluido | Boss LeetCode 1480 vencido (competências exigidas já dominadas: acumulacao_linear, construcao_novo_array, soma_prefixo). Acerto na 1ª tentativa, sem dicas. Ajuste correto em relação ao Exercício 10: acumulado += num antes do append (prefixo inclusivo); anotações de tipo nas duas variáveis locais. Casos extremos: vazia, um elemento, exemplos 1–3 do LeetCode, negativos/zero, alternância de sinais, duplicados, palíndromo, todos zeros, valores grandes, cem valores; entrada preservada e identidade da nova lista verificadas. CCN 2/3 OK (ast); restrições AST ok; escala linear (~0.70, tempo absoluto pequeno). |
| 2026-12-27 | 01_arrays_e_loops | Exercício 12 — Find Pivot Index (LeetCode 724) | fundamentos | concluido | Boss LeetCode 724 vencido (competências exigidas já dominadas: acumulacao_linear, soma_prefixo, busca_linear_indice). Solução em duas passadas: total da lista e, na segunda, soma_esquerda acumulada + identidade soma_direita = total - soma_esquerda - nums[i]; retorno antecipado no primeiro pivô (menor índice) e -1 ao final. Casos extremos: vazia, unitária (0 e 5), exemplos 1–3 do LeetCode, sem pivô, todos zeros, todos iguais, apenas negativos, pivô no início/fim, múltiplos pivôs (devolve o menor), valores grandes, cem valores. CCN 4/5 OK (ast); restrições AST ok; escala linear (~0.98). Sem dicas. Correção de gabarito: os casos 'pivo no fim' e 'pivo no inicio' tinham expectativa errada do criador ([1,2,3,6] e [6,1,2,3] não têm pivô) e foram corrigidos para [1,-1,5]->2 e [5,1,-1]->0; a solução do aluno estava correta desde o início. |
| 2026-12-28 | 01_arrays_e_loops | Exercício 13 — Os Pares Equilibrados da Caravana | fundamentos | concluido | Competência pares_forca_bruta dominada. Acerto na 1ª tentativa, sem dicas. Laços aninhados for i in range(n) e for j in range(i + 1, n) com n = len(valores) cacheado; condição valores[i] + valores[j] == alvo e contagem por incremento; sem pares duplicados nem autocomparação. Casos extremos: vazia, um elemento, dois elementos (com/sem alvo), duplicados por índice ([1,1,1]→3, [5,5,5,5]→6), todos zeros, negativos, apenas negativos, alvo ausente, dois pares, valores grandes, cem valores. CCN 4/5 OK (ast); restrições AST ok; escala quadrática (~2.17), como esperado para O(n²) declarado (não bloqueante). |
| 2026-12-28 | 01_arrays_e_loops | Exercício 14 — O Mapa da Caravana | fundamentos | concluido | Competência matriz_2d_basica dominada. Acerto na 1ª tentativa, sem dicas. Guarda para matriz vazia (early return [], []) antes de ler len(matriz[0]); num_linhas e num_colunas cacheados; laços por índice nas duas orientações (linhas: i × j; colunas: j × i); listas novas sem mutar a matriz. Casos extremos: vazia, 1x1, uma linha, uma coluna, 2x2, exemplos do LeetCode 1672, negativos, todos zeros, todos iguais, valores grandes, retangular 3x4, dez por dez; matriz preservada e retorno em tupla verificados. CCN 6/7 OK (ast); restrições AST ok; escala linear (~1.02). |
| 2026-12-28 | 01_arrays_e_loops | Exercício 15 — Richest Customer Wealth (LeetCode 1672) | fundamentos | concluido | Boss LeetCode 1672 vencido (competências exigidas já dominadas: acumulacao_linear, extremos_max_min, matriz_2d_basica). Módulo 01 concluído: 11/11 competências e 4/4 Bosses. Acerto na 1ª tentativa, sem dicas. Solução por linhas: for cliente in accounts com acumulador riqueza_atual somando for saldo in cliente e comparação if riqueza_atual > maior_riqueza; matriz vazia retorna 0 pelo inicializador. Casos extremos: vazia, 1x1, um cliente vários bancos, vários clientes um banco, exemplos 1–3 do LeetCode, todos zeros, todos iguais, máximo no início/meio/fim, empate no topo, valores grandes, cliente rico entre outros, dez por dez; matriz preservada. CCN 4/6 OK (ast); restrições AST ok; escala linear (~1.08). |
| 2026-12-28 | 01_arrays_e_loops | Prática 01 — Fechamento Financeiro do Mês | vida_real | concluido | Etapa vida_real — prática opcional do módulo 01. Acerto na 1ª tentativa, sem dicas. Solução idiomática com generator expressions lazy: sum(valor for valor in lancamentos if valor > 0) e sum(abs(valor) for valor in lancamentos if valor < 0); saldo = receitas - despesas; max(lancamentos, default=0) cobre a lista vazia; len(lancamentos) em O(1). Três passadas lineares (duas somas + máximo) = O(n) tempo, O(1) memória extra. Casos extremos: vazia, unitário positivo/negativo/zero, exemplo misto, entrada preservada, apenas receitas, apenas despesas, todos zeros, zeros entre lançamentos, duplicados que zeram o saldo, máximo no início/meio/fim, valores grandes, cem valores. CCN 5/8 OK (ast); restrições AST ok (modo vida_real); escala linear (~1.01). |
| 2026-12-28 | 01_arrays_e_loops | Prática 02 — Métricas de SLA de um Lote de Requisições | vida_real | concluido | Etapa vida_real — prática opcional do módulo 01. Acerto na 1ª tentativa, sem dicas. Solução idiomática: len(latencias) em O(1); sum(1 for latencia in latencias if latencia > limite_ms) com generator lazy e comparação estrita; sum(latencias) e max(latencias, default=0) em passadas lineares; conditional expressions (if total else 0.0) evitam divisão por zero no lote vazio. Três passadas lineares = O(n) tempo, O(1) memória extra. Casos extremos: lote vazio, unitários abaixo/igual/acima do limite, exemplo misto, entrada preservada, cinco requisições, todos zeros, todos iguais ao limite, todos acima, fronteira 99/100/101, limite zero, valores grandes, dez logs, cem requisições. CCN 5/7 OK (ast); restrições AST ok (modo vida_real); escala linear (~0.87). Polimento sugerido: remover o from __future__ import annotations duplicado (linhas 44 e 47). |
