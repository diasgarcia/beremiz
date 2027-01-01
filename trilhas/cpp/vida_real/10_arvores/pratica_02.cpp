/*
Prática 02 — Motor de Regras de Feature Flags (Árvore de Expressões)

Enunciado:
Plataformas de feature flags representam regras de segmentação como uma árvore
de sintaxe abstrata (AST) composta por nós:
- TipoRegra::Igual: folha que verifica se contexto[campo] == valor (falso se
  o campo não existir no contexto).
- TipoRegra::Not: nega o resultado do primeiro filho (falso se não houver filho).
- TipoRegra::And: verdadeiro se todos os filhos forem verdadeiros (verdadeiro
  para lista de filhos vazia, elemento neutro).
- TipoRegra::Or: verdadeiro se algum filho for verdadeiro (falso para lista de
  filhos vazia, elemento neutro).
Implemente a função avaliar_regra(no, contexto) com curto-circuito.

Exemplos:
    Regra: AND(plano == "pro", NOT(pais == "bloqueado"))
    contexto = {"plano": "pro", "pais": "BR"}        -> true
    contexto = {"plano": "free", "pais": "BR"}       -> false
    contexto = {"plano": "pro", "pais": "bloqueado"} -> false

Restrições:
    Se no == nullptr, retorne false.
    Não modifique a árvore nem o mapa de contexto.
    Modo vida_real: use std::unordered_map, std::all_of e std::any_of da
    biblioteca padrão (<algorithm>).

Complexidade esperada:
    Tempo: O(n) no pior caso (menos com curto-circuito).
    Espaço extra: O(h) na pilha de recursão.
*/

#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

enum class TipoRegra {
    Igual,
    Not,
    And,
    Or
};

struct RegraNo {
    TipoRegra tipo;
    std::string campo;
    std::string valor;
    std::vector<const RegraNo*> filhos;
};

using ContextoUsuario = std::unordered_map<std::string, std::string>;

bool avaliar_regra(const RegraNo* no, const ContextoUsuario& contexto) {
    if (no == nullptr) {
        return false;
    }

    switch (no->tipo) {
        case TipoRegra::Igual: {
            const auto it = contexto.find(no->campo);
            return it != contexto.end() && it->second == no->valor;
        }
        case TipoRegra::Not:
            return !no->filhos.empty() && !avaliar_regra(no->filhos[0], contexto);
        case TipoRegra::And:
            return std::all_of(no->filhos.begin(), no->filhos.end(),
                               [&contexto](const RegraNo* f) {
                                   return avaliar_regra(f, contexto);
                               });
        case TipoRegra::Or:
            return std::any_of(no->filhos.begin(), no->filhos.end(),
                               [&contexto](const RegraNo* f) {
                                   return avaliar_regra(f, contexto);
                               });
    }
    return false;
}
