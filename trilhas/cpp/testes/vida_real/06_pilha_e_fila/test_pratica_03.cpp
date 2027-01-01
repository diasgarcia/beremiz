#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/06_pilha_e_fila/pratica_03.cpp"

namespace {

void verificar(const std::string& caso, const std::vector<JobEntrada>& jobs,
               const std::vector<std::string>& esperado) {
    const std::vector<std::string> obtido = ordenar_execucao_jobs(jobs);
    beremiz::resultado(caso, esperado, obtido);
}

}  // namespace

int main() {
    beremiz::iniciar(
        "vida_real/06_pilha_e_fila/pratica_03.cpp",
        5,
        {"ordenar_execucao_jobs"},
        "vida_real"
    );

    verificar("lote vazio", {}, {});
    verificar("unico job", {{"backup", 3}}, {"backup"});
    verificar("exemplo com empate fifo",
              {{"email", 1}, {"pagamento", 5}, {"relatorio", 1}, {"alerta", 5}},
              {"pagamento", "alerta", "email", "relatorio"});
    verificar("todas prioridades iguais preserva ordem fifo",
              {{"j1", 2}, {"j2", 2}, {"j3", 2}, {"j4", 2}},
              {"j1", "j2", "j3", "j4"});
    verificar("prioridades estritamente crescentes inverte ordem",
              {{"baixo", 1}, {"medio", 2}, {"alto", 3}},
              {"alto", "medio", "baixo"});
    verificar("prioridades estritamente decrescentes mantem ordem",
              {{"critico", 10}, {"alto", 5}, {"normal", 1}},
              {"critico", "alto", "normal"});
    verificar("prioridades negativas e zero",
              {{"baixa", -5}, {"zero", 0}, {"muito_baixa", -10}, {"zero_2", 0}},
              {"zero", "zero_2", "baixa", "muito_baixa"});
    verificar("job urgente no final sobe para primeiro",
              {{"a", 1}, {"b", 2}, {"c", 3}, {"emergencia", 100}},
              {"emergencia", "c", "b", "a"});
    verificar("multiplos grupos empatados",
              {{"p2_a", 2}, {"p1_a", 1}, {"p3_a", 3}, {"p2_b", 2},
               {"p3_b", 3}, {"p1_b", 1}},
              {"p3_a", "p3_b", "p2_a", "p2_b", "p1_a", "p1_b"});

    std::vector<JobEntrada> pequeno;
    pequeno.reserve(4000);
    for (int i = 0; i < 4000; ++i) {
        pequeno.push_back({"job_" + std::to_string(i), i % 10});
    }
    std::vector<JobEntrada> grande;
    grande.reserve(40000);
    for (int i = 0; i < 40000; ++i) {
        grande.push_back({"job_" + std::to_string(i), i % 10});
    }
    beremiz::escala("n=4000 jobs", 4000, [&pequeno]() {
        return ordenar_execucao_jobs(pequeno).size();
    });
    beremiz::escala("n=40000 jobs", 40000, [&grande]() {
        return ordenar_execucao_jobs(grande).size();
    });

    beremiz::finalizar();
    return 0;
}
