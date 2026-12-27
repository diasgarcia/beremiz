# Beremiz — Exemplo Real de Workspace (`python`)

Esta branch (`exemplo-py`) mostra um **workspace real de estudos criado com o [Beremiz](https://github.com/diasgarcia/beremiz)** usando `npx @diasgarcia/beremiz@latest new leetcode-py --agent opencode` e concluído com o agente **OpenCode** na trilha de **Python**.

> Documentação completa: **[beremiz.diasgarcia.com](https://beremiz.diasgarcia.com/)** · Código principal da plataforma: **[branch `main`](https://github.com/diasgarcia/beremiz/tree/main)**

## O que você encontra aqui

- **[PROGRESSO.md](PROGRESSO.md):** visão humana sincronizada automaticamente a partir de [`.beremiz/estado.json`](.beremiz/estado.json) (`9/11` competências e `3/4` Bosses LeetCode concluídos no Módulo 1).
- **[`.beremiz/armadilhas.json`](.beremiz/armadilhas.json):** registro adaptativo de armadilhas encontradas durante a trilha (`indice_vs_valor`, `off_by_one`).
- **[`trilhas/python/teoria/01_arrays_e_loops.md`](trilhas/python/teoria/01_arrays_e_loops.md):** teoria gerada no onboarding com o enigma de abertura do Módulo 1.
- **[`trilhas/python/exercicios/01_arrays_e_loops/`](trilhas/python/exercicios/01_arrays_e_loops/):** 12 arquivos limpos de solução (somente enunciado + função implementada), incluindo 3 Bosses reais do LeetCode:
  - Exercício 09 — **Max Consecutive Ones (LeetCode #485)**
  - Exercício 11 — **Running Sum of 1d Array (LeetCode #1480)**
  - Exercício 12 — **Find Pivot Index (LeetCode #724)**
- **[`trilhas/python/testes/01_arrays_e_loops/`](trilhas/python/testes/01_arrays_e_loops/):** 12 suítes paralelas de testes e medições de escala (`BEREMIZ_EVENT`) pareadas automaticamente pelo `beremiz-engine`.
- **[`opencode.json`](opencode.json):** adaptador fino conectando o agente principal `beremiz` e seus subagentes (`verificador`, `revisor`, `criador-exercicio`, `guardiao-git`).

## Como executar localmente

```bash
git clone --branch exemplo-py --single-branch https://github.com/diasgarcia/beremiz.git exemplo-py
cd exemplo-py

# Windows (PowerShell)
.\scripts\beremiz.ps1 run
.\scripts\beremiz.ps1 run trilhas/python/exercicios/01_arrays_e_loops/exercicio_09.py

# Linux / macOS
./scripts/beremiz.sh run
./scripts/beremiz.sh run trilhas/python/exercicios/01_arrays_e_loops/exercicio_09.py
```

Para começar a **sua própria trilha do zero** em Python, C++, Java, TypeScript, JavaScript ou qualquer outra linguagem:

```bash
npx @diasgarcia/beremiz@latest new meus-estudos
```
