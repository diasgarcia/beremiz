#include <cstddef>
#include <utility>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/08_recursao_e_backtracking/pratica_03.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/08_recursao_e_backtracking/pratica_03.cpp",
        8,
        {"somar_tamanhos_diretorio"},
        "vida_real"
    );

    const std::vector<std::vector<int>> filhos = {{1, 2}, {3}, {}, {}};
    const std::vector<long long> tamanhos = {0LL, 100LL, 250LL, 50LL};

    beremiz::resultado("arvore vazia", 0LL, somar_tamanhos_diretorio(0, {}, {}));
    beremiz::resultado("raiz negativa invalida", 0LL, somar_tamanhos_diretorio(-1, filhos, tamanhos));
    beremiz::resultado("raiz fora do limite", 0LL, somar_tamanhos_diretorio(10, filhos, tamanhos));
    beremiz::resultado("unico no folha", 512LL, somar_tamanhos_diretorio(0, {{}}, {512LL}));
    beremiz::resultado("arvore completa a partir da raiz", 400LL,
                       somar_tamanhos_diretorio(0, filhos, tamanhos));
    beremiz::resultado("subarvore interna", 150LL,
                       somar_tamanhos_diretorio(1, filhos, tamanhos));
    beremiz::resultado("subarvore folha", 250LL,
                       somar_tamanhos_diretorio(2, filhos, tamanhos));
    beremiz::resultado("arquivos grandes 64 bits", 9'000'000'000'000LL,
                       somar_tamanhos_diretorio(
                           0,
                           {{1, 2}, {}, {}},
                           {1'000'000'000'000LL, 3'500'000'000'000LL, 4'500'000'000'000LL}
                       ));

    const int prof = 50000;
    std::vector<std::vector<int>> cadeia_filhos(static_cast<std::size_t>(prof));
    std::vector<long long> cadeia_tamanhos(static_cast<std::size_t>(prof), 2LL);
    for (int i = 0; i + 1 < prof; ++i) {
        cadeia_filhos[static_cast<std::size_t>(i)].push_back(i + 1);
    }
    beremiz::resultado("cadeia profunda 50000 niveis sem stack overflow",
                       100000LL,
                       somar_tamanhos_diretorio(0, cadeia_filhos, cadeia_tamanhos));

    auto criar_cadeia = [](int n) {
        std::vector<std::vector<int>> f(static_cast<std::size_t>(n));
        std::vector<long long> t(static_cast<std::size_t>(n), 1LL);
        for (int i = 0; i + 1 < n; ++i) {
            f[static_cast<std::size_t>(i)].push_back(i + 1);
        }
        return std::pair{std::move(f), std::move(t)};
    };

    const auto [f_peq, t_peq] = criar_cadeia(5000);
    const auto [f_grd, t_grd] = criar_cadeia(50000);
    beremiz::escala("n=5000", 5000, [&f_peq, &t_peq]() {
        return somar_tamanhos_diretorio(0, f_peq, t_peq);
    });
    beremiz::escala("n=50000", 50000, [&f_grd, &t_grd]() {
        return somar_tamanhos_diretorio(0, f_grd, t_grd);
    });

    beremiz::finalizar();
    return 0;
}
