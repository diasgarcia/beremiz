/*
Prática 02 — Validador de Tags XML/HTML Simplificado

Enunciado:
Um serviço de templates recebe uma sequência de tokens de marcação já
extraídos de um documento XML/HTML simplificado. Cada token pode ser:
- Tag de abertura: "<nome>" (ex.: "<div>", "<p>")
- Tag de fechamento: "</nome>" (ex.: "</div>", "</p>")
- Tag auto-fechada: "<nome/>" (ex.: "<br/>", "<img/>")
- Texto comum (qualquer string que não comece com '<' nem termine com '>')
Implemente a função validar_tags_aninhadas(tokens), que devolve true se e
somente se todas as tags abertas forem fechadas na ordem correta (LIFO), sem
fechamentos órfãos, sem cruzamento de tags e sem tags pendentes ao final.
Tags malformadas como "<>", "</>", "</>" ou com '<' sem '>' correspondente
devem ser consideradas inválidas (devolvem false). Sequência vazia ou apenas
com textos comuns é válida (true).

Exemplos:
    validar_tags_aninhadas({"<div>", "<p>", "ola", "</p>", "</div>"}) -> true
    validar_tags_aninhadas({"<div>", "<br/>", "</div>"})              -> true
    validar_tags_aninhadas({"<div>", "<p>", "</div>", "</p>"})        -> false
    validar_tags_aninhadas({"</p>"})                                  -> false
    validar_tags_aninhadas({"<div>", "<p>", "</p>"})                  -> false

Restrições:
    0 <= tokens.size() <= 100_000
    Não modifique o vetor de entrada.
    Modo vida_real: use std::stack<std::string> e std::string_view (C++20)
    para validar o aninhamento em O(n).

Complexidade esperada:
    Tempo: O(n), onde n = soma dos tamanhos dos tokens.
    Espaço extra: O(d), onde d é a profundidade máxima de aninhamento.
*/

#include <stack>
#include <string>
#include <string_view>
#include <vector>

namespace {

bool processar_tag(std::string_view tag, std::stack<std::string>& pilha) {
    if (tag.size() < 3 || tag.front() != '<' || tag.back() != '>') {
        return false;
    }

    const std::string_view miolo = tag.substr(1, tag.size() - 2);
    if (miolo.ends_with('/')) {
        return miolo.size() >= 2 && !miolo.starts_with('/');
    }

    if (miolo.starts_with('/')) {
        const std::string_view nome = miolo.substr(1);
        if (nome.empty() || pilha.empty() || pilha.top() != nome) {
            return false;
        }
        pilha.pop();
        return true;
    }

    pilha.emplace(miolo);
    return true;
}

}  // namespace

bool validar_tags_aninhadas(const std::vector<std::string>& tokens) {
    std::stack<std::string> pilha;

    for (const std::string& token : tokens) {
        const std::string_view view(token);
        const bool parece_tag = !view.empty() &&
                                (view.front() == '<' || view.back() == '>');
        if (parece_tag && !processar_tag(view, pilha)) {
            return false;
        }
    }

    return pilha.empty();
}
