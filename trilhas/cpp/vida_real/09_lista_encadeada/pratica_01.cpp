/*
Prática 01 — Cache LRU em O(1) com std::list e splice

Enunciado:
Serviços de backend frequentemente mantêm um cache em memória com política LRU
(Least Recently Used): quando a capacidade é atingida, o item usado há mais
tempo é descartado. Implemente a classe CacheLRU com capacidade máxima fixa e
dois métodos em tempo O(1):
- obter(chave): retorna o valor associado à chave e marca o item como o mais
  recentemente usado; retorna -1 se a chave não estiver no cache.
- inserir(chave, valor): atualiza o valor se a chave já existir (promovendo-a
  para o início) ou insere o novo par na frente, descartando o menos usado na
  cauda caso o cache esteja cheio.

Exemplos:
    CacheLRU c(2);
    c.inserir(1, 10);
    c.inserir(2, 20);
    c.obter(1)           -> 10 (chave 1 vira a mais recente; chave 2 a menos)
    c.inserir(3, 30);    -> descarta chave 2
    c.obter(2)           -> -1
    c.obter(3)           -> 30

Restrições:
    0 <= capacidade <= 100_000
    Chaves e valores são inteiros; valores armazenados são >= 0.
    Modo vida_real: use std::list<std::pair<int, int>>, std::unordered_map e
    std::list::splice para evitar cópias e manter estabilidade de iteradores.

Complexidade esperada:
    Tempo: O(1) médio para obter e inserir.
    Espaço extra: O(capacidade) para lista + índice hash.
*/

#include <cstddef>
#include <list>
#include <unordered_map>
#include <utility>

class CacheLRU {
public:
    explicit CacheLRU(std::size_t capacidade) : capacidade_(capacidade) {}

    int obter(int chave) {
        auto it = indice_.find(chave);
        if (it == indice_.end()) {
            return -1;
        }
        ordem_.splice(ordem_.begin(), ordem_, it->second);
        return it->second->second;
    }

    void inserir(int chave, int valor) {
        if (capacidade_ == 0) {
            return;
        }
        auto it = indice_.find(chave);
        if (it != indice_.end()) {
            it->second->second = valor;
            ordem_.splice(ordem_.begin(), ordem_, it->second);
            return;
        }
        if (ordem_.size() == capacidade_) {
            indice_.erase(ordem_.back().first);
            ordem_.pop_back();
        }
        ordem_.emplace_front(chave, valor);
        indice_[chave] = ordem_.begin();
    }

private:
    std::size_t capacidade_;
    std::list<std::pair<int, int>> ordem_;
    std::unordered_map<int, std::list<std::pair<int, int>>::iterator> indice_;
};
