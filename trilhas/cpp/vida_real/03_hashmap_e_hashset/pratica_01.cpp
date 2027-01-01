/*
Prática 01 — Faturamento por Categoria de Pedidos (Vida Real)

Enunciado:
Um serviço de relatórios de e-commerce recebe uma lista de pedidos, onde cada
pedido possui categoria, status ("PAGO", "PENDENTE" ou "CANCELADO") e
valor_centavos (inteiro em long long). Implemente a função
resumir_faturamento_pago(pedidos), que filtra apenas os pedidos com status
exatamente igual a "PAGO", soma o faturamento por categoria e devolve um
std::map<std::string, long long> ordenado alfabeticamente pela categoria.
Categorias sem nenhum pedido com status "PAGO" não devem aparecer no resultado.
Não modifique o vetor recebido.

Exemplos:
    resumir_faturamento_pago({
        {"livros", "PAGO", 5000},
        {"eletronicos", "CANCELADO", 90000},
        {"livros", "PAGO", 3500},
        {"casa", "PAGO", 12000}
    }) -> {{"casa", 12000}, {"livros", 8500}}

    resumir_faturamento_pago({}) -> {}

Restrições:
    0 <= pedidos.size() <= 100_000
    Os valores em centavos podem ser positivos, negativos (estornos) ou zero.
    Modo vida_real: a biblioteca padrão C++20 está totalmente liberada
    (std::map, try_emplace, std::string_view, etc.).

Complexidade esperada:
    Tempo: O(n log c), onde n = pedidos.size() e c é o número de categorias
    distintas com pedidos pagos.
    Espaço extra: O(c) para o mapa de saída.
*/

#include <map>
#include <string>
#include <string_view>
#include <vector>

struct Pedido {
    std::string categoria;
    std::string status;
    long long valor_centavos;
};

std::map<std::string, long long> resumir_faturamento_pago(
    const std::vector<Pedido>& pedidos) {
    constexpr std::string_view kStatusPago = "PAGO";
    std::map<std::string, long long> faturamento;

    for (const Pedido& pedido : pedidos) {
        if (pedido.status != kStatusPago) {
            continue;
        }
        auto [it, inserido] = faturamento.try_emplace(pedido.categoria, 0LL);
        (void)inserido;
        it->second += pedido.valor_centavos;
    }

    return faturamento;
}
