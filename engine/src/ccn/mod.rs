pub mod ast;
pub mod heuristic;

use std::collections::HashMap;
use std::path::Path;

use serde::{Deserialize, Serialize};

use crate::pack::ConfigCcnHeuristico;

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum ModoCcn {
    Ast,
    Heuristico,
}

impl ModoCcn {
    pub fn as_str(&self) -> &'static str {
        match self {
            Self::Ast => "ast",
            Self::Heuristico => "heuristico",
        }
    }
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct MedicaoMetodoCcn {
    pub metodo: String,
    pub ccn: Option<usize>,
    pub limite: usize,
    pub status: String,
    pub classificacao: String,
    pub modo: ModoCcn,
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct ResultadoAnaliseCcn {
    pub disponivel: bool,
    pub modo: ModoCcn,
    pub detalhe_falha: Option<String>,
    pub medicoes: Vec<MedicaoMetodoCcn>,
}

pub fn analisar_arquivo(
    arquivo: &Path,
    gramatica: &str,
    metodos: &[String],
    limite: usize,
    config_heuristica: &ConfigCcnHeuristico,
) -> ResultadoAnaliseCcn {
    let modo_previsto = if ast::gramatica_suportada(gramatica) {
        ModoCcn::Ast
    } else {
        ModoCcn::Heuristico
    };

    let codigo = match std::fs::read_to_string(arquivo) {
        Ok(c) => c,
        Err(e) => {
            return ResultadoAnaliseCcn {
                disponivel: false,
                modo: modo_previsto,
                detalhe_falha: Some(format!("arquivo inacessível: {}", e)),
                medicoes: metodos
                    .iter()
                    .map(|m| MedicaoMetodoCcn {
                        metodo: m.clone(),
                        ccn: None,
                        limite,
                        status: "INDISP".to_string(),
                        classificacao: format!("arquivo inacessível ({})", modo_previsto.as_str()),
                        modo: modo_previsto,
                    })
                    .collect(),
            };
        }
    };

    analisar_codigo(&codigo, gramatica, metodos, limite, config_heuristica)
}

pub fn analisar_codigo(
    codigo: &str,
    gramatica: &str,
    metodos: &[String],
    limite: usize,
    config_heuristica: &ConfigCcnHeuristico,
) -> ResultadoAnaliseCcn {
    let (modo, mapa): (ModoCcn, HashMap<String, usize>) = if ast::gramatica_suportada(gramatica) {
        match ast::calcular_ccn_ast(codigo, gramatica) {
            Ok(m) => (ModoCcn::Ast, m),
            Err(_) => (
                ModoCcn::Heuristico,
                heuristic::calcular_ccn_heuristico(codigo, metodos, config_heuristica),
            ),
        }
    } else {
        (
            ModoCcn::Heuristico,
            heuristic::calcular_ccn_heuristico(codigo, metodos, config_heuristica),
        )
    };

    let medicoes = metodos
        .iter()
        .map(|metodo| match mapa.get(metodo).copied() {
            Some(valor) => {
                let proporcao = (valor as f64) / (limite.max(1) as f64);
                let nivel = if proporcao <= 0.4 {
                    "baixa"
                } else if proporcao <= 0.7 {
                    "moderada"
                } else {
                    "alta"
                };
                let status = if valor <= limite { "OK" } else { "ALERTA" };
                MedicaoMetodoCcn {
                    metodo: metodo.clone(),
                    ccn: Some(valor),
                    limite,
                    status: status.to_string(),
                    classificacao: format!("{} ({})", nivel, modo.as_str()),
                    modo,
                }
            }
            None => MedicaoMetodoCcn {
                metodo: metodo.clone(),
                ccn: None,
                limite,
                status: "ERRO".to_string(),
                classificacao: format!("método não encontrado ({})", modo.as_str()),
                modo,
            },
        })
        .collect();

    ResultadoAnaliseCcn {
        disponivel: true,
        modo,
        detalhe_falha: None,
        medicoes,
    }
}
