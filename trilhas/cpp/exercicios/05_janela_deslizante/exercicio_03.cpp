/*
Exercício 03 — Maior Subarray com Soma Dentro do Orçamento

Enunciado:
Dado um vetor de inteiros não negativos custos e um limite inteiro não negativo
orcamento, implemente a função maior_subarray_com_soma_ate(custos, orcamento),
que devolve o maior comprimento possível de um subarray contíguo cuja soma seja
menor ou igual a orcamento. Se nenhum subarray válido existir (por exemplo,
vetor vazio ou todos os elementos maiores que o orçamento), devolva 0.

Exemplos:
    maior_subarray_com_soma_ate({3, 1, 2, 7, 4, 2, 1, 1, 5}, 8) -> 4
    maior_subarray_com_soma_ate({1, 2, 3, 4}, 10)               -> 4
    maior_subarray_com_soma_ate({5, 6, 7}, 4)                   -> 0
    maior_subarray_com_soma_ate({0, 0, 5, 0}, 0)                -> 2
    maior_subarray_com_soma_ate({}, 5)                          -> 0

Restrições:
    0 <= custos.size() <= 100_000
    0 <= custos[i] <= 1'000'000'000
    0 <= orcamento <= 1'000'000'000'000
    Acumule a soma da janela em long long.
    Não modifique o vetor recebido.
    Modo fundamentos: use janela deslizante variável com expansão pela direita
    e encolhimento pela esquerda em O(n), sem bibliotecas externas.

Complexidade esperada:
    Tempo: O(n), onde n = custos.size().
    Espaço extra: O(1).
*/

#include <cstddef>
#include <vector>

int maior_subarray_com_soma_ate(const std::vector<int>& custos,
                                long long orcamento) {
    if (orcamento < 0) {
        return 0;
    }

    int esquerda = 0;
    int melhor_comprimento = 0;
    long long soma_janela = 0;
    const int n = static_cast<int>(custos.size());

    for (int direita = 0; direita < n; ++direita) {
        soma_janela += custos[static_cast<std::size_t>(direita)];
        while (soma_janela > orcamento && esquerda <= direita) {
            soma_janela -= custos[static_cast<std::size_t>(esquerda)];
            ++esquerda;
        }
        const int comprimento = direita - esquerda + 1;
        if (comprimento > melhor_comprimento) {
            melhor_comprimento = comprimento;
        }
    }

    return melhor_comprimento;
}
