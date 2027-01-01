/*
Prática 03 — Fila de Impressão com Promoção e Cancelamento em O(1)

Enunciado:
Um servidor de impressão gerencia trabalhos identificados por ID inteiro único.
Além de enfileirar no fim e consumir o próximo da frente, operadores podem
promover um trabalho urgente para o início da fila ou cancelar um trabalho
pendente diretamente pelo seu ID em tempo O(1). Implemente a classe
FilaImpressao com:
- enfileirar(id): adiciona o ID no final se ainda não estiver na fila; retorna
  true se inserido ou false se já existir.
- promover(id): move o trabalho para a frente da fila em O(1) via splice;
  retorna true se existir ou false caso contrário.
- cancelar(id): remove o trabalho da fila em O(1); retorna true se existir.
- consumir(): remove e retorna o ID da frente da fila, ou -1 se vazia.

Exemplos:
    FilaImpressao f;
    f.enfileirar(10); f.enfileirar(20); f.enfileirar(30);
    f.promover(30)     -> true
    f.cancelar(10)     -> true
    f.consumir()       -> 30
    f.consumir()       -> 20
    f.consumir()       -> -1

Restrições:
    IDs válidos são inteiros >= 0.
    Modo vida_real: use std::list<int> + std::unordered_map e std::list::splice.

Complexidade esperada:
    Tempo: O(1) médio para enfileirar, promover, cancelar e consumir.
    Espaço extra: O(n) para armazenar n trabalhos pendentes.
*/

#include <list>
#include <unordered_map>

class FilaImpressao {
public:
    bool enfileirar(int id) {
        if (indice_.find(id) != indice_.end()) {
            return false;
        }
        fila_.push_back(id);
        auto ultimo = fila_.end();
        --ultimo;
        indice_[id] = ultimo;
        return true;
    }

    bool promover(int id) {
        auto it = indice_.find(id);
        if (it == indice_.end()) {
            return false;
        }
        fila_.splice(fila_.begin(), fila_, it->second);
        return true;
    }

    bool cancelar(int id) {
        auto it = indice_.find(id);
        if (it == indice_.end()) {
            return false;
        }
        fila_.erase(it->second);
        indice_.erase(it);
        return true;
    }

    int consumir() {
        if (fila_.empty()) {
            return -1;
        }
        const int id = fila_.front();
        fila_.pop_front();
        indice_.erase(id);
        return id;
    }

private:
    std::list<int> fila_;
    std::unordered_map<int, std::list<int>::iterator> indice_;
};
