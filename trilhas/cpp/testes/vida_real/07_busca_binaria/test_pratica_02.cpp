#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/07_busca_binaria/pratica_02.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/07_busca_binaria/pratica_02.cpp",
        4,
        {"encontrar_primeiro_commit_quebrado"},
        "vida_real"
    );

    beremiz::resultado("historico vazio", -1, encontrar_primeiro_commit_quebrado({}));
    beremiz::resultado("unico commit bom", -1, encontrar_primeiro_commit_quebrado({true}));
    beremiz::resultado("unico commit quebrado", 0, encontrar_primeiro_commit_quebrado({false}));
    beremiz::resultado("dois commits ambos bons", -1, encontrar_primeiro_commit_quebrado({true, true}));
    beremiz::resultado("dois commits segundo quebrado", 1, encontrar_primeiro_commit_quebrado({true, false}));
    beremiz::resultado("dois commits ambos quebrados", 0, encontrar_primeiro_commit_quebrado({false, false}));
    beremiz::resultado("regressao no meio", 2, encontrar_primeiro_commit_quebrado({true, true, false, false}));
    beremiz::resultado("regressao no primeiro commit", 0, encontrar_primeiro_commit_quebrado({false, false, false}));
    beremiz::resultado("regressao no ultimo commit", 4,
                       encontrar_primeiro_commit_quebrado({true, true, true, true, false}));
    beremiz::resultado("nenhuma regressao", -1,
                       encontrar_primeiro_commit_quebrado({true, true, true, true, true}));

    std::vector<bool> pequeno(5000, true);
    std::vector<bool> grande(500000, true);
    for (int i = 3700; i < 5000; ++i) {
        pequeno[i] = false;
    }
    for (int i = 370000; i < 500000; ++i) {
        grande[i] = false;
    }
    beremiz::escala("n=5000", 5000, [&pequeno]() {
        return encontrar_primeiro_commit_quebrado(pequeno);
    });
    beremiz::escala("n=500000", 500000, [&grande]() {
        return encontrar_primeiro_commit_quebrado(grande);
    });

    beremiz::finalizar();
    return 0;
}
