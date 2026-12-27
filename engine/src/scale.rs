use serde::{Deserialize, Serialize};

use crate::protocol::PontoEscala;

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
#[serde(rename_all = "snake_case")]
pub enum ClassificacaoEscala {
    ConstanteOuLog,
    Linear,
    NLogN,
    PossivelQuadratico,
    Insuficiente,
}

impl ClassificacaoEscala {
    pub fn rotulo(&self) -> &'static str {
        match self {
            Self::ConstanteOuLog => "O(1) / O(log n)",
            Self::Linear => "O(n)",
            Self::NLogN => "O(n log n)",
            Self::PossivelQuadratico => "possível O(n²)+",
            Self::Insuficiente => "amostra insuficiente",
        }
    }
}

fn formatar_duracao_ns(ns: u64) -> String {
    if ns >= 1_000_000_000 {
        format!("{:.2}s", (ns as f64) / 1_000_000_000.0)
    } else if ns >= 1_000_000 {
        format!("{:.2}ms", (ns as f64) / 1_000_000.0)
    } else if ns >= 1_000 {
        format!("{:.1}us", (ns as f64) / 1_000.0)
    } else {
        format!("{}ns", ns)
    }
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
pub struct ObservacaoEscala {
    pub classificacao: ClassificacaoEscala,
    pub razao_tempo: Option<f64>,
    pub razao_n: Option<f64>,
    pub expoente_estimado: Option<f64>,
    pub detalhe: String,
    pub bloqueante: bool,
}

/// Analisa crescimento empírico de tempo entre o menor e o maior N medidos.
/// Nunca é bloqueante — serve apenas como sinal informativo para o Revisor e o aluno.
pub fn observar_escala(pontos: &[PontoEscala]) -> Option<ObservacaoEscala> {
    if pontos.is_empty() {
        return None;
    }

    let mut validos: Vec<&PontoEscala> = pontos
        .iter()
        .filter(|p| p.n > 0 && p.duracao_ns > 0)
        .collect();
    validos.sort_by_key(|p| p.n);

    if validos.len() < 2 {
        return Some(ObservacaoEscala {
            classificacao: ClassificacaoEscala::Insuficiente,
            razao_tempo: None,
            razao_n: None,
            expoente_estimado: None,
            detalhe: "menos de dois pontos de escala válidos (não bloqueante)".to_string(),
            bloqueante: false,
        });
    }

    let menor = validos[0];
    let maior = validos[validos.len() - 1];

    if maior.n <= menor.n {
        return Some(ObservacaoEscala {
            classificacao: ClassificacaoEscala::Insuficiente,
            razao_tempo: None,
            razao_n: None,
            expoente_estimado: None,
            detalhe: "tamanhos N iguais (não bloqueante)".to_string(),
            bloqueante: false,
        });
    }

    let razao_n = (maior.n as f64) / (menor.n as f64);
    let razao_t = (maior.duracao_ns as f64) / (menor.duracao_ns as f64);
    let t_menor = formatar_duracao_ns(menor.duracao_ns);
    let t_maior = formatar_duracao_ns(maior.duracao_ns);

    // Se o tempo total no maior N for muito pequeno (< 20us), jitter de relógio domina.
    if maior.duracao_ns < 20_000 {
        return Some(ObservacaoEscala {
            classificacao: ClassificacaoEscala::ConstanteOuLog,
            razao_tempo: Some(razao_t),
            razao_n: Some(razao_n),
            expoente_estimado: None,
            detalhe: format!(
                "n={} ({}) -> n={} ({}) | muito rapido (nao bloqueante)",
                menor.n, t_menor, maior.n, t_maior
            ),
            bloqueante: false,
        });
    }

    let expoente = if razao_t <= 1.0 {
        0.0
    } else {
        razao_t.ln() / razao_n.ln()
    };

    let classificacao = if expoente >= 1.65 {
        ClassificacaoEscala::PossivelQuadratico
    } else if expoente >= 1.35 {
        ClassificacaoEscala::NLogN
    } else if expoente >= 0.45 {
        ClassificacaoEscala::Linear
    } else {
        ClassificacaoEscala::ConstanteOuLog
    };

    let detalhe = format!(
        "n={} ({}) -> n={} ({}) | {:.1}x em {:.1}x | ~{:.2} (nao bloqueante)",
        menor.n, t_menor, maior.n, t_maior, razao_t, razao_n, expoente
    );

    Some(ObservacaoEscala {
        classificacao,
        razao_tempo: Some(razao_t),
        razao_n: Some(razao_n),
        expoente_estimado: Some(expoente),
        detalhe,
        bloqueante: false,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn retorna_none_sem_pontos() {
        assert!(observar_escala(&[]).is_none());
    }

    #[test]
    fn identifica_constante_ou_logaritmico() {
        let pontos = vec![
            PontoEscala { caso: "n=1000".into(), n: 1000, duracao_ns: 30_000 },
            PontoEscala { caso: "n=100000".into(), n: 100_000, duracao_ns: 50_000 },
        ];
        let obs = observar_escala(&pontos).unwrap();
        assert_eq!(obs.classificacao, ClassificacaoEscala::ConstanteOuLog);
        assert!(!obs.bloqueante);
    }

    #[test]
    fn identifica_crescimento_linear() {
        let pontos = vec![
            PontoEscala { caso: "n=100".into(), n: 100, duracao_ns: 50_000 },
            PontoEscala { caso: "n=1000".into(), n: 1000, duracao_ns: 510_000 },
            PontoEscala { caso: "n=10000".into(), n: 10000, duracao_ns: 5_000_000 },
        ];
        let obs = observar_escala(&pontos).unwrap();
        assert_eq!(obs.classificacao, ClassificacaoEscala::Linear);
        assert!(obs.detalhe.contains("5.00ms"));
        assert!(!obs.bloqueante);
    }

    #[test]
    fn identifica_possivel_quadratico_sem_bloquear() {
        let pontos = vec![
            PontoEscala { caso: "n=100".into(), n: 100, duracao_ns: 100_000 },
            PontoEscala { caso: "n=1000".into(), n: 1000, duracao_ns: 10_000_000 },
        ];
        let obs = observar_escala(&pontos).unwrap();
        assert_eq!(obs.classificacao, ClassificacaoEscala::PossivelQuadratico);
        assert!(!obs.bloqueante);
    }
}
