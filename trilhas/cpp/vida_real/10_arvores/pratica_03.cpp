/*
Prática 03 — Auditoria de Diretórios e Top-K Maiores Arquivos

Enunciado:
Uma ferramenta de observabilidade de disco percorre uma árvore de diretórios e
arquivos representada por EntradaFS:
- Arquivos possuem eh_diretorio == false e tamanho_bytes >= 0.
- Diretórios possuem eh_diretorio == true, tamanho_bytes == 0 e filhos.
Implemente duas funções:
- tamanho_total_arvore(raiz): retorna a soma em bytes de todos os arquivos na
  subárvore (pós-ordem). Retorna 0 para raiz == nullptr.
- maiores_arquivos(raiz, k): retorna os nomes dos até k maiores arquivos da
  árvore ordenados por tamanho decrescente (em caso de empate no tamanho, ordem
  alfabética crescente pelo nome). Use std::priority_queue como min-heap de
  tamanho k.

Exemplos:
    / (dir) -> [a.log (100), sub/ -> [b.bin (500), c.txt (250)]]
    tamanho_total_arvore(raiz) -> 850
    maiores_arquivos(raiz, 2)  -> ["b.bin", "c.txt"]

Restrições:
    0 <= k <= 10_000
    Use long long para tamanhos em bytes.
    Modo vida_real: use std::priority_queue e std::sort da biblioteca padrão.

Complexidade esperada:
    tamanho_total_arvore: Tempo O(n), Espaço O(h).
    maiores_arquivos: Tempo O(n log k), Espaço O(h + k).
*/

#include <algorithm>
#include <cstddef>
#include <queue>
#include <string>
#include <vector>

struct EntradaFS {
    std::string nome;
    bool eh_diretorio;
    long long tamanho_bytes;
    std::vector<const EntradaFS*> filhos;
};

struct ArquivoInfo {
    long long tamanho;
    std::string nome;
};

struct PiorArquivoPrimeiro {
    bool operator()(const ArquivoInfo& a, const ArquivoInfo& b) const {
        if (a.tamanho != b.tamanho) {
            return a.tamanho > b.tamanho;
        }
        return a.nome < b.nome;
    }
};

using MinHeapArquivos =
    std::priority_queue<ArquivoInfo, std::vector<ArquivoInfo>, PiorArquivoPrimeiro>;

long long tamanho_total_arvore(const EntradaFS* raiz) {
    if (raiz == nullptr) {
        return 0;
    }
    if (!raiz->eh_diretorio) {
        return raiz->tamanho_bytes;
    }
    long long soma = 0;
    for (const EntradaFS* filho : raiz->filhos) {
        soma += tamanho_total_arvore(filho);
    }
    return soma;
}

void coletar_top_k(const EntradaFS* no, std::size_t k, MinHeapArquivos& heap) {
    if (no == nullptr) {
        return;
    }
    if (!no->eh_diretorio) {
        heap.push({no->tamanho_bytes, no->nome});
        if (heap.size() > k) {
            heap.pop();
        }
        return;
    }
    for (const EntradaFS* filho : no->filhos) {
        coletar_top_k(filho, k, heap);
    }
}

std::vector<std::string> maiores_arquivos(const EntradaFS* raiz, int k) {
    if (raiz == nullptr || k <= 0) {
        return {};
    }
    MinHeapArquivos heap;
    coletar_top_k(raiz, static_cast<std::size_t>(k), heap);

    std::vector<std::string> resultado;
    resultado.reserve(heap.size());
    while (!heap.empty()) {
        resultado.push_back(heap.top().nome);
        heap.pop();
    }
    std::reverse(resultado.begin(), resultado.end());
    return resultado;
}
