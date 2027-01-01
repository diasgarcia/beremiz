<div class="beremiz-hero">
  <img src="images/beremiz.png" alt="beremiz" />
  <div class="beremiz-hero-text">
    <h1>beremiz</h1>
    <p>Mentoria progressiva de algoritmos e estruturas de dados guiada por agentes de IA — do zero até problemas reais do LeetCode, na linguagem que você escolher.</p>
    <div class="beremiz-badges">
      <span class="beremiz-pill beremiz-pill-accent">Motor Rust + tree-sitter</span>
      <span class="beremiz-pill beremiz-pill-ok">11 módulos · 46 Bosses</span>
      <span class="beremiz-pill beremiz-pill-info">Tier 1 (Top 5) + Tier 2 universal</span>
    </div>
  </div>
</div>

> *"O problema parece um labirinto apenas até encontrarmos o fio lógico que o desfaz em peças simples."*

Inspirado em *O Homem que Calculava* (Malba Tahan), o **beremiz** transforma seu editor em um ambiente de mentoria estruturada. Em vez de entregar código pronto, o agente desmonta cada conceito em micro-competências e casos extremos enquanto o motor determinístico em Rust (`beremiz-engine`) valida testes, Complexidade Ciclomática (CCN), restrições pedagógicas via AST e escala Big-O.

## Por que o beremiz funciona diferente

<div class="beremiz-grid">
  <div class="beremiz-card">
    <h3>Agnóstico de linguagem</h3>
    <p>Comece com um dos 5 packs oficiais (Python, C++, Java, TypeScript, JavaScript) ou com qualquer linguagem instalada no seu PC no modo Tier 2.</p>
  </div>
  <div class="beremiz-card">
    <h3>Competências, não cotas fixas</h3>
    <p>Cada módulo define micro-habilidades e casos extremos obrigatórios. Se o domínio exigir 8 ou 25 exercícios, a trilha se adapta a você.</p>
  </div>
  <div class="beremiz-card">
    <h3>Solução limpa e testes separados</h3>
    <p>Você edita apenas enunciado e função em <code>exercicios/</code>, enquanto os testes rodam a partir de <code>testes/</code> sem ruído nem falsos positivos de lint.</p>
  </div>
  <div class="beremiz-card">
    <h3>Do fundamento ao LeetCode e à Vida Real</h3>
    <p>Domine o algoritmo sem atalhos, vença os Bosses do LeetCode e opcionalmente pratique cenários reais liberando a biblioteca padrão.</p>
  </div>
</div>

## Regra de ouro

<div class="beremiz-callout">
  <strong>O agente nunca implementa a função pendente do aluno.</strong>
  <p>Ele cria o enunciado e a assinatura no arquivo de solução, escreve os casos de teste na pasta paralela <code>testes/</code>, conduz seu raciocínio com dicas progressivas (níveis 1 a 5) ou prova de mesa guiada, valida objetivamente via <code>beremiz-engine</code> e revisa legibilidade, idioma e complexidade.</p>
</div>

## Comece por onde fizer sentido

<div class="beremiz-grid">
  <a class="beremiz-card beremiz-card-link" href="primeiros-passos/instalacao.md">
    <h3>Instalação</h3>
    <p>Crie um workspace limpo via <code>npx @diasgarcia/beremiz@latest</code>, instale a CLI global ou use Fork/Clone sem Node.js.</p>
    <span class="beremiz-card-cta">Ir para Instalação →</span>
  </a>
  <a class="beremiz-card beremiz-card-link" href="primeiros-passos/inicio-rapido.md">
    <h3>Início rápido</h3>
    <p>Abra o editor, diga "oi" ao agente e conclua seu primeiro exercício com validação determinística.</p>
    <span class="beremiz-card-cta">Ir para Início rápido →</span>
  </a>
  <a class="beremiz-card beremiz-card-link" href="primeiros-passos/exemplo-real.md">
    <h3>Exemplos completos (Python e C++20)</h3>
    <p>Explore as branches <code>exemplo-py</code> e <code>exemplo-cpp</code> com os 11 módulos concluídos, 46 Bosses, 22 guias de teoria e testes separados.</p>
    <span class="beremiz-card-cta">Ver exemplos reais →</span>
  </a>
  <a class="beremiz-card beremiz-card-link" href="referencia/cli.md">
    <h3>Comandos da CLI</h3>
    <p>Referência completa de todos os 10 subcomandos, flags globais, códigos de saída e exemplos práticos.</p>
    <span class="beremiz-card-cta">Abrir referência da CLI →</span>
  </a>
</div>
