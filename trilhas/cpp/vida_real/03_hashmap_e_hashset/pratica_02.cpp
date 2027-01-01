/*
Prática 02 — Reconciliação de Pagamentos por Idempotency-Key (Vida Real)

Enunciado:
No fechamento financeiro diário, precisamos reconciliar duas listas de chaves
de idempotência (idempotency-key): as registradas no banco interno (que podem
conter retentativas duplicadas) e as confirmadas no gateway de pagamento
(também sujeitas a duplicatas). Implemente a função
reconciliar_transacoes(banco, gateway), que devolve um ResultadoReconciliacao
contendo três vetores ordenados alfabeticamente e sem duplicatas:
- duplicadas_no_banco: chaves que apareceram duas ou mais vezes em banco;
- apenas_no_banco: chaves presentes em banco mas ausentes em gateway;
- apenas_no_gateway: chaves presentes em gateway mas ausentes em banco.
Não modifique os vetores recebidos.

Exemplos:
    banco   = {"tx-1", "tx-2", "tx-1", "tx-3"}
    gateway = {"tx-2", "tx-3", "tx-4"}
    Resultado:
      duplicadas_no_banco = {"tx-1"}
      apenas_no_banco     = {"tx-1"}
      apenas_no_gateway   = {"tx-4"}

Restrições:
    0 <= banco.size(), gateway.size() <= 100_000
    Todos os vetores de saída devem estar ordenados lexicograficamente e sem
    elementos repetidos.
    Modo vida_real: use std::unordered_set, contains() do C++20 e std::sort.

Complexidade esperada:
    Tempo: O(n + m + k log k), onde n = banco.size(), m = gateway.size() e k é
    o total de chaves reportadas nas divergências/duplicatas.
    Espaço extra: O(n + m).
*/

#include <algorithm>
#include <string>
#include <unordered_set>
#include <vector>

struct ResultadoReconciliacao {
    std::vector<std::string> duplicadas_no_banco;
    std::vector<std::string> apenas_no_banco;
    std::vector<std::string> apenas_no_gateway;
};

ResultadoReconciliacao reconciliar_transacoes(
    const std::vector<std::string>& banco,
    const std::vector<std::string>& gateway) {
    std::unordered_set<std::string> set_banco;
    std::unordered_set<std::string> dup_banco;
    set_banco.reserve(banco.size());

    for (const std::string& chave : banco) {
        if (!set_banco.insert(chave).second) {
            dup_banco.insert(chave);
        }
    }

    std::unordered_set<std::string> set_gateway(gateway.begin(), gateway.end());

    ResultadoReconciliacao res;
    res.duplicadas_no_banco.assign(dup_banco.begin(), dup_banco.end());

    for (const std::string& chave : set_banco) {
        if (!set_gateway.contains(chave)) {
            res.apenas_no_banco.push_back(chave);
        }
    }

    for (const std::string& chave : set_gateway) {
        if (!set_banco.contains(chave)) {
            res.apenas_no_gateway.push_back(chave);
        }
    }

    std::sort(res.duplicadas_no_banco.begin(), res.duplicadas_no_banco.end());
    std::sort(res.apenas_no_banco.begin(), res.apenas_no_banco.end());
    std::sort(res.apenas_no_gateway.begin(), res.apenas_no_gateway.end());

    return res;
}
