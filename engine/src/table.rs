use serde::{Deserialize, Serialize};

const RESET: &str = "\x1b[0m";
const VERDE: &str = "\x1b[32m";
const VERMELHO: &str = "\x1b[31m";
const AMARELO: &str = "\x1b[33m";
const CIANO: &str = "\x1b[36m";
const CINZA: &str = "\x1b[90m";

#[derive(Debug, Clone, Copy, PartialEq, Eq, Serialize, Deserialize)]
pub enum TipoLinha {
    #[serde(rename = "TESTE")]
    Teste,
    #[serde(rename = "RESUMO")]
    Resumo,
    #[serde(rename = "CCN")]
    Ccn,
    #[serde(rename = "REGRA")]
    Regra,
    #[serde(rename = "ESCALA")]
    Escala,
}

impl TipoLinha {
    pub fn as_str(&self) -> &'static str {
        match self {
            Self::Teste => "TESTE",
            Self::Resumo => "RESUMO",
            Self::Ccn => "CCN",
            Self::Regra => "REGRA",
            Self::Escala => "ESCALA",
        }
    }
}

#[derive(Debug, Clone, PartialEq, Eq, Serialize, Deserialize)]
pub struct LinhaTabela {
    pub tipo: TipoLinha,
    pub status: String,
    pub nome: String,
    pub obtido: String,
    pub esperado: String,
    pub detalhe: String,
}

impl LinhaTabela {
    pub fn teste(passou: bool, caso: String, obtido: String, esperado: String) -> Self {
        Self {
            tipo: TipoLinha::Teste,
            status: if passou { "PASS" } else { "FAIL" }.to_string(),
            nome: caso,
            obtido,
            esperado,
            detalhe: "-".to_string(),
        }
    }

    pub fn resumo(passou: bool, obtido: String, esperado: String, detalhe: String) -> Self {
        Self {
            tipo: TipoLinha::Resumo,
            status: if passou { "PASS" } else { "FAIL" }.to_string(),
            nome: "total".to_string(),
            obtido,
            esperado,
            detalhe,
        }
    }

    pub fn ccn(
        status: &str,
        metodo: String,
        obtido: String,
        esperado: String,
        detalhe: String,
    ) -> Self {
        Self {
            tipo: TipoLinha::Ccn,
            status: status.to_string(),
            nome: metodo,
            obtido,
            esperado,
            detalhe,
        }
    }

    pub fn regra(regra: String, linha: usize, trecho: String) -> Self {
        Self {
            tipo: TipoLinha::Regra,
            status: "ALERTA".to_string(),
            nome: regra,
            obtido: format!("L{}", linha),
            esperado: "proibido".to_string(),
            detalhe: trecho,
        }
    }

    pub fn escala(rotulo: String, detalhe: String) -> Self {
        Self {
            tipo: TipoLinha::Escala,
            status: "INFO".to_string(),
            nome: "crescimento".to_string(),
            obtido: rotulo,
            esperado: "-".to_string(),
            detalhe,
        }
    }
}

fn colorir(texto: &str, cor: &str, usar_cor: bool) -> String {
    if usar_cor {
        format!("{}{}{}", cor, texto, RESET)
    } else {
        texto.to_string()
    }
}

fn cor_do_status(status: &str) -> &'static str {
    match status {
        "PASS" | "OK" => VERDE,
        "FAIL" | "ERRO" => VERMELHO,
        "ALERTA" => AMARELO,
        "INFO" => CIANO,
        _ => CINZA,
    }
}

fn largura_visivel(s: &str) -> usize {
    s.chars().count()
}

fn pad_direita(s: &str, largura: usize) -> String {
    let atual = largura_visivel(s);
    if atual >= largura {
        s.to_string()
    } else {
        format!("{}{}", s, " ".repeat(largura - atual))
    }
}

fn pad_esquerda(s: &str, largura: usize) -> String {
    let atual = largura_visivel(s);
    if atual >= largura {
        s.to_string()
    } else {
        format!("{}{}", " ".repeat(largura - atual), s)
    }
}

pub fn renderizar_tabela(linhas: &[LinhaTabela], usar_cor: bool) -> String {
    let mut largura_nome = 25usize;
    let mut largura_valor = 8usize;
    let mut largura_detalhe = 8usize;

    for l in linhas {
        largura_nome = largura_nome.max(largura_visivel(&l.nome));
        largura_valor = largura_valor
            .max(largura_visivel(&l.obtido))
            .max(largura_visivel(&l.esperado));
        largura_detalhe = largura_detalhe.max(largura_visivel(&l.detalhe));
    }

    let mut saida = Vec::new();
    saida.push(String::new());
    saida.push(format!(
        "  {}  {}  {}  {}  {}  {}",
        pad_direita("Tipo", 6),
        pad_direita("Status", 6),
        pad_direita("Caso / Metodo", largura_nome),
        pad_esquerda("Obtido", largura_valor),
        pad_esquerda("Esperado", largura_valor),
        "Detalhe"
    ));
    let separador = format!(
        "  ------  ------  {}  {}  {}  {}",
        "-".repeat(largura_nome),
        "-".repeat(largura_valor),
        "-".repeat(largura_valor),
        "-".repeat(largura_detalhe)
    );
    saida.push(separador.clone());

    let mut tipo_anterior: Option<TipoLinha> = None;
    for l in linhas {
        if tipo_anterior == Some(TipoLinha::Teste) && l.tipo != TipoLinha::Teste {
            saida.push(colorir(&separador, CINZA, usar_cor));
        }

        let status_padded = pad_direita(&l.status, 6);
        let status_fmt = colorir(&status_padded, cor_do_status(&l.status), usar_cor);

        let obtido_padded = pad_esquerda(&l.obtido, largura_valor);
        let obtido_fmt = if l.obtido == "-" {
            colorir(&obtido_padded, CINZA, usar_cor)
        } else {
            obtido_padded
        };

        let esperado_fmt = colorir(&pad_esquerda(&l.esperado, largura_valor), CINZA, usar_cor);
        let detalhe_fmt = if l.detalhe == "-" {
            colorir(&l.detalhe, CINZA, usar_cor)
        } else {
            l.detalhe.clone()
        };

        saida.push(format!(
            "  {}  {}  {}  {}  {}  {}",
            pad_direita(l.tipo.as_str(), 6),
            status_fmt,
            pad_direita(&l.nome, largura_nome),
            obtido_fmt,
            esperado_fmt,
            detalhe_fmt
        ));
        tipo_anterior = Some(l.tipo);
    }

    saida.push(String::new());
    saida.join("\n")
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn renderiza_tabela_sem_cor_com_separador_entre_teste_e_resumo() {
        let linhas = vec![
            LinhaTabela::teste(true, "array comum".into(), "15".into(), "15".into()),
            LinhaTabela::resumo(true, "1/1".into(), "1/1".into(), "todos passaram".into()),
            LinhaTabela::ccn("OK", "somar".into(), "2".into(), "<= 3".into(), "moderada (ast)".into()),
        ];

        let out = renderizar_tabela(&linhas, false);
        assert!(out.contains("Caso / Metodo"));
        assert!(out.contains("TESTE   PASS    array comum"));
        assert!(out.contains("RESUMO  PASS    total"));
        assert!(out.contains("CCN     OK      somar"));
        assert!(!out.contains("\x1b["));
    }

    #[test]
    fn aplica_cores_quando_habilitado() {
        let linhas = vec![LinhaTabela::teste(false, "caso".into(), "1".into(), "2".into())];
        let out = renderizar_tabela(&linhas, true);
        assert!(out.contains(VERMELHO));
    }
}
