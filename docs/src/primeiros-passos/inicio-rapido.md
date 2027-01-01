# Início rápido

O onboarding do Beremiz acontece direto na primeira conversa com o seu agente de código — sem formulários nem arquivos de configuração manuais.

## 1. Inicie a conversa

1. Abra a pasta criada no seu editor.
2. Abra seu agente de código (OpenCode, Antigravity, Claude Code, Codex ou Cursor).
3. Envie **"oi"** ou acione a skill **`continuar`**.

O agente lê `.beremiz/estado.json`, detecta `trilha_ativa: null` e pergunta qual linguagem você quer estudar:

- **Tier 1 (packs oficiais):** `python`, `cpp`, `java`, `typescript`, `javascript`.
- **Tier 2 (modo universal):** qualquer outra linguagem instalada no PC (`go`, `rust`, `csharp`, `ruby`, `lua`, `awk`, `zig`...).

## 2. O que o Beremiz prepara automaticamente

Assim que você informa a linguagem, o agente executa o fluxo determinístico:

1. Roda `doctor --lang <id>` para confirmar o runtime/compilador.
2. Roda `init --lang <id>` para materializar `trilhas/<id>/` com SDK e template oficiais.
3. Orienta a criação da branch do módulo (`trilha/<id>/modulo-01-arrays-e-loops`).
4. Gera a teoria do Módulo 1 em `trilhas/<id>/teoria/01_arrays_e_loops.md`, abrindo com o enigma do módulo.
5. Cria o primeiro exercício em dois arquivos separados:
   - **Solução limpa** em `trilhas/<id>/exercicios/01_arrays_e_loops/...` (enunciado + assinatura + `TODO`).
   - **Testes paralelos** em `trilhas/<id>/testes/01_arrays_e_loops/...` (ou `src/test/java/` em Java).

## 3. Resolva e valide seu primeiro exercício

Implemente a função pendente no arquivo indicado e rode a validação direto no terminal:

```bash
# Com instalação global (npm install -g @diasgarcia/beremiz)
beremiz run

# Ou via launchers locais
.\scripts\beremiz.ps1 run     # Windows
./scripts/beremiz.sh run      # Linux / macOS
```

Saída unificada produzida pelo `beremiz-engine`:

```text
  Tipo    Status  Caso / Metodo                Obtido    Esperado  Detalhe
  ------  ------  -------------------------  --------  ----------  --------
  TESTE   PASS    array comum                      15          15  -
  TESTE   PASS    array vazio                       0           0  -
  TESTE   PASS    valores negativos                -9          -9  -
  ------  ------  -------------------------  --------  ----------  --------
  RESUMO  PASS    total                           3/3         3/3  todos passaram
  CCN     OK      somar                             2        <= 3  moderada (ast)
  ESCALA  INFO    crescimento                    O(n)           -  n=2000 (151.9us) -> n=20000 (1.64ms) | 10.8x em 10.0x | ~1.03 (nao bloqueante)
```

- <span class="beremiz-pill beremiz-pill-ok">RESUMO PASS</span> confirma que todos os testes passaram e o programa encerrou normalmente.
- <span class="beremiz-pill beremiz-pill-accent">CCN ALERTA</span> e <span class="beremiz-pill beremiz-pill-info">ESCALA INFO</span> **nunca reprovam** o exercício automaticamente — servem como insumo para sua revisão.

## 4. Revise e avance no seu ritmo

Quando os testes passarem, chame o agente com **`revisar`** (ou diga "terminei, pode revisar").

1. O agente roda o `verificador` e o `revisor`.
2. Mostra acertos, análise de complexidade, idioma da linguagem e pontos opcionais de melhoria.
3. **Pergunta se você quer refinar o código ou avançar** — o próximo exercício só é criado quando você pedir **`proximo`**.

---

## Próximos passos

- Quer ver como fica um repositório após concluir os 11 módulos? Veja os [Exemplos reais (`exemplo-py` e `exemplo-cpp`)](exemplo-real.md).
- Quer dominar o fluxo completo de estudos? Leia [Ciclo de estudo e revisões](../guias/ciclo-de-estudo.md).
- Quer consultar todos os subcomandos do terminal? Abra [Comandos da CLI](../referencia/cli.md).
