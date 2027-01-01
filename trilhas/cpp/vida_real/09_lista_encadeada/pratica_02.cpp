/*
Prática 02 — Playlist Circular com Navegação Bidirecional

Enunciado:
Um reprodutor de áudio mantém uma playlist circular onde o usuário pode
adicionar faixas ao final, consultar a faixa atual, avançar para a próxima
(voltando ao início ao fim da fila), voltar para a anterior (indo para o final
quando estiver na primeira) e remover a faixa atual com segurança. Implemente a
classe PlaylistCircular usando std::list<std::string> e um iterador apontando
para a faixa em reprodução.

Regras:
- adicionar(faixa): insere no final; se a playlist estava vazia, a nova faixa
  passa a ser a atual.
- atual(): retorna o nome da faixa atual ou "" se a playlist estiver vazia.
- avancar(): avança circularmente e retorna a nova faixa atual (ou "" se vazia).
- voltar(): recua circularmente e retorna a nova faixa atual (ou "" se vazia).
- remover_atual(): remove a faixa atual; a próxima faixa assume (ou a primeira,
  se a removida era a última). Retorna a nova faixa atual (ou "" se ficar vazia).

Exemplos:
    PlaylistCircular p;
    p.adicionar("A"); p.adicionar("B"); p.adicionar("C");
    p.atual()          -> "A"
    p.voltar()         -> "C"
    p.avancar()        -> "A"
    p.remover_atual()  -> "B"

Restrições:
    Operações devem ser O(1) usando std::list e seu iterador estável.
    Modo vida_real: use std::list<std::string> da biblioteca padrão.

Complexidade esperada:
    Tempo: O(1) por operação.
    Espaço extra: O(n) para armazenar n faixas.
*/

#include <list>
#include <string>

class PlaylistCircular {
public:
    void adicionar(const std::string& faixa) {
        const bool estava_vazia = faixas_.empty();
        faixas_.push_back(faixa);
        if (estava_vazia) {
            cursor_ = faixas_.begin();
        }
    }

    std::string atual() const {
        if (faixas_.empty()) {
            return "";
        }
        return *cursor_;
    }

    std::string avancar() {
        if (faixas_.empty()) {
            return "";
        }
        ++cursor_;
        if (cursor_ == faixas_.end()) {
            cursor_ = faixas_.begin();
        }
        return *cursor_;
    }

    std::string voltar() {
        if (faixas_.empty()) {
            return "";
        }
        if (cursor_ == faixas_.begin()) {
            cursor_ = faixas_.end();
        }
        --cursor_;
        return *cursor_;
    }

    std::string remover_atual() {
        if (faixas_.empty()) {
            return "";
        }
        cursor_ = faixas_.erase(cursor_);
        if (faixas_.empty()) {
            return "";
        }
        if (cursor_ == faixas_.end()) {
            cursor_ = faixas_.begin();
        }
        return *cursor_;
    }

private:
    std::list<std::string> faixas_;
    std::list<std::string>::iterator cursor_{};
};
