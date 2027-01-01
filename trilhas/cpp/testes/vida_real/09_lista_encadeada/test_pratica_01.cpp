#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/09_lista_encadeada/pratica_01.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/09_lista_encadeada/pratica_01.cpp",
        6,
        {"obter", "inserir"},
        "vida_real"
    );

    {
        CacheLRU cache(0);
        cache.inserir(1, 100);
        beremiz::resultado("capacidade zero nao armazena", -1, cache.obter(1));
    }

    {
        CacheLRU cache(1);
        cache.inserir(1, 10);
        beremiz::resultado("capacidade um leitura valida", 10, cache.obter(1));
        cache.inserir(2, 20);
        beremiz::resultado("capacidade um evicta anterior", -1, cache.obter(1));
        beremiz::resultado("capacidade um mantem novo", 20, cache.obter(2));
    }

    {
        CacheLRU cache(2);
        cache.inserir(1, 10);
        cache.inserir(2, 20);
        const int r1 = cache.obter(1);
        cache.inserir(3, 30);
        const int r2 = cache.obter(2);
        cache.inserir(4, 40);
        const int r3 = cache.obter(1);
        const int r4 = cache.obter(3);
        const int r5 = cache.obter(4);
        beremiz::resultado("sequencia classica lru",
                           std::vector<int>{10, -1, -1, 30, 40},
                           std::vector<int>{r1, r2, r3, r4, r5});
    }

    {
        CacheLRU cache(2);
        cache.inserir(1, 10);
        cache.inserir(2, 20);
        cache.inserir(1, 99);
        cache.inserir(3, 30);
        beremiz::resultado("atualizar promove chave", 99, cache.obter(1));
        beremiz::resultado("chave nao atualizada evictada", -1, cache.obter(2));
        beremiz::resultado("nova chave mantida apos update", 30, cache.obter(3));
    }

    {
        CacheLRU cache(3);
        beremiz::resultado("consulta em cache vazio", -1, cache.obter(999));
    }

    beremiz::escala("n=2000", 2000, []() {
        CacheLRU cache(256);
        long long soma = 0;
        for (int i = 0; i < 2000; ++i) {
            cache.inserir(i % 512, i);
            soma += cache.obter(i % 512);
        }
        return soma;
    });

    beremiz::escala("n=20000", 20000, []() {
        CacheLRU cache(256);
        long long soma = 0;
        for (int i = 0; i < 20000; ++i) {
            cache.inserir(i % 512, i);
            soma += cache.obter(i % 512);
        }
        return soma;
    });

    beremiz::finalizar();
    return 0;
}
