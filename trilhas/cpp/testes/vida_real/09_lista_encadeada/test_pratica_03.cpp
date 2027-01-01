#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/09_lista_encadeada/pratica_03.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/09_lista_encadeada/pratica_03.cpp",
        4,
        {"enfileirar", "promover", "cancelar", "consumir"},
        "vida_real"
    );

    {
        FilaImpressao f;
        beremiz::resultado("consumir fila vazia", -1, f.consumir());
        beremiz::resultado("promover inexistente", false, f.promover(99));
        beremiz::resultado("cancelar inexistente", false, f.cancelar(99));
    }

    {
        FilaImpressao f;
        beremiz::resultado("enfileirar novo id", true, f.enfileirar(10));
        beremiz::resultado("enfileirar duplicado rejeitado", false, f.enfileirar(10));
        f.enfileirar(20);
        f.enfileirar(30);
        beremiz::resultado("promover ultimo para frente", true, f.promover(30));
        beremiz::resultado("cancelar item do meio", true, f.cancelar(10));
        beremiz::resultado("cancelar ja removido falha", false, f.cancelar(10));
        std::vector<int> consumidos = {f.consumir(), f.consumir(), f.consumir()};
        beremiz::resultado("ordem apos promover e cancelar",
                           std::vector<int>{30, 20, -1}, consumidos);
    }

    {
        FilaImpressao f;
        f.enfileirar(5);
        f.consumir();
        beremiz::resultado("reenfileirar id apos consumo", true, f.enfileirar(5));
        beremiz::resultado("consumir id reenfileirado", 5, f.consumir());
    }

    beremiz::escala("n=2000", 2000, []() {
        FilaImpressao f;
        for (int i = 0; i < 2000; ++i) f.enfileirar(i);
        for (int i = 0; i < 2000; i += 2) f.promover(i);
        long long soma = 0;
        for (int i = 0; i < 2000; ++i) soma += f.consumir();
        return soma;
    });

    beremiz::escala("n=20000", 20000, []() {
        FilaImpressao f;
        for (int i = 0; i < 20000; ++i) f.enfileirar(i);
        for (int i = 0; i < 20000; i += 2) f.promover(i);
        long long soma = 0;
        for (int i = 0; i < 20000; ++i) soma += f.consumir();
        return soma;
    });

    beremiz::finalizar();
    return 0;
}
