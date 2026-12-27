use std::collections::HashSet;
use std::path::Path;

use serde::{Deserialize, Serialize};
use tree_sitter::Node;

use crate::ccn::{ast, heuristic};
use crate::pack::LanguagePack;
use crate::protocol::ModoExercicio;

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct ViolacaoPedagogica {
    pub regra: String,
    pub simbolo: String,
    pub linha: usize,
    pub trecho: String,
}

/// Verifica restrições pedagógicas declaradas pelo módulo usando o mapeamento `restricoes_ast`
/// do Language Pack. Em `ModoExercicio::VidaReal`, o lint de stdlib é sempre desligado.
pub fn verificar_restricoes(
    arquivo: &Path,
    pack: &LanguagePack,
    restricoes_modulo: &[String],
    modo: &ModoExercicio,
) -> Vec<ViolacaoPedagogica> {
    if *modo == ModoExercicio::VidaReal || restricoes_modulo.is_empty() {
        return Vec::new();
    }

    let Ok(codigo) = std::fs::read_to_string(arquivo) else {
        return Vec::new();
    };

    verificar_codigo(&codigo, pack, restricoes_modulo)
}

pub fn verificar_codigo(
    codigo: &str,
    pack: &LanguagePack,
    restricoes_modulo: &[String],
) -> Vec<ViolacaoPedagogica> {
    let mut proibidos: Vec<(String, String)> = Vec::new();
    for regra in restricoes_modulo {
        if let Some(simbolos) = pack.restricoes_ast.get(regra) {
            for s in simbolos {
                proibidos.push((regra.clone(), s.clone()));
            }
        }
    }

    if proibidos.is_empty() {
        return Vec::new();
    }

    if ast::gramatica_suportada(&pack.gramatica_ccn) {
        if let Ok(tree) = ast::parsear_arvore(codigo, &pack.gramatica_ccn) {
            let mut violacoes = Vec::new();
            let mut vistos = HashSet::new();
            inspecionar_no_ast(
                tree.root_node(),
                codigo,
                &proibidos,
                &mut vistos,
                &mut violacoes,
            );
            return violacoes;
        }
    }

    verificar_heuristico(codigo, pack, &proibidos)
}

fn inspecionar_no_ast(
    node: Node<'_>,
    codigo: &str,
    proibidos: &[(String, String)],
    vistos: &mut HashSet<(String, usize, String)>,
    out: &mut Vec<ViolacaoPedagogica>,
) {
    let kind = node.kind();
    // Ignorar comentários e literais de string
    if kind.contains("comment") || kind.contains("string") || kind == "regex_pattern" {
        return;
    }

    let eh_identificador_ou_chamada = matches!(
        kind,
        "identifier"
            | "property_identifier"
            | "field_identifier"
            | "type_identifier"
            | "qualified_identifier"
            | "scoped_identifier"
            | "dotted_name"
            | "regex"
            | "regular_expression"
    );

    if eh_identificador_ou_chamada {
        if let Ok(texto) = node.utf8_text(codigo.as_bytes()) {
            let linha = node.start_position().row + 1;
            let linha_texto = codigo
                .lines()
                .nth(linha.saturating_sub(1))
                .unwrap_or("")
                .trim();

            // Ignora linha do harness de testes do Beremiz (import/chamadas de resultado/iniciar/mapa)
            if eh_linha_infraestrutura(linha_texto) {
                return;
            }

            // Literal regex em JS/TS
            if matches!(kind, "regex" | "regular_expression") {
                for (regra, simbolo) in proibidos {
                    if simbolo == "/regex/" {
                        registrar_unico(regra, simbolo, linha, linha_texto, vistos, out);
                    }
                }
            } else {
                for (regra, simbolo) in proibidos {
                    if texto == simbolo || (simbolo.contains("::") && texto == simbolo) {
                        registrar_unico(regra, simbolo, linha, linha_texto, vistos, out);
                    }
                }
            }
        }
    }

    let mut cursor = node.walk();
    for child in node.children(&mut cursor) {
        inspecionar_no_ast(child, codigo, proibidos, vistos, out);
    }
}

fn verificar_heuristico(
    codigo: &str,
    pack: &LanguagePack,
    proibidos: &[(String, String)],
) -> Vec<ViolacaoPedagogica> {
    let limpo = heuristic::remover_comentarios_e_strings(codigo, &pack.ccn_heuristico);
    let mut violacoes = Vec::new();
    let mut vistos = HashSet::new();

    for (idx, linha) in limpo.lines().enumerate() {
        let trimmed = linha.trim();
        if trimmed.is_empty() || eh_linha_infraestrutura(trimmed) {
            continue;
        }
        let tokens: HashSet<&str> = trimmed
            .split(|c: char| !c.is_alphanumeric() && c != '_' && c != ':')
            .filter(|t| !t.is_empty())
            .collect();

        for (regra, simbolo) in proibidos {
            if tokens.contains(simbolo.as_str()) {
                registrar_unico(regra, simbolo, idx + 1, trimmed, &mut vistos, &mut violacoes);
            }
        }
    }

    violacoes
}

fn eh_linha_infraestrutura(linha: &str) -> bool {
    linha.starts_with("resultado(")
        || linha.starts_with("iniciar(")
        || linha.starts_with("finalizar(")
        || linha.starts_with("escala(")
        || linha.starts_with("Testar.")
        || linha.contains("BEREMIZ_EVENT")
        || linha.contains("beremiz_sdk")
}

fn registrar_unico(
    regra: &str,
    simbolo: &str,
    linha: usize,
    trecho: &str,
    vistos: &mut HashSet<(String, usize, String)>,
    out: &mut Vec<ViolacaoPedagogica>,
) {
    let chave = (regra.to_string(), linha, simbolo.to_string());
    if vistos.insert(chave) {
        out.push(ViolacaoPedagogica {
            regra: regra.to_string(),
            simbolo: simbolo.to_string(),
            linha,
            trecho: trecho.chars().take(60).collect(),
        });
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::pack::{ComandoDoctor, ComandoExecucao, ConfigCcnHeuristico, ConvencoesPack};
    use std::collections::HashMap;

    fn pack_ts_teste() -> LanguagePack {
        let mut restricoes = HashMap::new();
        restricoes.insert(
            "sem_metodos_prontos_colecao".into(),
            vec!["reduce".into(), "map".into(), "filter".into()],
        );
        LanguagePack {
            id: "typescript".into(),
            nome: "TypeScript".into(),
            tier: "oficial".into(),
            extensoes: vec![".ts".into()],
            gramatica_ccn: "typescript".into(),
            doctor: ComandoDoctor {
                comando: "node".into(),
                args: vec!["--version".into()],
                dica_instalacao: String::new(),
            },
            check: None,
            run: ComandoExecucao {
                comando: "node".into(),
                args: vec![],
                env: HashMap::new(),
                cwd: None,
                criar_dirs: vec![],
            },
            timeout_segundos: 15,
            convencoes: ConvencoesPack::default(),
            restricoes_ast: restricoes,
            ccn_heuristico: ConfigCcnHeuristico::default(),
        }
    }

    #[test]
    fn detecta_reduce_em_codigo_mas_ignora_comentario_e_string() {
        let codigo = r#"
// Não use reduce aqui
export function somar(nums: readonly number[]): number {
  const aviso = "reduce";
  return nums.reduce((a, b) => a + b, 0);
}
"#;
        let pack = pack_ts_teste();
        let violacoes = verificar_codigo(
            codigo,
            &pack,
            &["sem_metodos_prontos_colecao".into()],
        );
        assert_eq!(violacoes.len(), 1);
        assert_eq!(violacoes[0].simbolo, "reduce");
        assert_eq!(violacoes[0].linha, 5);
    }

    #[test]
    fn desliga_lint_no_modo_vida_real() {
        let tmp = tempfile::NamedTempFile::new().unwrap();
        std::fs::write(tmp.path(), "export const f = (a: number[]) => a.reduce((x,y)=>x+y, 0);").unwrap();
        let pack = pack_ts_teste();
        let violacoes = verificar_restricoes(
            tmp.path(),
            &pack,
            &["sem_metodos_prontos_colecao".into()],
            &ModoExercicio::VidaReal,
        );
        assert!(violacoes.is_empty());
    }
}
