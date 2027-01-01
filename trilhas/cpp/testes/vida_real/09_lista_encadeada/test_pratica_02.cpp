#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/09_lista_encadeada/pratica_02.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/09_lista_encadeada/pratica_02.cpp",
        5,
        {"adicionar", "atual", "avancar", "voltar", "remover_atual"},
        "vida_real"
    );

    {
        PlaylistCircular p;
        beremiz::resultado("playlist vazia atual", std::string(""), p.atual());
        beremiz::resultado("playlist vazia avancar", std::string(""), p.avancar());
        beremiz::resultado("playlist vazia voltar", std::string(""), p.voltar());
        beremiz::resultado("playlist vazia remover", std::string(""), p.remover_atual());
    }

    {
        PlaylistCircular p;
        p.adicionar("Preludio");
        beremiz::resultado("unica faixa atual", std::string("Preludio"), p.atual());
        beremiz::resultado("unica faixa avancar mantem", std::string("Preludio"), p.avancar());
        beremiz::resultado("unica faixa voltar mantem", std::string("Preludio"), p.voltar());
        beremiz::resultado("unica faixa remover esvazia", std::string(""), p.remover_atual());
    }

    {
        PlaylistCircular p;
        p.adicionar("A");
        p.adicionar("B");
        p.adicionar("C");
        beremiz::resultado("voltar da primeira vai para ultima", std::string("C"), p.voltar());
        beremiz::resultado("avancar da ultima volta para primeira", std::string("A"), p.avancar());
        beremiz::resultado("remover primeira passa para segunda", std::string("B"), p.remover_atual());
        p.avancar();
        beremiz::resultado("remover ultima volta para inicio", std::string("B"), p.remover_atual());
    }

    beremiz::escala("n=2000", 2000, []() {
        PlaylistCircular p;
        for (int i = 0; i < 2000; ++i) {
            p.adicionar("f");
        }
        std::size_t total = 0;
        for (int i = 0; i < 2000; ++i) {
            total += p.avancar().size();
        }
        return total;
    });

    beremiz::escala("n=20000", 20000, []() {
        PlaylistCircular p;
        for (int i = 0; i < 20000; ++i) {
            p.adicionar("f");
        }
        std::size_t total = 0;
        for (int i = 0; i < 20000; ++i) {
            total += p.avancar().size();
        }
        return total;
    });

    beremiz::finalizar();
    return 0;
}
