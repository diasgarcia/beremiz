#include <string>
#include <vector>

#include "beremiz_sdk.hpp"
#include "vida_real/10_arvores/pratica_02.cpp"

int main() {
    beremiz::iniciar(
        "vida_real/10_arvores/pratica_02.cpp",
        10,
        {"avaliar_regra"},
        "vida_real"
    );

    const ContextoUsuario ctx_pro_br = {{"plano", "pro"}, {"pais", "BR"}, {"beta", "true"}};
    const ContextoUsuario ctx_free_br = {{"plano", "free"}, {"pais", "BR"}};
    const ContextoUsuario ctx_bloqueado = {{"plano", "pro"}, {"pais", "bloqueado"}};

    beremiz::resultado("regra nula retorna false", false, avaliar_regra(nullptr, ctx_pro_br));

    const RegraNo folha_pro{TipoRegra::Igual, "plano", "pro", {}};
    const RegraNo folha_bloqueado{TipoRegra::Igual, "pais", "bloqueado", {}};
    const RegraNo folha_beta{TipoRegra::Igual, "beta", "true", {}};
    const RegraNo folha_inexistente{TipoRegra::Igual, "regiao", "sul", {}};

    beremiz::resultado("folha igual verdadeira", true, avaliar_regra(&folha_pro, ctx_pro_br));
    beremiz::resultado("folha igual campo ausente", false,
                       avaliar_regra(&folha_inexistente, ctx_pro_br));

    const RegraNo nao_bloqueado{TipoRegra::Not, "", "", {&folha_bloqueado}};
    const RegraNo regra_and{TipoRegra::And, "", "", {&folha_pro, &nao_bloqueado}};
    beremiz::resultado("and com not verdadeiro", true, avaliar_regra(&regra_and, ctx_pro_br));
    beremiz::resultado("and com not falha no plano", false,
                       avaliar_regra(&regra_and, ctx_free_br));
    beremiz::resultado("and com not falha no pais bloqueado", false,
                       avaliar_regra(&regra_and, ctx_bloqueado));

    const RegraNo regra_or{TipoRegra::Or, "", "", {&folha_inexistente, &folha_beta}};
    beremiz::resultado("or com segundo filho verdadeiro", true,
                       avaliar_regra(&regra_or, ctx_pro_br));
    beremiz::resultado("or com todos falsos", false, avaliar_regra(&regra_or, ctx_free_br));

    const RegraNo and_vazio{TipoRegra::And, "", "", {}};
    const RegraNo or_vazio{TipoRegra::Or, "", "", {}};
    beremiz::resultado("and vazio elemento neutro true", true,
                       avaliar_regra(&and_vazio, ctx_pro_br));
    beremiz::resultado("or vazio elemento neutro false", false,
                       avaliar_regra(&or_vazio, ctx_pro_br));

    auto construir_arvore_and = [](std::vector<RegraNo>& folhas, RegraNo& raiz, int n) {
        folhas.clear();
        folhas.reserve(static_cast<std::size_t>(n));
        raiz = RegraNo{TipoRegra::And, "", "", {}};
        raiz.filhos.reserve(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) {
            folhas.push_back(RegraNo{TipoRegra::Igual, "plano", "pro", {}});
            raiz.filhos.push_back(&folhas.back());
        }
    };

    std::vector<RegraNo> f_peq, f_grd;
    RegraNo r_peq{}, r_grd{};
    construir_arvore_and(f_peq, r_peq, 1000);
    construir_arvore_and(f_grd, r_grd, 10000);

    beremiz::escala("n=1000", 1000, [&r_peq, &ctx_pro_br]() {
        return avaliar_regra(&r_peq, ctx_pro_br);
    });
    beremiz::escala("n=10000", 10000, [&r_grd, &ctx_pro_br]() {
        return avaliar_regra(&r_grd, ctx_pro_br);
    });

    beremiz::finalizar();
    return 0;
}
