# Progresso — Beremiz

> Arquivo sincronizado automaticamente a partir de `.beremiz/estado.json`.

## Estado atual

- Trilha ativa: `cpp` (oficial)
- Módulo atual: 11 — Grafos
- Modo atual: vida_real
- Branch esperada: `trilha/cpp/modulo-11-grafos`
- Exercício atual: Prática 03 — Análise de Raio de Impacto em Cascata
- Arquivo atual: `trilhas/cpp/vida_real/11_grafos/pratica_03.cpp`
- Arquivo de teste: `trilhas/cpp/testes/vida_real/11_grafos/test_pratica_03.cpp`
- Função atual: `servicos_impactados`
- Status: aprovado

## Competências do módulo (6/6)

- [x] `representacao_lista_adjacencia` — Construir lista de adjacência (direcionada e não-direcionada) a partir de lista de arestas
- [x] `dfs_bfs_com_visitados` — Executar DFS e BFS marcando visitados no momento correto para evitar ciclos e duplicatas na fila
- [x] `componentes_conexos_e_grids` — Modelar matriz 2D como grafo implícito (4 direções) para contar componentes conexos / ilhas
- [x] `menor_caminho_nao_ponderado_bfs` — Usar BFS (inclusive multi-origem) para calcular distância mínima em grafos sem peso
- [x] `clonagem_grafo_mapa_nos` — Clonar estrutura com ciclos usando mapa de nó original -> cópia
- [x] `deteccao_ciclo_e_ordenacao_topologica` — Detectar ciclos em grafos direcionados (3 estados ou algoritmo de Kahn / grau de entrada)

## Bosses LeetCode do módulo (4/4)

- [x] #200 — Number of Islands (Medium)
- [x] #133 — Clone Graph (Medium)
- [x] #994 — Rotting Oranges (Medium)
- [x] #207 — Course Schedule (Medium)

## Módulos

- [x] 01 — Arrays e loops *(Vida Real: 3 concluída(s))*
- [x] 02 — Strings *(Vida Real: 3 concluída(s))*
- [x] 03 — HashMap e HashSet *(Vida Real: 3 concluída(s))*
- [x] 04 — Dois ponteiros *(Vida Real: 3 concluída(s))*
- [x] 05 — Janela deslizante *(Vida Real: 3 concluída(s))*
- [x] 06 — Pilha e fila *(Vida Real: 3 concluída(s))*
- [x] 07 — Busca binária *(Vida Real: 3 concluída(s))*
- [x] 08 — Recursão e backtracking *(Vida Real: 3 concluída(s))*
- [x] 09 — Lista encadeada *(Vida Real: 3 concluída(s))*
- [x] 10 — Árvores *(Vida Real: 3 concluída(s))*
- [x] 11 — Grafos *(Vida Real: 3 concluída(s))*

## Histórico

| Data | Módulo | Exercício | Modo | Status | Observações |
|---|---|---|---|---|---|
| 2027-01-01 | 01_arrays_e_loops | Exercício 01 — O Inventário do Alquimista | fundamentos | aprovado | Acumulação linear com elementos neutros corretos, 11/11 testes, CCN 2 (limite 3), O(n) tempo / O(1) espaço. |
| 2027-01-01 | 01_arrays_e_loops | Exercício 02 — O Painel da Estação Solar | fundamentos | aprovado | Contagem condicional com acumulação na mesma passada (limite estrito), 15/15 testes, CCN 3 (limite 4), O(n) tempo / O(1) espaço. |
| 2027-01-01 | 01_arrays_e_loops | Exercício 03 — O Termômetro da Expedição Polar | fundamentos | aprovado | Extremos max/min inicializados no primeiro elemento (suporta todos negativos e valores além de int), polimento aplicado: range-for idiomático, 17/17 testes, CCN 5 (limite 6), O(n) tempo / O(1) espaço. |
| 2027-01-01 | 01_arrays_e_loops | Exercício 04 — O Manifesto do Armazém do Porto | fundamentos | aprovado | Busca linear com retorno antecipado (return true ao encontrar; false ao fim), 21/21 testes, CCN 3 (limite 4), O(n) pior caso / O(1) melhor caso, O(1) espaço. |
| 2027-01-01 | 01_arrays_e_loops | Exercício 05 — O Catálogo da Biblioteca de Bagdá | fundamentos | aprovado | Busca linear em passada única para primeira e última posição com sentinela -1, 24/24 testes, CCN 4 (limite 6), O(n) tempo / O(1) espaço. |
| 2027-01-01 | 01_arrays_e_loops | Exercício 06 — O Espelho do Salão de Córdoba | fundamentos | aprovado | Construção de novo vetor invertido em passada única (sem mutar a entrada, sem underflow de size_t), 16/16 testes, CCN 2 (limite 3), O(n) tempo / O(n) espaço. |
| 2027-01-01 | 01_arrays_e_loops | Exercício 07 — O Observatório de Maraghê | fundamentos | aprovado | Comparação de vizinhos com laço iniciando em i=1 (sem off-by-one), 23/23 testes, CCN 3 (limite 4), O(n) tempo / O(1) espaço. |
| 2027-01-01 | 01_arrays_e_loops | Exercício 08 — O Mosaico de Babilônia | fundamentos | aprovado | Maior sequência consecutiva com contador atual/melhor e reset para 1 na quebra, 19/19 testes, CCN 5 (limite 6), O(n) tempo / O(1) espaço. |
| 2027-01-01 | 01_arrays_e_loops | Exercício 09 — O Equilíbrio da Ponte de Isfahan | fundamentos | aprovado | Soma prefixo: soma total + soma à esquerda corrente, retorno antecipado no primeiro equilíbrio, 25/25 testes, CCN 4 (limite 6), O(n) tempo / O(1) espaço. |
| 2027-01-01 | 01_arrays_e_loops | Exercício 10 — Os Pares de Al-Kwarizmi | fundamentos | aprovado | 14/14 testes, CCN AST (contar_pares_com_soma=4/6). |
| 2027-01-01 | 01_arrays_e_loops | Exercício 11 — O Tabuleiro de Samarcanda | fundamentos | aprovado | 11/11 testes, CCN AST (soma_diagonais_matriz=3/5). |
| 2027-01-01 | 01_arrays_e_loops | Exercício 12 — Running Sum of 1d Array (LeetCode 1480) | fundamentos | aprovado | 11/11 testes, CCN AST (running_sum=2/4). |
| 2027-01-01 | 01_arrays_e_loops | Exercício 13 — Richest Customer Wealth (LeetCode 1672) | fundamentos | aprovado | 11/11 testes, CCN AST (maximum_wealth=5/7). |
| 2027-01-01 | 01_arrays_e_loops | Exercício 14 — Max Consecutive Ones (LeetCode 485) | fundamentos | aprovado | 12/12 testes, CCN AST (find_max_consecutive_ones=4/6). |
| 2027-01-01 | 01_arrays_e_loops | Exercício 15 — Find Pivot Index (LeetCode 724) | fundamentos | aprovado | 12/12 testes, CCN AST (pivot_index=4/6). |
| 2027-01-01 | 01_arrays_e_loops | Prática 01 — Consolidação de Carrinho de Compras | vida_real | aprovado | 10/10 testes, CCN AST (calcular_total_carrinho=1/5). |
| 2027-01-01 | 01_arrays_e_loops | Prática 02 — Resumo de Transações Financeiras Mensais | vida_real | aprovado | 10/10 testes, CCN AST (resumir_transacoes=3/7). |
| 2027-01-01 | 01_arrays_e_loops | Prática 03 — Métricas de SLA em Lote de Latências | vida_real | aprovado | 11/11 testes, CCN AST (calcular_metricas_sla=2/4). |
| 2027-01-01 | 02_strings | Exercício 01 — Os Sinais do Escriba | fundamentos | aprovado | 12/12 testes, CCN AST (contar_vogais=3/5). |
| 2027-01-01 | 02_strings | Exercício 02 — O Papiro Expandido | fundamentos | aprovado | 11/11 testes, CCN AST (repetir_com_separador=4/6). |
| 2027-01-01 | 02_strings | Exercício 03 — O Espelho de Damasco | fundamentos | aprovado | 14/14 testes, CCN AST (eh_palindromo_exato=3/5). |
| 2027-01-01 | 02_strings | Exercício 04 — O Selo Oculto no Pergaminho | fundamentos | aprovado | 13/13 testes, CCN AST (extrair_entre_marcadores=4/6). |
| 2027-01-01 | 02_strings | Exercício 05 — O Contador de Versos | fundamentos | aprovado | 12/12 testes, CCN AST (contar_palavras=4/6). |
| 2027-01-01 | 02_strings | Exercício 06 — A Compressão dos Escribas | fundamentos | aprovado | 11/11 testes, CCN AST (compactar_duplicados_consecutivos=4/6). |
| 2027-01-01 | 02_strings | Exercício 07 — A Raiz das Tribos | fundamentos | aprovado | 13/13 testes, CCN AST (prefixo_comum_duas_palavras=4/6). |
| 2027-01-01 | 02_strings | Exercício 08 — O Inventário de Letras | fundamentos | aprovado | 12/12 testes, CCN AST (sao_anagramas_minusculos=5/7). |
| 2027-01-01 | 02_strings | Exercício 09 — O Pergaminho Aparado | fundamentos | aprovado | 12/12 testes, CCN AST (aparar_e_normalizar_espacos=5/7). |
| 2027-01-01 | 02_strings | Exercício 10 — Reverse String (LeetCode 344) | fundamentos | aprovado | 11/11 testes, CCN AST (reverse_string=2/4). |
| 2027-01-01 | 02_strings | Exercício 11 — Find the Index of the First Occurrence in a String (LeetCode 28) | fundamentos | aprovado | 14/14 testes, CCN AST (str_str=7/9). |
| 2027-01-01 | 02_strings | Exercício 12 — Longest Common Prefix (LeetCode 14) | fundamentos | aprovado | 12/12 testes, CCN AST (longest_common_prefix=6/8). |
| 2027-01-01 | 02_strings | Exercício 13 — Valid Palindrome (LeetCode 125) | fundamentos | aprovado | 13/13 testes, CCN AST (is_palindrome=5/7). |
| 2027-01-01 | 02_strings | Prática 01 — Gerador de Slug de URL | vida_real | aprovado | 11/11 testes, CCN AST (gerar_slug_url=2/4). |
| 2027-01-01 | 02_strings | Prática 02 — Parser de Linha de Log Estruturado | vida_real | aprovado | 12/12 testes, CCN AST (parsear_linha_log=6/8). |
| 2027-01-01 | 02_strings | Prática 03 — Mascaramento de Dados Sensíveis em Logs | vida_real | aprovado | 11/11 testes, CCN AST (mascarar_dados_sensiveis=1/3). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 01 — O Registro dos Selos Reais | fundamentos | aprovado | 11/11 testes, CCN AST (contar_selos_autorizados=6/7). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 02 — Boss LeetCode 217: Contains Duplicate | fundamentos | aprovado | 12/12 testes, CCN AST (contem_duplicado=3/5). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 03 — Interseção das Caravanas | fundamentos | aprovado | 11/11 testes, CCN AST (intersecao_unica=6/7). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 04 — O Inventário das Especiarias | fundamentos | aprovado | 10/10 testes, CCN AST (palavra_mais_frequente=5/7). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 05 — Boss LeetCode 242: Valid Anagram | fundamentos | aprovado | 11/11 testes, CCN AST (eh_anagrama=6/7). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 06 — O Primeiro Mensageiro Solitário | fundamentos | aprovado | 10/10 testes, CCN AST (primeiro_indice_unico=4/6). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 07 — Pares de Pesos na Balança | fundamentos | aprovado | 11/11 testes, CCN AST (existe_par_com_soma=3/5). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 08 — Boss LeetCode 1: Two Sum | fundamentos | aprovado | 11/11 testes, CCN AST (dois_elementos_soma=3/5). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 09 — A Cifra das Duas Estrelas | fundamentos | aprovado | 12/12 testes, CCN AST (sao_isomorficas=7/9). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 10 — Agrupamento por Assinatura de Dígitos | fundamentos | aprovado | 9/9 testes, CCN AST (assinatura_digitos=3/7, agrupar_por_assinatura_digitos=3/7). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 11 — Boss LeetCode 49: Group Anagrams | fundamentos | aprovado | 10/10 testes, CCN AST (chave_anagrama=3/7, agrupar_anagramas=3/7). |
| 2027-01-01 | 03_hashmap_e_hashset | Exercício 12 — Boss LeetCode 560: Subarray Sum Equals K | fundamentos | aprovado | 12/12 testes, CCN AST (contar_subarrays_soma_k=3/6). |
| 2027-01-01 | 03_hashmap_e_hashset | Prática 01 — Faturamento por Categoria de Pedidos (Vida Real) | vida_real | aprovado | 9/9 testes, CCN AST (resumir_faturamento_pago=3/6). |
| 2027-01-01 | 03_hashmap_e_hashset | Prática 02 — Reconciliação de Pagamentos por Idempotency-Key (Vida Real) | vida_real | aprovado | 9/9 testes, CCN AST (reconciliar_transacoes=7/9). |
| 2027-01-01 | 03_hashmap_e_hashset | Prática 03 — Índice Invertido de Busca por Tags (Vida Real) | vida_real | aprovado | 9/9 testes, CCN AST (construir_indice=3/9, buscar_documentos_por_tags=7/9). |
| 2027-01-01 | 04_dois_ponteiros | Exercício 01 — O Espelho do Palácio | fundamentos | aprovado | 12/12 testes, CCN AST (eh_alfanumerico=6/9, para_minuscula=3/9, eh_palindromo_alfanumerico=7/9). |
| 2027-01-01 | 04_dois_ponteiros | Exercício 02 — Quadrados em Ordem Crescente | fundamentos | aprovado | 11/11 testes, CCN AST (quadrados_ordenados=3/5). |
| 2027-01-01 | 04_dois_ponteiros | Exercício 03 — Compactação do Manuscrito | fundamentos | aprovado | 10/10 testes, CCN AST (remover_ocorrencias_in_place=3/5). |
| 2027-01-01 | 04_dois_ponteiros | Exercício 04 — Boss LeetCode 283: Move Zeroes | fundamentos | aprovado | 10/10 testes, CCN AST (mover_zeros=4/6). |
| 2027-01-01 | 04_dois_ponteiros | Exercício 05 — Fusão de Dois Pergaminhos Ordenados | fundamentos | aprovado | 10/10 testes, CCN AST (mesclar_ordenados=6/7). |
| 2027-01-01 | 04_dois_ponteiros | Exercício 06 — Deduplicação em Fluxo Ordenado | fundamentos | aprovado | 10/10 testes, CCN AST (remover_duplicados_ordenado=4/6). |
| 2027-01-01 | 04_dois_ponteiros | Exercício 07 — Boss LeetCode 167: Two Sum II - Input Array Is Sorted | fundamentos | aprovado | 11/11 testes, CCN AST (dois_elementos_ordenado=4/6). |
| 2027-01-01 | 04_dois_ponteiros | Exercício 08 — Pares Únicos com Soma Alvo | fundamentos | aprovado | 10/10 testes, CCN AST (pares_unicos_soma=8/10). |
| 2027-01-01 | 04_dois_ponteiros | Exercício 09 — Boss LeetCode 11: Container With Most Water | fundamentos | aprovado | 12/12 testes, CCN AST (maior_area_reservatorio=4/7). |
| 2027-01-01 | 04_dois_ponteiros | Exercício 10 — Boss LeetCode 15: 3Sum | fundamentos | aprovado | 11/11 testes, CCN AST (buscar_pares_para_fixo=8/10, tres_somas_zero=6/10). |
| 2027-01-01 | 04_dois_ponteiros | Prática 01 — Fusão Estável de Logs Ordenados por Timestamp (Vida Real) | vida_real | aprovado | 9/9 testes, CCN AST (mesclar_logs_ordenados=1/5). |
| 2027-01-01 | 04_dois_ponteiros | Prática 02 — Compactação e Deduplicação de Fluxo ETL (Vida Real) | vida_real | aprovado | 9/9 testes, CCN AST (limpar_e_deduplicar_lote=1/5). |
| 2027-01-01 | 04_dois_ponteiros | Prática 03 — Emparelhamento de Ofertas em Livro de Ordens (Vida Real) | vida_real | aprovado | 10/10 testes, CCN AST (melhor_par_no_orcamento=8/9). |
| 2027-01-01 | 05_janela_deslizante | Exercício 01 — Maior Soma em Janela Fixa | fundamentos | aprovado | 12/12 testes, CCN AST (maior_soma_janela_fixa=6/6). |
| 2027-01-01 | 05_janela_deslizante | Exercício 02 — Janelas Fixas com Média Acima do Limiar | fundamentos | aprovado | 11/11 testes, CCN AST (contar_janelas_acima_do_limiar=7/7). |
| 2027-01-01 | 05_janela_deslizante | Exercício 03 — Maior Subarray com Soma Dentro do Orçamento | fundamentos | aprovado | 12/12 testes, CCN AST (maior_subarray_com_soma_ate=6/7). |
| 2027-01-01 | 05_janela_deslizante | Exercício 04 — Best Time to Buy and Sell Stock (LeetCode 121) | fundamentos | aprovado | 11/11 testes, CCN AST (melhor_lucro_acao=5/6). |
| 2027-01-01 | 05_janela_deslizante | Exercício 05 — Minimum Size Subarray Sum (LeetCode 209) | fundamentos | aprovado | 12/12 testes, CCN AST (menor_subarray_com_soma_alvo=7/8). |
| 2027-01-01 | 05_janela_deslizante | Exercício 06 — Maior Substring com no Máximo K Caracteres Distintos | fundamentos | aprovado | 11/11 testes, CCN AST (maior_substring_com_k_distintos=8/9). |
| 2027-01-01 | 05_janela_deslizante | Exercício 07 — Longest Substring Without Repeating Characters (LeetCode 3) | fundamentos | aprovado | 11/11 testes, CCN AST (maior_substring_sem_repeticao=4/6). |
| 2027-01-01 | 05_janela_deslizante | Exercício 08 — Longest Repeating Character Replacement (LeetCode 424) | fundamentos | aprovado | 11/11 testes, CCN AST (maior_substring_apos_substituicoes=6/7). |
| 2027-01-01 | 05_janela_deslizante | Exercício 09 — Índices de Todos os Anagramas em uma String | fundamentos | aprovado | 11/11 testes, CCN AST (encontrar_anagramas=9/10). |
| 2027-01-01 | 05_janela_deslizante | Prática 01 — Média Móvel de Séries Temporais | vida_real | aprovado | 10/10 testes, CCN AST (calcular_media_movel=4/5). |
| 2027-01-01 | 05_janela_deslizante | Prática 02 — Rate Limiter de Janela Deslizante por Usuário | vida_real | aprovado | 9/9 testes, CCN AST (filtrar_requisicoes_permitidas=6/7). |
| 2027-01-01 | 05_janela_deslizante | Prática 03 — Pico de Erros em Stream de Eventos com Timestamp | vida_real | aprovado | 10/10 testes, CCN AST (maior_pico_de_erros=6/7). |
| 2027-01-01 | 06_pilha_e_fila | Exercício 01 — Simulador de Tecla Backspace | fundamentos | aprovado | 10/10 testes, CCN AST (aplicar_backspaces=4/5). |
| 2027-01-01 | 06_pilha_e_fila | Exercício 02 — Remover Duplicatas Adjacentes em Cascata | fundamentos | aprovado | 10/10 testes, CCN AST (remover_duplicatas_adjacentes=4/5). |
| 2027-01-01 | 06_pilha_e_fila | Exercício 03 — Valid Parentheses (LeetCode 20) | fundamentos | aprovado | 12/12 testes, CCN AST (parenteses_validos=5/7). |
| 2027-01-01 | 06_pilha_e_fila | Exercício 04 — Normalizar Caminho de Diretório Unix | fundamentos | aprovado | 11/11 testes, CCN AST (normalizar_caminho=9/9). |
| 2027-01-01 | 06_pilha_e_fila | Exercício 05 — Evaluate Reverse Polish Notation (LeetCode 150) | fundamentos | aprovado | 11/11 testes, CCN AST (avaliar_rpn=5/7). |
| 2027-01-01 | 06_pilha_e_fila | Exercício 06 — Min Stack (LeetCode 155) | fundamentos | aprovado | 15/15 testes, CCN AST (push=3/5, pop=3/5, top=2/5, get_min=2/5). |
| 2027-01-01 | 06_pilha_e_fila | Exercício 07 — Próximo Elemento Maior à Direita | fundamentos | aprovado | 10/10 testes, CCN AST (proximo_maior_a_direita=4/5). |
| 2027-01-01 | 06_pilha_e_fila | Exercício 08 — Daily Temperatures (LeetCode 739) | fundamentos | aprovado | 10/10 testes, CCN AST (temperaturas_diarias=4/5). |
| 2027-01-01 | 06_pilha_e_fila | Exercício 09 — Contador de Requisições Recentes com Fila FIFO | fundamentos | aprovado | 10/10 testes, CCN AST (contar_requisicoes_recentes=5/6). |
| 2027-01-01 | 06_pilha_e_fila | Exercício 10 — Fila Implementada com Duas Pilhas | fundamentos | aprovado | 12/12 testes, CCN AST (enfileirar=1/5, desenfileirar=2/5, frente=2/5, vazia=2/5, transferir_se_necessario=3/5). |
| 2027-01-01 | 06_pilha_e_fila | Prática 01 — Histórico de Undo e Redo de Editor | vida_real | aprovado | 10/10 testes, CCN AST (processar_historico_editor=5/7). |
| 2027-01-01 | 06_pilha_e_fila | Prática 02 — Validador de Tags XML/HTML Simplificado | vida_real | aprovado | 11/11 testes, CCN AST (validar_tags_aninhadas=6/7). |
| 2027-01-01 | 06_pilha_e_fila | Prática 03 — Agendador de Jobs por Prioridade com Desempate FIFO | vida_real | aprovado | 9/9 testes, CCN AST (ordenar_execucao_jobs=3/5). |
| 2027-01-01 | 07_busca_binaria | Exercício 01 — O Catálogo do Bibliotecário | fundamentos | aprovado | 12/12 testes, CCN AST (buscar_codigo=4/6). |
| 2027-01-01 | 07_busca_binaria | Exercício 02 — Binary Search (LeetCode 704) | fundamentos | aprovado | 11/11 testes, CCN AST (buscar_binaria=4/6). |
| 2027-01-01 | 07_busca_binaria | Exercício 03 — O Primeiro Degrau Permitido | fundamentos | aprovado | 12/12 testes, CCN AST (encontrar_primeiro_maior_ou_igual=3/5). |
| 2027-01-01 | 07_busca_binaria | Exercício 04 — Search Insert Position (LeetCode 35) | fundamentos | aprovado | 11/11 testes, CCN AST (posicao_de_insercao=3/5). |
| 2027-01-01 | 07_busca_binaria | Exercício 05 — Contagem na Caravana Ordenada | fundamentos | aprovado | 12/12 testes, CCN AST (buscar_limite_esquerdo=3/5, buscar_limite_direito=3/5, contar_ocorrencias=1/5). |
| 2027-01-01 | 07_busca_binaria | Exercício 06 — Find First and Last Position of Element in Sorted Array (LeetCode 34) | fundamentos | aprovado | 11/11 testes, CCN AST (buscar_limite_esquerdo=3/5, buscar_limite_direito=3/5, intervalo_ocorrencias=3/5). |
| 2027-01-01 | 07_busca_binaria | Exercício 07 — O Mapa das Prateleiras | fundamentos | aprovado | 12/12 testes, CCN AST (buscar_em_matriz=6/7). |
| 2027-01-01 | 07_busca_binaria | Exercício 08 — O Relógio Deslocado | fundamentos | aprovado | 10/10 testes, CCN AST (encontrar_minimo_rotacionado=4/6). |
| 2027-01-01 | 07_busca_binaria | Exercício 09 — Search in Rotated Sorted Array (LeetCode 33) | fundamentos | aprovado | 12/12 testes, CCN AST (esta_no_intervalo=2/8, buscar_em_rotacionado=6/8). |
| 2027-01-01 | 07_busca_binaria | Exercício 10 — Koko Eating Bananas (LeetCode 875) | fundamentos | aprovado | 11/11 testes, CCN AST (horas_necessarias=2/8, velocidade_minima_koko=6/8). |
| 2027-01-01 | 07_busca_binaria | Prática 01 — Tabela Progressiva de Frete por Faixa de Peso | vida_real | aprovado | 11/11 testes, CCN AST (calcular_tarifa_frete=3/5). |
| 2027-01-01 | 07_busca_binaria | Prática 02 — Git Bisect Automatizado de Regressão | vida_real | aprovado | 10/10 testes, CCN AST (encontrar_primeiro_commit_quebrado=2/4). |
| 2027-01-01 | 07_busca_binaria | Prática 03 — Janela de Eventos em Log Ordenado por Timestamp | vida_real | aprovado | 9/9 testes, CCN AST (filtrar_eventos_por_janela=4/6). |
| 2027-01-01 | 08_recursao_e_backtracking | Exercício 01 — A Soma dos Degraus Recursivos | fundamentos | aprovado | 10/10 testes, CCN AST (somar_digitos_recursivo=3/5). |
| 2027-01-01 | 08_recursao_e_backtracking | Exercício 02 — Fibonacci Number (LeetCode 509) | fundamentos | aprovado | 10/10 testes, CCN AST (fibonacci_memo=3/5, fibonacci=2/5). |
| 2027-01-01 | 08_recursao_e_backtracking | Exercício 03 — Potência por Divisão e Conquista | fundamentos | aprovado | 11/11 testes, CCN AST (potencia_rapida=3/5). |
| 2027-01-01 | 08_recursao_e_backtracking | Exercício 04 — Subconjuntos com Soma Alvo | fundamentos | aprovado | 10/10 testes, CCN AST (contar_recursivo=3/5, contar_subconjuntos_com_soma=1/5). |
| 2027-01-01 | 08_recursao_e_backtracking | Exercício 05 — Subsets (LeetCode 78) | fundamentos | aprovado | 10/10 testes, CCN AST (explorar_subconjuntos=2/4, gerar_subconjuntos=1/4). |
| 2027-01-01 | 08_recursao_e_backtracking | Exercício 06 — Combinações de K Elementos | fundamentos | aprovado | 10/10 testes, CCN AST (explorar_combinacoes=3/5, gerar_combinacoes=3/5). |
| 2027-01-01 | 08_recursao_e_backtracking | Exercício 07 — Permutations (LeetCode 46) | fundamentos | aprovado | 10/10 testes, CCN AST (explorar_permutacoes=4/6, gerar_permutacoes=1/6). |
| 2027-01-01 | 08_recursao_e_backtracking | Exercício 08 — Permutações Únicas com Duplicados | fundamentos | aprovado | 10/10 testes, CCN AST (eh_duplicado_no_nivel=3/7, explorar_permutacoes_unicas=5/7, gerar_permutacoes_unicas=1/7). |
| 2027-01-01 | 08_recursao_e_backtracking | Exercício 09 — Combination Sum (LeetCode 39) | fundamentos | aprovado | 11/11 testes, CCN AST (explorar_soma=4/6, combinacoes_soma=3/6). |
| 2027-01-01 | 08_recursao_e_backtracking | Prática 01 — Roteamento de Entregas com std::next_permutation | vida_real | aprovado | 9/9 testes, CCN AST (calcular_custo_rota=2/7, menor_rota_entregas=4/7). |
| 2027-01-01 | 08_recursao_e_backtracking | Prática 02 — Gerador de Variantes de Catálogo de Produtos | vida_real | aprovado | 9/9 testes, CCN AST (expandir_camada=4/6, gerar_variantes_produto=4/6). |
| 2027-01-01 | 08_recursao_e_backtracking | Prática 03 — Soma de Árvore de Diretórios Profunda com Pilha Explícita | vida_real | aprovado | 9/9 testes, CCN AST (somar_tamanhos_diretorio=6/8). |
| 2027-01-01 | 09_lista_encadeada | Exercício 01 — Busca Linear na Corrente | fundamentos | aprovado | 9/9 testes, CCN AST (buscar_primeiro_indice=3/5). |
| 2027-01-01 | 09_lista_encadeada | Exercício 02 — Remoção Segura com Nó Sentinela | fundamentos | aprovado | 9/9 testes, CCN AST (remover_ocorrencias=3/5). |
| 2027-01-01 | 09_lista_encadeada | Exercício 03 — Reverse Linked List (LeetCode 206) | fundamentos | aprovado | 9/9 testes, CCN AST (inverter_lista=2/4). |
| 2027-01-01 | 09_lista_encadeada | Exercício 04 — Inserção Ordenada na Corrente | fundamentos | aprovado | 9/9 testes, CCN AST (inserir_ordenado=4/6). |
| 2027-01-01 | 09_lista_encadeada | Exercício 05 — Merge Two Sorted Lists (LeetCode 21) | fundamentos | aprovado | 9/9 testes, CCN AST (mesclar_listas_ordenadas=5/7). |
| 2027-01-01 | 09_lista_encadeada | Exercício 06 — O Elo Central da Corrente | fundamentos | aprovado | 9/9 testes, CCN AST (encontrar_meio=3/5). |
| 2027-01-01 | 09_lista_encadeada | Exercício 07 — Linked List Cycle (LeetCode 141) | fundamentos | aprovado | 9/9 testes, CCN AST (possui_ciclo=4/6). |
| 2027-01-01 | 09_lista_encadeada | Exercício 08 — K-ésimo Elo a Partir do Fim | fundamentos | aprovado | 9/9 testes, CCN AST (obter_kesimo_do_fim=6/8). |
| 2027-01-01 | 09_lista_encadeada | Exercício 09 — Remove Nth Node From End of List (LeetCode 19) | fundamentos | aprovado | 9/9 testes, CCN AST (remover_enesimo_do_fim=6/8). |
| 2027-01-01 | 09_lista_encadeada | Prática 01 — Cache LRU em O(1) com std::list e splice | vida_real | aprovado | 9/9 testes, CCN AST (obter=2/6, inserir=4/6). |
| 2027-01-01 | 09_lista_encadeada | Prática 02 — Playlist Circular com Navegação Bidirecional | vida_real | aprovado | 12/12 testes, CCN AST (adicionar=2/5, atual=2/5, avancar=3/5, voltar=3/5, remover_atual=4/5). |
| 2027-01-01 | 09_lista_encadeada | Prática 03 — Fila de Impressão com Promoção e Cancelamento em O(1) | vida_real | aprovado | 11/11 testes, CCN AST (enfileirar=2/4, promover=2/4, cancelar=2/4, consumir=2/4). |
| 2027-01-01 | 10_arvores | Exercício 01 — Percursos DFS (Pré-ordem, Em-ordem e Pós-ordem) | fundamentos | aprovado | 11/11 testes, CCN AST (percurso_pre_ordem=1/4, percurso_em_ordem=1/4, percurso_pos_ordem=1/4). |
| 2027-01-01 | 10_arvores | Exercício 02 — Soma das Folhas da Floresta | fundamentos | aprovado | 9/9 testes, CCN AST (somar_folhas=4/6). |
| 2027-01-01 | 10_arvores | Exercício 03 — Maximum Depth of Binary Tree (LeetCode 104) | fundamentos | aprovado | 9/9 testes, CCN AST (profundidade_maxima=2/4). |
| 2027-01-01 | 10_arvores | Exercício 04 — Árvores Iguais e Espelho Simétrico | fundamentos | aprovado | 10/10 testes, CCN AST (arvores_iguais=5/7, arvore_simetrica=2/7). |
| 2027-01-01 | 10_arvores | Exercício 05 — Invert Binary Tree (LeetCode 226) | fundamentos | aprovado | 9/9 testes, CCN AST (inverter_arvore=2/4). |
| 2027-01-01 | 10_arvores | Exercício 06 — Binary Tree Level Order Traversal (LeetCode 102) | fundamentos | aprovado | 8/8 testes, CCN AST (percorrer_por_niveis=6/8). |
| 2027-01-01 | 10_arvores | Exercício 07 — Busca em Árvore Binária de Busca (BST) | fundamentos | aprovado | 9/9 testes, CCN AST (buscar_em_bst=4/6). |
| 2027-01-01 | 10_arvores | Exercício 08 — Validate Binary Search Tree (LeetCode 98) | fundamentos | aprovado | 11/11 testes, CCN AST (validar_bst=1/7, validar_intervalo=5/7). |
| 2027-01-01 | 10_arvores | Exercício 09 — Diâmetro da Árvore e Menor Ancestral Comum (LCA) | fundamentos | aprovado | 9/9 testes, CCN AST (diametro_arvore=1/9, menor_ancestral_comum=7/9). |
| 2027-01-01 | 10_arvores | Prática 01 — Menu Hierárquico Ordenado a partir de Registros Planos | vida_real | aprovado | 8/8 testes, CCN AST (construir_caminhos_menu=2/6, coletar_caminhos=4/6). |
| 2027-01-01 | 10_arvores | Prática 02 — Motor de Regras de Feature Flags (Árvore de Expressões) | vida_real | aprovado | 10/10 testes, CCN AST (avaliar_regra=8/10). |
| 2027-01-01 | 10_arvores | Prática 03 — Auditoria de Diretórios e Top-K Maiores Arquivos | vida_real | aprovado | 9/9 testes, CCN AST (tamanho_total_arvore=4/7, maiores_arquivos=4/7). |
| 2027-01-01 | 11_grafos | Exercício 01 — Lista de Adjacência e Graus dos Vértices | fundamentos | aprovado | 9/9 testes, CCN AST (construir_lista_adjacencia=5/7, contar_graus=3/7). |
| 2027-01-01 | 11_grafos | Exercício 02 — Existência de Caminho e Componentes Conexos | fundamentos | aprovado | 9/9 testes, CCN AST (existe_caminho=6/8, contar_componentes=4/8). |
| 2027-01-01 | 11_grafos | Exercício 03 — Number of Islands (LeetCode 200) | fundamentos | aprovado | 9/9 testes, CCN AST (contar_ilhas=6/8, marcar_ilha=4/8). |
| 2027-01-01 | 11_grafos | Exercício 04 — Menor Caminho em Grafo Não-Ponderado | fundamentos | aprovado | 9/9 testes, CCN AST (menor_distancia_bfs=10/12). |
| 2027-01-01 | 11_grafos | Exercício 05 — Rotting Oranges (LeetCode 994) | fundamentos | aprovado | 9/9 testes, CCN AST (minutos_para_apodrecer=10/12, expandir_camada=4/12). |
| 2027-01-01 | 11_grafos | Exercício 06 — Clone Graph (LeetCode 133) | fundamentos | aprovado | 9/9 testes, CCN AST (clonar_grafo=5/7). |
| 2027-01-01 | 11_grafos | Exercício 07 — Ordenação Topológica de Tarefas (Algoritmo de Kahn) | fundamentos | aprovado | 9/9 testes, CCN AST (ordenacao_topologica=9/10). |
| 2027-01-01 | 11_grafos | Exercício 08 — Course Schedule (LeetCode 207) | fundamentos | aprovado | 9/9 testes, CCN AST (pode_concluir_cursos=8/10). |
| 2027-01-01 | 11_grafos | Exercício 09 — Verificação de Grafo Bipartido | fundamentos | aprovado | 9/9 testes, CCN AST (e_bipartido=6/8, colorir_componente=5/8). |
| 2027-01-01 | 11_grafos | Prática 01 — Resolvedor de Build System com Ordem Determinística | vida_real | aprovado | 8/8 testes, CCN AST (ordenar_build=9/10). |
| 2027-01-01 | 11_grafos | Prática 02 — Roteador de Menor Latência entre Microserviços (Dijkstra) | vida_real | aprovado | 8/8 testes, CCN AST (menor_latencia=10/12). |
| 2027-01-01 | 11_grafos | Prática 03 — Análise de Raio de Impacto em Cascata | vida_real | aprovado | 8/8 testes, CCN AST (servicos_impactados=8/10). |
