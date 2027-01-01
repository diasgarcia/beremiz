#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/10_arvores/pratica_01.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/10_arvores/pratica_01.cpp",
        6,
        {"construir_caminhos_menu", "coletar_caminhos"},
        "vida_real"
    );

    beremiz::resultado("lista vazia", std::vector<std::string>{},
                       construir_caminhos_menu({}));

    beremiz::resultado("unica raiz", std::vector<std::string>{"Livros"},
                       construir_caminhos_menu({{1, 0, "Livros"}}));

    {
        const std::vector<CategoriaRegistro> regs = {
            {2, 1, "Celulares"},
            {1, 0, "Eletronicos"},
            {3, 1, "Audio"},
            {4, 2, "Android"}
        };
        const std::vector<std::string> esp = {
            "Eletronicos",
            "Eletronicos/Audio",
            "Eletronicos/Celulares",
            "Eletronicos/Celulares/Android"
        };
        beremiz::resultado("registros fora de ordem ordenados por nome", esp,
                           construir_caminhos_menu(regs));
    }

    {
        const std::vector<CategoriaRegistro> regs = {
            {10, 0, "Roupas"},
            {20, 0, "Alimentos"},
            {30, 20, "Frutas"},
            {40, 10, "Camisas"}
        };
        const std::vector<std::string> esp = {
            "Alimentos",
            "Alimentos/Frutas",
            "Roupas",
            "Roupas/Camisas"
        };
        beremiz::resultado("multiplas raizes ordenadas", esp,
                           construir_caminhos_menu(regs));
    }

    {
        const std::vector<CategoriaRegistro> regs = {
            {1, 0, "N1"}, {2, 1, "N2"}, {3, 2, "N3"}, {4, 3, "N4"}
        };
        const std::vector<std::string> esp = {
            "N1", "N1/N2", "N1/N2/N3", "N1/N2/N3/N4"
        };
        beremiz::resultado("hierarquia linear profunda", esp,
                           construir_caminhos_menu(regs));
    }

    {
        const std::vector<CategoriaRegistro> regs = {
            {1, 0, "Raiz"},
            {2, 1, "Zebra"},
            {3, 1, "Alpha"},
            {4, 1, "Meio"}
        };
        const std::vector<std::string> esp = {
            "Raiz", "Raiz/Alpha", "Raiz/Meio", "Raiz/Zebra"
        };
        beremiz::resultado("irmaos ordenados alfabeticamente", esp,
                           construir_caminhos_menu(regs));
    }

    {
        const std::vector<CategoriaRegistro> regs = {
            {99, 777, "Orfao"}
        };
        beremiz::resultado("registro orfao sem raiz ignorado",
                           std::vector<std::string>{},
                           construir_caminhos_menu(regs));
    }

    {
        const std::vector<CategoriaRegistro> regs = {
            {1, 0, "A"}, {2, 0, "B"}, {3, 0, "C"}
        };
        beremiz::resultado("apenas raizes sem filhos",
                           std::vector<std::string>{"A", "B", "C"},
                           construir_caminhos_menu(regs));
    }

    auto gerar_regs = [](int n) {
        std::vector<CategoriaRegistro> v;
        v.reserve(static_cast<std::size_t>(n));
        v.push_back({1, 0, "root"});
        for (int i = 2; i <= n; ++i) {
            v.push_back({i, i / 2, "cat_" + std::to_string(i)});
        }
        return v;
    };
    const auto peq = gerar_regs(500);
    const auto grd = gerar_regs(5000);

    beremiz::escala("n=500", 500, [&peq]() { return construir_caminhos_menu(peq).size(); });
    beremiz::escala("n=5000", 5000, [&grd]() { return construir_caminhos_menu(grd).size(); });

    beremiz::finalizar();
    return 0;
}
