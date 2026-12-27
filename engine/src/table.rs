use serde::{Deserialize, Serialize};

const RESET: &str = "\x1b[0m";
const VERDE: &str = "\x1b[32m";
const VERMELHO: &str = "\x1b[31m";
const AMARELO: &str = "\x1b[33m";
const CIANO: &str = "\x1b[36m";
const CINZA: &str = "\x1b[90m";

const MAX_LARGURA_NOME: usize = 36;
const MAX_LARGURA_VALOR: usize = 28;
const MAX_LARGURA_DETALHE_SEP: usize = 40;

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

fn limpar_linha(s: &str) -> String {
    s.replace("\r\n", " ").replace(['\n', '\r'], " ")
}

fn truncar_simples(s: &str, max: usize) -> String {
    let limpo = limpar_linha(s);
    let chars: Vec<char> = limpo.chars().collect();
    if chars.len() <= max {
        return limpo;
    }
    if max <= 3 {
        return chars.into_iter().take(max).collect();
    }
    let prefixo: String = chars.into_iter().take(max - 3).collect();
    format!("{}...", prefixo.trim_end())
}

fn truncar_valor(s: &str, max: usize) -> String {
    let limpo = limpar_linha(s);
    let chars: Vec<char> = limpo.chars().collect();
    if chars.len() <= max {
        return limpo;
    }
    if max <= 10 {
        return truncar_simples(&limpo, max);
    }

    let tem_delimitadores = matches!(
        (chars.first().copied(), chars.last().copied()),
        (Some('['), Some(']'))
            | (Some('('), Some(')'))
            | (Some('{'), Some('}'))
            | (Some('"'), Some('"'))
            | (Some('\''), Some('\''))
    );

    if tem_delimitadores {
        let sufixo_len = 6usize;
        let miolo = " ... ";
        let prefixo_len = max.saturating_sub(sufixo_len + miolo.len());
        let prefixo: String = chars.iter().take(prefixo_len).collect();
        let sufixo: String = chars[chars.len() - sufixo_len..].iter().collect();
        format!("{}{}{}", prefixo.trim_end(), miolo, sufixo.trim_start())
    } else {
        truncar_simples(&limpo, max)
    }
}

pub fn renderizar_tabela(linhas: &[LinhaTabela], usar_cor: bool) -> String {
    let mut largura_nome = 25usize;
    let mut largura_valor = 8usize;
    let mut largura_detalhe = 8usize;

    let linhas_curtas: Vec<(String, String, String, String)> = linhas
        .iter()
        .map(|l| {
            let nome = truncar_simples(&l.nome, MAX_LARGURA_NOME);
            let obtido = truncar_valor(&l.obtido, MAX_LARGURA_VALOR);
            let esperado = truncar_valor(&l.esperado, MAX_LARGURA_VALOR);
            let detalhe = limpar_linha(&l.detalhe);

            largura_nome = largura_nome.max(largura_visivel(&nome));
            largura_valor = largura_valor
                .max(largura_visivel(&obtido))
                .max(largura_visivel(&esperado));
            largura_detalhe = largura_detalhe
                .max(largura_visivel(&detalhe).min(MAX_LARGURA_DETALHE_SEP));

            (nome, obtido, esperado, detalhe)
        })
        .collect();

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
    let mut falhas_truncadas: Vec<(&str, &str, &str)> = Vec::new();

    for (l, (nome, obtido, esperado, detalhe)) in linhas.iter().zip(linhas_curtas.iter()) {
        if tipo_anterior == Some(TipoLinha::Teste) && l.tipo != TipoLinha::Teste {
            saida.push(colorir(&separador, CINZA, usar_cor));
        }

        if l.tipo == TipoLinha::Teste
            && l.status == "FAIL"
            && (obtido != &l.obtido || esperado != &l.esperado)
        {
            falhas_truncadas.push((&l.nome, &l.obtido, &l.esperado));
        }

        let status_padded = pad_direita(&l.status, 6);
        let status_fmt = colorir(&status_padded, cor_do_status(&l.status), usar_cor);

        let obtido_padded = pad_esquerda(obtido, largura_valor);
        let obtido_fmt = if obtido == "-" {
            colorir(&obtido_padded, CINZA, usar_cor)
        } else {
            obtido_padded
        };

        let esperado_fmt = colorir(&pad_esquerda(esperado, largura_valor), CINZA, usar_cor);
        let detalhe_fmt = if detalhe == "-" {
            colorir(detalhe, CINZA, usar_cor)
        } else {
            detalhe.clone()
        };

        saida.push(format!(
            "  {}  {}  {}  {}  {}  {}",
            pad_direita(l.tipo.as_str(), 6),
            status_fmt,
            pad_direita(nome, largura_nome),
            obtido_fmt,
            esperado_fmt,
            detalhe_fmt
        ));
        tipo_anterior = Some(l.tipo);
    }

    if !falhas_truncadas.is_empty() {
        saida.push(String::new());
        saida.push(colorir("  Detalhes de falhas com saida longa:", AMARELO, usar_cor));
        for (caso, obtido, esperado) in falhas_truncadas {
            saida.push(format!("  - {}", caso));
            saida.push(format!("      obtido:   {}", obtido));
            saida.push(format!("      esperado: {}", esperado));
        }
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

    #[test]
    fn trunca_listas_longas_na_tabela_e_exibe_completo_quando_falha() {
        let lista_longa = format!(
            "[{}]",
            (0..50).map(|n| n.to_string()).collect::<Vec<_>>().join(", ")
        );
        let linhas_pass = vec![LinhaTabela::teste(
            true,
            "cem valores".into(),
            lista_longa.clone(),
            lista_longa.clone(),
        )];
        let out_pass = renderizar_tabela(&linhas_pass, false);
        assert!(out_pass.contains("..."));
        assert!(!out_pass.contains("Detalhes de falhas"));
        for linha in out_pass.lines() {
            assert!(linha.chars().count() < 130, "linha larga demais: {}", linha);
        }

        let linhas_fail = vec![LinhaTabela::teste(
            false,
            "cem valores".into(),
            "[]".into(),
            lista_longa.clone(),
        )];
        let out_fail = renderizar_tabela(&linhas_fail, false);
        assert!(out_fail.contains("Detalhes de falhas com saida longa:"));
        assert!(out_fail.contains(&lista_longa));
    }
}
