#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/10_arvores/pratica_03.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/10_arvores/pratica_03.cpp",
        7,
        {"tamanho_total_arvore", "maiores_arquivos"},
        "vida_real"
    );

    beremiz::resultado("arvore nula tamanho", 0LL, tamanho_total_arvore(nullptr));
    beremiz::resultado("arvore nula top-k", std::vector<std::string>{},
                       maiores_arquivos(nullptr, 3));

    const EntradaFS dir_vazio{"vazio", true, 0, {}};
    beremiz::resultado("diretorio vazio tamanho", 0LL, tamanho_total_arvore(&dir_vazio));
    beremiz::resultado("diretorio vazio top-k", std::vector<std::string>{},
                       maiores_arquivos(&dir_vazio, 2));

    const EntradaFS f1{"a.log", false, 100, {}};
    const EntradaFS f2{"b.bin", false, 500, {}};
    const EntradaFS f3{"c.txt", false, 250, {}};
    const EntradaFS f4{"d.dat", false, 250, {}};
    const EntradaFS sub{"sub", true, 0, {&f2, &f3, &f4}};
    const EntradaFS raiz{"/", true, 0, {&f1, &sub}};

    beremiz::resultado("tamanho total com subdiretorios", 1100LL,
                       tamanho_total_arvore(&raiz));
    beremiz::resultado("k=0 retorna vazio", std::vector<std::string>{},
                       maiores_arquivos(&raiz, 0));
    beremiz::resultado("top-2 com desempate alfabetico",
                       std::vector<std::string>{"b.bin", "c.txt"},
                       maiores_arquivos(&raiz, 2));
    beremiz::resultado("top-3 inclui ambos empatados em ordem",
                       std::vector<std::string>{"b.bin", "c.txt", "d.dat"},
                       maiores_arquivos(&raiz, 3));
    beremiz::resultado("k maior que total de arquivos",
                       std::vector<std::string>{"b.bin", "c.txt", "d.dat", "a.log"},
                       maiores_arquivos(&raiz, 10));

    auto montar_disco = [](std::vector<EntradaFS>& arquivos, EntradaFS& root, int n) {
        arquivos.clear();
        arquivos.reserve(static_cast<std::size_t>(n));
        root = EntradaFS{"/", true, 0, {}};
        root.filhos.reserve(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) {
            arquivos.push_back(EntradaFS{"f" + std::to_string(i), false, (i * 37) % 10000, {}});
            root.filhos.push_back(&arquivos.back());
        }
    };

    std::vector<EntradaFS> a_peq, a_grd;
    EntradaFS d_peq{}, d_grd{};
    montar_disco(a_peq, d_peq, 2000);
    montar_disco(a_grd, d_grd, 20000);

    beremiz::escala("n=2000", 2000, [&d_peq]() { return maiores_arquivos(&d_peq, 5).size(); });
    beremiz::escala("n=20000", 20000, [&d_grd]() { return maiores_arquivos(&d_grd, 5).size(); });

    beremiz::finalizar();
    return 0;
}
