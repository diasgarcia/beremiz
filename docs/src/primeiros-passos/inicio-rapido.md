# Início rápido

O Beremiz não usa wizard interativo no terminal: o próprio agente conduz o onboarding na primeira conversa.

## 1. Inicie a conversa com o agente

1. Abra a pasta do workspace no seu editor.
2. Abra seu agente de código (OpenCode, Antigravity, Claude Code, Codex ou Cursor).
3. Envie **"oi"** ou acione a skill **`continuar`**.

O agente lê `.beremiz/estado.json`, identifica que `trilha_ativa` é `null` e pergunta qual linguagem você quer usar:

- **Tier 1 (packs oficiais):** `python`, `cpp`, `java`, `typescript`, `javascript`.
- **Tier 2 (modo universal):** qualquer outra linguagem instalada no seu PC (ex.: `go`, `rust`, `csharp`, `ruby`, `lua`, `awk`, `zig`).

## 2. Onboarding determinístico

Assim que você escolhe a linguagem, o Beremiz:

1. Executa `doctor --lang <id>` para confirmar que o runtime/compilador está funcionando.
2. Executa `init --lang <id>` para materializar `trilhas/<id>/` com o SDK e template oficiais.
3. Orienta a criação da branch do módulo (`trilha/<id>/modulo-01-arrays-e-loops`).
4. Gera a teoria do Módulo 1 em `trilhas/<id>/teoria/01_arrays_e_loops.md`, abrindo com o enigma do módulo.
5. Cria o primeiro exercício com arquivo de solução limpo (enunciado + assinatura + `TODO`) e arquivo de testes paralelo em `trilhas/<id>/testes/` (ou `src/test/java/` em Java).

> Para ver um exemplo real completo de workspace em andamento (12 exercícios + 3 Bosses LeetCode resolvidos em Python), confira a branch **[`exemplo-py`](https://github.com/diasgarcia/beremiz/tree/exemplo-py)**.

## 3. Ciclo diário de estudo

```text
1. Leia a teoria do módulo em trilhas/<lang>/teoria/
2. Implemente a função pendente no arquivo indicado
3. Teste sozinho no terminal:
   - Com instalação global: beremiz run (ou beremiz run <caminho-do-arquivo>)
   - Sem instalação global: .\scripts\beremiz.ps1 run (Windows) ou ./scripts/beremiz.sh run (Linux/macOS)
4. Se travar, peça "dica" (níveis 1 a 5) ou "simular" (prova de mesa)
5. Quando os testes passarem, acione "revisar"
6. Aprovado -> Beremiz mostra acertos e sugestões de melhoria e pergunta se você quer refinar ou avançar
7. Quando estiver pronto, peça "proximo" -> Beremiz cria exatamente 1 próximo exercício
```

### Atalhos úteis da CLI no dia a dia

Se você instalou globalmente (`npm install -g @diasgarcia/beremiz`), pode rodar direto dentro do workspace:

```bash
beremiz run                                                          # valida o exercício atual
beremiz run trilhas/python/exercicios/01_arrays_e_loops/exercicio_01.py  # revalida um exercício anterior
beremiz status                                                       # checa estado.json, arquivos e branch
beremiz update --dry-run                                             # pré-visualiza atualizações da plataforma
beremiz update                                                       # aplica atualizações preservando trilhas/ e estado
```

*(Sem instalação global, substitua `beremiz` por `.\scripts\beremiz.ps1` no Windows ou `./scripts/beremiz.sh` no Linux/macOS — veja todos os 10 subcomandos em [Motor Rust e Protocolo NDJSON](../referencia/motor-e-protocolo.md).)*

## 4. Saída unificada de validação

Sempre que você valida um exercício, o `beremiz-engine` exibe a tabela unificada:

```text
  Tipo    Status  Caso / Metodo                Obtido    Esperado  Detalhe
  ------  ------  -------------------------  --------  ----------  --------
  TESTE   PASS    array comum                      15          15  -
  TESTE   PASS    array vazio                       0           0  -
  TESTE   PASS    valores negativos                -9          -9  -
  ------  ------  -------------------------  --------  ----------  --------
  RESUMO  PASS    total                           3/3         3/3  todos passaram
  CCN     OK      somar                             2        <= 3  moderada (ast)
  ESCALA  INFO    crescimento                  O(n)           -  n=2000 (151.9us) -> n=20000 (1.64ms) | 10.8x em 10.0x | ~1.03 (nao bloqueante)
```

- `RESUMO PASS` aprova os testes.
- `CCN ALERTA` e `ESCALA INFO` nunca reprovam automaticamente; o revisor cita ambos para você decidir se quer simplificar/otimizar ou seguir em frente.
