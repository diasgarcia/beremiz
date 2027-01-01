/*
Prática 01 — Histórico de Undo e Redo de Editor

Enunciado:
Um editor de texto armazena um histórico de versões do documento e processa
uma sequência de comandos representados como strings:
- "escrever:<trecho>": concatena <trecho> ao documento atual, registra o
  estado anterior na pilha de undo e limpa a pilha de redo.
- "undo": restaura o estado imediatamente anterior do documento (movendo o
  estado atual para a pilha de redo). Se não houver nada para desfazer,
  mantém o documento inalterado.
- "redo": reaplica o último estado desfeito (movendo o estado atual de volta
  para a pilha de undo). Se não houver nada para refazer, mantém o documento
  inalterado.
Comandos desconhecidos são ignorados.
Implemente a função processar_historico_editor(comandos), que devolve o texto
final do documento após executar todos os comandos.

Exemplos:
    processar_historico_editor({"escrever:ola", "escrever: mundo", "undo"})
        -> "ola"
    processar_historico_editor({"escrever:ola", "escrever: mundo", "undo",
                                "redo"})
        -> "ola mundo"
    processar_historico_editor({"escrever:a", "escrever:b", "undo",
                                "escrever:c", "redo"})
        -> "ac"
    processar_historico_editor({"undo", "redo"})
        -> ""

Restrições:
    0 <= comandos.size() <= 50_000
    Não modifique o vetor de entrada.
    Modo vida_real: use std::vector<std::string> como pilhas de undo e redo e
    std::string_view (C++20 starts_with) para parsear os comandos de forma
    idiomática.

Complexidade esperada:
    Tempo: O(n * L) no pior caso de cópia de snapshots (ou O(total_caracteres)
    com operações incrementais).
    Espaço extra: O(h * L), onde h é a profundidade do histórico.
*/

#include <string>
#include <string_view>
#include <vector>

namespace {

void aplicar_undo(std::string& atual, std::vector<std::string>& pilha_undo,
                  std::vector<std::string>& pilha_redo) {
    if (pilha_undo.empty()) {
        return;
    }
    pilha_redo.push_back(std::move(atual));
    atual = std::move(pilha_undo.back());
    pilha_undo.pop_back();
}

void aplicar_redo(std::string& atual, std::vector<std::string>& pilha_undo,
                  std::vector<std::string>& pilha_redo) {
    if (pilha_redo.empty()) {
        return;
    }
    pilha_undo.push_back(std::move(atual));
    atual = std::move(pilha_redo.back());
    pilha_redo.pop_back();
}

}  // namespace

std::string processar_historico_editor(const std::vector<std::string>& comandos) {
    constexpr std::string_view prefixo = "escrever:";
    std::string documento;
    std::vector<std::string> pilha_undo;
    std::vector<std::string> pilha_redo;

    for (const std::string& cmd : comandos) {
        const std::string_view view(cmd);
        if (view.starts_with(prefixo)) {
            pilha_undo.push_back(documento);
            documento.append(view.substr(prefixo.size()));
            pilha_redo.clear();
        } else if (view == "undo") {
            aplicar_undo(documento, pilha_undo, pilha_redo);
        } else if (view == "redo") {
            aplicar_redo(documento, pilha_undo, pilha_redo);
        }
    }

    return documento;
}
