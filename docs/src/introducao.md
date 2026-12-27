<div class="beremiz-hero">
  <img src="images/beremiz.png" alt="beremiz" />
  <h1>beremiz</h1>
</div>

> *"O problema parece um labirinto apenas até encontrarmos o fio lógico que o desfaz em peças simples."*

**beremiz** é uma plataforma de mentoria progressiva de algoritmos e estruturas de dados guiada por agentes de IA, inspirada em *O Homem que Calculava* (Malba Tahan).

O objetivo é desenvolver raciocínio algorítmico real — desmontando cada conceito em peças atômicas e casos extremos — até você resolver problemas reais do **LeetCode** com clareza, na linguagem que escolher, dentro do seu próprio editor.

## O que torna o beremiz diferente

<div class="beremiz-grid">
  <div class="beremiz-card">
    <h3>Agnóstico de linguagem</h3>
    <p>Escolha logo no início entre o Top 5 de entrevistas (Python, C++, Java, TypeScript, JavaScript) ou qualquer outra linguagem instalada no seu PC.</p>
  </div>
  <div class="beremiz-card">
    <h3>Sem número fixo de exercícios</h3>
    <p>Cada módulo segue uma matriz de competências e casos extremos. Se o conceito exige 6 ou 30 exercícios, a trilha se adapta ao seu ritmo.</p>
  </div>
  <div class="beremiz-card">
    <h3>Do fundamento ao LeetCode e à Vida Real</h3>
    <p>Domine o algoritmo sem atalhos, vença os Bosses reais do LeetCode e pratique cenários do dia a dia liberando a biblioteca padrão.</p>
  </div>
  <div class="beremiz-card">
    <h3>Motor determinístico em Rust</h3>
    <p>Testes via protocolo universal, CCN por AST (<code>tree-sitter</code>) ou heurística, lint pedagógico e observação empírica de Big-O sem bloquear.</p>
  </div>
</div>

## Regra de ouro

O agente **nunca implementa a função pendente do aluno**. Ele gera o enunciado e a assinatura no arquivo de solução, cria os casos de teste na pasta paralela `testes/` (`src/test/java/` em Java), orienta seu raciocínio com dicas progressivas (níveis 1 a 5) ou prova de mesa guiada, valida seus testes de forma objetiva e revisa legibilidade, idioma da linguagem e complexidade.

## Exemplo real de workspace

Quer ver um repositório de estudos real criado com o Beremiz antes de começar? Explore a branch **[`exemplo-py`](https://github.com/diasgarcia/beremiz/tree/exemplo-py)** no GitHub — uma trilha real em Python com 12 exercícios resolvidos do Módulo 1 (incluindo os Bosses LeetCode `#485`, `#1480` e `#724`), testes separados em `trilhas/python/testes/`, teoria gerada, armadilhas registradas e `PROGRESSO.md` sincronizado.

## Próximo passo

Siga para [Instalação](primeiros-passos/instalacao.md) para criar seu workspace em menos de um minuto.
