use serde::{Deserialize, Serialize};

pub const PREFIXO_EVENTO: &str = "BEREMIZ_EVENT ";

#[derive(Debug, Clone, Default, PartialEq, Eq, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum ModoExercicio {
    #[default]
    Fundamentos,
    VidaReal,
}

impl ModoExercicio {
    pub fn as_str(&self) -> &'static str {
        match self {
            Self::Fundamentos => "fundamentos",
            Self::VidaReal => "vida_real",
        }
    }
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
#[serde(tag = "tipo", rename_all = "snake_case")]
pub enum EventoProtocolo {
    Inicio {
        arquivo: String,
        #[serde(default = "limite_padrao")]
        limite_ccn: usize,
        #[serde(default)]
        metodos: Vec<String>,
        #[serde(default)]
        modo: ModoExercicio,
    },
    Teste {
        caso: String,
        esperado: String,
        obtido: String,
        passou: bool,
        #[serde(default)]
        duracao_ns: u64,
    },
    Escala {
        caso: String,
        n: u64,
        duracao_ns: u64,
    },
    Fim,
}

fn limite_padrao() -> usize {
    10
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
pub struct CasoTeste {
    pub caso: String,
    pub esperado: String,
    pub obtido: String,
    pub passou: bool,
    pub duracao_ns: u64,
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
pub struct PontoEscala {
    pub caso: String,
    pub n: u64,
    pub duracao_ns: u64,
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
pub struct SessaoParseada {
    pub arquivo: Option<String>,
    pub limite_ccn: usize,
    pub metodos: Vec<String>,
    pub modo: ModoExercicio,
    pub testes: Vec<CasoTeste>,
    pub escalas: Vec<PontoEscala>,
    pub finalizada: bool,
    pub linhas_debug: Vec<String>,
    pub erros_protocolo: Vec<String>,
}

impl SessaoParseada {
    pub fn parsear_stdout(stdout: &str) -> Self {
        let mut sessao = Self {
            arquivo: None,
            limite_ccn: limite_padrao(),
            metodos: Vec::new(),
            modo: ModoExercicio::Fundamentos,
            testes: Vec::new(),
            escalas: Vec::new(),
            finalizada: false,
            linhas_debug: Vec::new(),
            erros_protocolo: Vec::new(),
        };

        for (idx, linha) in stdout.lines().enumerate() {
            let limpa = linha.trim_end_matches('\r');
            if let Some(pos) = limpa.find(PREFIXO_EVENTO) {
                let antes = limpa[..pos].trim();
                if !antes.is_empty() {
                    sessao.linhas_debug.push(antes.to_string());
                }
                let json_str = &limpa[pos + PREFIXO_EVENTO.len()..];
                match serde_json::from_str::<EventoProtocolo>(json_str) {
                    Ok(EventoProtocolo::Inicio {
                        arquivo,
                        limite_ccn,
                        metodos,
                        modo,
                    }) => {
                        sessao.arquivo = Some(arquivo);
                        sessao.limite_ccn = limite_ccn.max(1);
                        sessao.metodos = metodos;
                        sessao.modo = modo;
                    }
                    Ok(EventoProtocolo::Teste {
                        caso,
                        esperado,
                        obtido,
                        passou,
                        duracao_ns,
                    }) => {
                        sessao.testes.push(CasoTeste {
                            caso,
                            esperado,
                            obtido,
                            passou,
                            duracao_ns,
                        });
                    }
                    Ok(EventoProtocolo::Escala {
                        caso,
                        n,
                        duracao_ns,
                    }) => {
                        sessao.escalas.push(PontoEscala {
                            caso,
                            n,
                            duracao_ns,
                        });
                    }
                    Ok(EventoProtocolo::Fim) => {
                        sessao.finalizada = true;
                    }
                    Err(err) => {
                        sessao.erros_protocolo.push(format!(
                            "linha {}: JSON inválido em BEREMIZ_EVENT: {}",
                            idx + 1,
                            err
                        ));
                    }
                }
            } else if !limpa.trim().is_empty() {
                sessao.linhas_debug.push(limpa.to_string());
            }
        }

        sessao
    }

    pub fn total_testes(&self) -> usize {
        self.testes.len()
    }

    pub fn total_falhas(&self) -> usize {
        self.testes.iter().filter(|t| !t.passou).count()
    }

    pub fn todos_passaram(&self) -> bool {
        !self.testes.is_empty() && self.total_falhas() == 0 && self.erros_protocolo.is_empty()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn parseia_sessao_completa_com_debug_e_escala() {
        let stdout = [
            "debug do aluno: valor=42",
            r#"BEREMIZ_EVENT {"tipo":"inicio","arquivo":"ex01.py","limite_ccn":3,"metodos":["somar"],"modo":"fundamentos"}"#,
            r#"BEREMIZ_EVENT {"tipo":"teste","caso":"array comum","esperado":"15","obtido":"15","passou":true,"duracao_ns":1200}"#,
            r#"BEREMIZ_EVENT {"tipo":"teste","caso":"array vazio","esperado":"0","obtido":"0","passou":true,"duracao_ns":400}"#,
            r#"BEREMIZ_EVENT {"tipo":"escala","caso":"n=100","n":100,"duracao_ns":5000}"#,
            r#"BEREMIZ_EVENT {"tipo":"escala","caso":"n=1000","n":1000,"duracao_ns":50000}"#,
            r#"BEREMIZ_EVENT {"tipo":"fim"}"#,
        ]
        .join("\n");

        let sessao = SessaoParseada::parsear_stdout(&stdout);

        assert_eq!(sessao.arquivo.as_deref(), Some("ex01.py"));
        assert_eq!(sessao.limite_ccn, 3);
        assert_eq!(sessao.metodos, vec!["somar"]);
        assert_eq!(sessao.modo, ModoExercicio::Fundamentos);
        assert_eq!(sessao.total_testes(), 2);
        assert_eq!(sessao.total_falhas(), 0);
        assert!(sessao.todos_passaram());
        assert!(sessao.finalizada);
        assert_eq!(sessao.escalas.len(), 2);
        assert_eq!(sessao.linhas_debug, vec!["debug do aluno: valor=42"]);
    }

    #[test]
    fn reporta_erro_de_json_invalido_sem_panico() {
        let stdout = "BEREMIZ_EVENT {invalido}\n";
        let sessao = SessaoParseada::parsear_stdout(stdout);

        assert_eq!(sessao.erros_protocolo.len(), 1);
        assert!(!sessao.todos_passaram());
    }

    #[test]
    fn reconhece_modo_vida_real() {
        let stdout = r#"BEREMIZ_EVENT {"tipo":"inicio","arquivo":"p01.ts","limite_ccn":4,"metodos":["total"],"modo":"vida_real"}"#;
        let sessao = SessaoParseada::parsear_stdout(stdout);
        assert_eq!(sessao.modo, ModoExercicio::VidaReal);
    }

    #[test]
    fn reconhece_evento_mesmo_apos_print_sem_quebra_de_linha() {
        let stdout = concat!(
            "debug sem quebra: BEREMIZ_EVENT {\"tipo\":\"inicio\",\"arquivo\":\"ex01.py\",\"limite_ccn\":3,\"metodos\":[\"f\"],\"modo\":\"fundamentos\"}\n",
            "x=1 BEREMIZ_EVENT {\"tipo\":\"teste\",\"caso\":\"c1\",\"esperado\":\"1\",\"obtido\":\"1\",\"passou\":true,\"duracao_ns\":0}\n",
            "BEREMIZ_EVENT {\"tipo\":\"fim\"}\n"
        );
        let sessao = SessaoParseada::parsear_stdout(stdout);

        assert!(sessao.todos_passaram());
        assert!(sessao.finalizada);
        assert_eq!(sessao.total_testes(), 1);
        assert_eq!(sessao.linhas_debug, vec!["debug sem quebra:", "x=1"]);
    }
}
