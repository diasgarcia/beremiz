/*
Exercício 10 — Fila Implementada com Duas Pilhas

Enunciado:
Implemente uma classe FilaComDuasPilhas que ofereça semântica de fila FIFO
(First-In, First-Out) usando internamente apenas duas pilhas (std::stack<int>):
- enfileirar(valor): insere valor no final da fila.
- desenfileirar(): remove e devolve o elemento da frente da fila (ou 0 se vazia).
- frente(): devolve o elemento da frente sem removê-lo (ou 0 se vazia).
- vazia(): devolve true se não há elementos na fila.
- tamanho(): devolve a quantidade atual de elementos na fila.

Para atingir custo amortizado O(1) por operação, transfira os elementos da
pilha de entrada para a pilha de saída somente quando a pilha de saída estiver
vazia.

Exemplos:
    FilaComDuasPilhas fila;
    fila.enfileirar(10);
    fila.enfileirar(20);
    fila.frente()        -> 10
    fila.desenfileirar() -> 10
    fila.vazia()         -> false
    fila.desenfileirar() -> 20
    fila.vazia()         -> true

Restrições:
    Até 100_000 operações por instância.
    Operações frente() e desenfileirar() em fila vazia devolvem 0 sem erro.
    Modo fundamentos: utilize apenas duas std::stack<int> (sem std::queue nem
    std::deque diretamente), com transferência sob demanda.

Complexidade esperada:
    Tempo: O(1) amortizado para enfileirar, desenfileirar e frente; O(1) para
    vazia e tamanho.
    Espaço extra: O(n), onde n é a quantidade de elementos na fila.
*/

#include <cstddef>
#include <stack>

class FilaComDuasPilhas {
public:
    void enfileirar(int valor) {
        entrada_.push(valor);
    }

    int desenfileirar() {
        transferir_se_necessario();
        if (saida_.empty()) {
            return 0;
        }
        const int valor = saida_.top();
        saida_.pop();
        return valor;
    }

    int frente() {
        transferir_se_necessario();
        if (saida_.empty()) {
            return 0;
        }
        return saida_.top();
    }

    bool vazia() const {
        return entrada_.empty() && saida_.empty();
    }

    std::size_t tamanho() const {
        return entrada_.size() + saida_.size();
    }

private:
    void transferir_se_necessario() {
        if (!saida_.empty()) {
            return;
        }
        while (!entrada_.empty()) {
            saida_.push(entrada_.top());
            entrada_.pop();
        }
    }

    std::stack<int> entrada_;
    std::stack<int> saida_;
};
