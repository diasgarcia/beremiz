use std::collections::BTreeMap;
use std::path::{Path, PathBuf};
use std::process::Command;

use serde::{Deserialize, Serialize};

use crate::protocol::ModoExercicio;

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct EstadoGlobal {
    pub versao_schema: u32,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub versao_plataforma: Option<String>,
    pub trilha_ativa: Option<String>,
    #[serde(default)]
    pub trilhas: BTreeMap<String, EstadoTrilha>,
}

impl Default for EstadoGlobal {
    fn default() -> Self {
        Self {
            versao_schema: 1,
            versao_plataforma: None,
            trilha_ativa: None,
            trilhas: BTreeMap::new(),
        }
    }
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct EstadoTrilha {
    pub linguagem: String,
    pub tier: String,
    pub modulo_atual: String,
    #[serde(default)]
    pub modo_atual: ModoExercicio,
    pub exercicio_atual: Option<ExercicioAtual>,
    #[serde(default)]
    pub modulos_concluidos: Vec<String>,
    #[serde(default)]
    pub competencias_dominadas: BTreeMap<String, Vec<String>>,
    #[serde(default)]
    pub bosses_vencidos: BTreeMap<String, Vec<u32>>,
    #[serde(default)]
    pub vida_real_concluidos: BTreeMap<String, Vec<String>>,
    #[serde(default)]
    pub historico: Vec<EntradaHistorico>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ExercicioAtual {
    pub titulo: String,
    pub arquivo: String,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub arquivo_teste: Option<String>,
    pub funcao: String,
    pub status: String,
    #[serde(default)]
    pub modo: ModoExercicio,
    #[serde(default)]
    pub competencias_alvo: Vec<String>,
    #[serde(default)]
    pub boss_leetcode: Option<u32>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct EntradaHistorico {
    pub data: String,
    pub modulo: String,
    pub exercicio: String,
    pub modo: String,
    pub status: String,
    #[serde(default)]
    pub observacoes: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct Roadmap {
    pub versao_schema: u32,
    pub modulos: Vec<ResumoModulo>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ResumoModulo {
    pub numero: u32,
    pub id: String,
    pub slug: String,
    pub nome: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ModuloCurriculo {
    pub id: String,
    pub numero: u32,
    pub slug: String,
    pub nome: String,
    #[serde(default)]
    pub enigma_abertura: String,
    #[serde(default)]
    pub pre_requisitos: Vec<String>,
    #[serde(default)]
    pub restricoes_abstratas: Vec<String>,
    #[serde(default)]
    pub competencias: Vec<CompetenciaCurriculo>,
    #[serde(default)]
    pub casos_extremos_obrigatorios: Vec<String>,
    #[serde(default)]
    pub bosses_leetcode: Vec<BossLeetCode>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct CompetenciaCurriculo {
    pub id: String,
    pub nome: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct BossLeetCode {
    pub numero: u32,
    pub titulo: String,
    pub dificuldade: String,
    #[serde(default)]
    pub competencias_exigidas: Vec<String>,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct RelatorioStatus {
    pub configurado: bool,
    pub trilha_ativa: Option<String>,
    pub linguagem: Option<String>,
    pub modulo_atual: Option<String>,
    pub modo_atual: Option<String>,
    pub arquivo_atual: Option<String>,
    pub arquivo_existe: bool,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub arquivo_teste_atual: Option<String>,
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub arquivo_teste_existe: Option<bool>,
    pub branch_atual: Option<String>,
    pub branch_esperada: Option<String>,
    pub branch_valida: Option<bool>,
    pub inconsistencias: Vec<String>,
}

pub fn caminho_estado(root: &Path) -> PathBuf {
    root.join(".beremiz").join("estado.json")
}

pub fn carregar_estado(root: &Path) -> Result<EstadoGlobal, String> {
    let path = caminho_estado(root);
    if !path.is_file() {
        return Ok(EstadoGlobal::default());
    }
    let conteudo = std::fs::read_to_string(&path)
        .map_err(|e| format!("erro ao ler {}: {}", path.display(), e))?;
    serde_json::from_str(&conteudo)
        .map_err(|e| format!("estado.json inválido: {}", e))
}

pub fn salvar_estado(root: &Path, estado: &EstadoGlobal) -> Result<(), String> {
    let path = caminho_estado(root);
    if let Some(parent) = path.parent() {
        std::fs::create_dir_all(parent)
            .map_err(|e| format!("erro ao criar diretório {}: {}", parent.display(), e))?;
    }
    let json = serde_json::to_string_pretty(estado)
        .map_err(|e| format!("erro ao serializar estado: {}", e))?;
    std::fs::write(&path, format!("{}\n", json))
        .map_err(|e| format!("erro ao escrever {}: {}", path.display(), e))
}

pub fn carregar_roadmap(root: &Path) -> Result<Roadmap, String> {
    let path = root.join(".beremiz").join("curriculo").join("roadmap.json");
    let conteudo = std::fs::read_to_string(&path)
        .map_err(|e| format!("erro ao ler {}: {}", path.display(), e))?;
    serde_json::from_str(&conteudo)
        .map_err(|e| format!("roadmap.json inválido: {}", e))
}

pub fn carregar_modulo(root: &Path, modulo_id: &str) -> Result<ModuloCurriculo, String> {
    let path = root
        .join(".beremiz")
        .join("curriculo")
        .join("modulos")
        .join(format!("{}.json", modulo_id));
    let conteudo = std::fs::read_to_string(&path)
        .map_err(|e| format!("erro ao ler {}: {}", path.display(), e))?;
    serde_json::from_str(&conteudo)
        .map_err(|e| format!("módulo '{}' inválido: {}", modulo_id, e))
}

pub fn branch_git_atual(root: &Path) -> Option<String> {
    let out = Command::new("git")
        .args(["branch", "--show-current"])
        .current_dir(root)
        .output()
        .ok()?;
    if !out.status.success() {
        return None;
    }
    let nome = String::from_utf8_lossy(&out.stdout).trim().to_string();
    if nome.is_empty() { None } else { Some(nome) }
}

pub fn derivar_branch_esperada(root: &Path, lang: &str, modulo_id: &str) -> String {
    if let Ok(roadmap) = carregar_roadmap(root) {
        if let Some(m) = roadmap.modulos.iter().find(|m| m.id == modulo_id) {
            return format!("trilha/{}/modulo-{:02}-{}", lang, m.numero, m.slug);
        }
    }
    format!("trilha/{}/modulo-{}", lang, modulo_id.replace('_', "-"))
}

pub fn gerar_progresso_markdown(root: &Path, estado: &EstadoGlobal) -> String {
    let mut md = String::new();
    md.push_str("# Progresso — Beremiz\n\n");
    md.push_str("> Arquivo sincronizado automaticamente a partir de `.beremiz/estado.json`.\n\n");

    let Some(ativa) = &estado.trilha_ativa else {
        md.push_str("## Estado atual\n\n");
        md.push_str("- Status: aguardando-configuracao\n");
        md.push_str("- Trilha ativa: nenhuma\n");
        md.push_str("- Próximo passo: iniciar conversa com o Beremiz (ou acionar a skill `continuar`) para escolher a linguagem da sua trilha.\n");
        return md;
    };

    let Some(trilha) = estado.trilhas.get(ativa) else {
        md.push_str("## Estado atual\n\n");
        md.push_str(&format!("- Trilha ativa: `{}` (não encontrada em `estado.json`)\n", ativa));
        return md;
    };

    let roadmap = carregar_roadmap(root).ok();
    let modulo_info = carregar_modulo(root, &trilha.modulo_atual).ok();
    let nome_modulo = modulo_info
        .as_ref()
        .map(|m| format!("{:02} — {}", m.numero, m.nome))
        .unwrap_or_else(|| trilha.modulo_atual.clone());

    md.push_str("## Estado atual\n\n");
    md.push_str(&format!("- Trilha ativa: `{}` ({})\n", trilha.linguagem, trilha.tier));
    md.push_str(&format!("- Módulo atual: {}\n", nome_modulo));
    md.push_str(&format!("- Modo atual: {}\n", trilha.modo_atual.as_str()));
    md.push_str(&format!(
        "- Branch esperada: `{}`\n",
        derivar_branch_esperada(root, &trilha.linguagem, &trilha.modulo_atual)
    ));

    if let Some(ex) = &trilha.exercicio_atual {
        md.push_str(&format!("- Exercício atual: {}\n", ex.titulo));
        md.push_str(&format!("- Arquivo atual: `{}`\n", ex.arquivo));
        if let Some(ref arq_teste) = ex.arquivo_teste {
            md.push_str(&format!("- Arquivo de teste: `{}`\n", arq_teste));
        }
        md.push_str(&format!("- Função atual: `{}`\n", ex.funcao));
        md.push_str(&format!("- Status: {}\n", ex.status));
    } else {
        md.push_str("- Exercício atual: nenhum (aguardando criação do próximo exercício)\n");
        md.push_str("- Status: aguardando_proximo_exercicio\n");
    }

    // Competências do módulo atual
    if let Some(mod_cur) = &modulo_info {
        let dominadas = trilha
            .competencias_dominadas
            .get(&trilha.modulo_atual)
            .cloned()
            .unwrap_or_default();
        let bosses = trilha
            .bosses_vencidos
            .get(&trilha.modulo_atual)
            .cloned()
            .unwrap_or_default();

        md.push_str(&format!(
            "\n## Competências do módulo ({}/{})\n\n",
            dominadas.len(),
            mod_cur.competencias.len()
        ));
        for comp in &mod_cur.competencias {
            let mark = if dominadas.contains(&comp.id) { "x" } else { " " };
            md.push_str(&format!("- [{}] `{}` — {}\n", mark, comp.id, comp.nome));
        }

        if !mod_cur.bosses_leetcode.is_empty() {
            md.push_str(&format!(
                "\n## Bosses LeetCode do módulo ({}/{})\n\n",
                bosses.len(),
                mod_cur.bosses_leetcode.len()
            ));
            for boss in &mod_cur.bosses_leetcode {
                let mark = if bosses.contains(&boss.numero) { "x" } else { " " };
                md.push_str(&format!(
                    "- [{}] #{} — {} ({})\n",
                    mark, boss.numero, boss.titulo, boss.dificuldade
                ));
            }
        }
    }

    // Módulos do roadmap
    if let Some(rm) = &roadmap {
        md.push_str("\n## Módulos\n\n");
        for m in &rm.modulos {
            let concluido = trilha.modulos_concluidos.contains(&m.id);
            let mark = if concluido { "x" } else { " " };
            let vida_real_qtd = trilha
                .vida_real_concluidos
                .get(&m.id)
                .map(|v| v.len())
                .unwrap_or(0);
            let sufixo = if vida_real_qtd > 0 {
                format!(" *(Vida Real: {} concluída(s))*", vida_real_qtd)
            } else {
                String::new()
            };
            md.push_str(&format!("- [{}] {:02} — {}{}\n", mark, m.numero, m.nome, sufixo));
        }
    }

    // Outras trilhas (poliglota)
    if estado.trilhas.len() > 1 {
        md.push_str("\n## Trilhas Poliglota\n\n");
        for (id, t) in &estado.trilhas {
            let ativa_tag = if id == ativa { " **(ativa)**" } else { "" };
            md.push_str(&format!(
                "- `{}` ({}): {} módulo(s) concluído(s), módulo atual `{}`{}\n",
                id,
                t.tier,
                t.modulos_concluidos.len(),
                t.modulo_atual,
                ativa_tag
            ));
        }
    }

    // Histórico
    if !trilha.historico.is_empty() {
        md.push_str("\n## Histórico\n\n");
        md.push_str("| Data | Módulo | Exercício | Modo | Status | Observações |\n");
        md.push_str("|---|---|---|---|---|---|\n");
        for h in &trilha.historico {
            md.push_str(&format!(
                "| {} | {} | {} | {} | {} | {} |\n",
                h.data, h.modulo, h.exercicio, h.modo, h.status, h.observacoes
            ));
        }
    }

    md
}

pub fn sincronizar_progresso(root: &Path) -> Result<PathBuf, String> {
    let estado = carregar_estado(root)?;
    let conteudo = gerar_progresso_markdown(root, &estado);
    let destino = root.join("PROGRESSO.md");
    std::fs::write(&destino, conteudo)
        .map_err(|e| format!("erro ao escrever {}: {}", destino.display(), e))?;
    Ok(destino)
}

pub fn verificar_status(root: &Path) -> Result<RelatorioStatus, String> {
    let estado = carregar_estado(root)?;
    let branch_atual = branch_git_atual(root);

    let Some(ativa) = estado.trilha_ativa.clone() else {
        return Ok(RelatorioStatus {
            configurado: false,
            trilha_ativa: None,
            linguagem: None,
            modulo_atual: None,
            modo_atual: None,
            arquivo_atual: None,
            arquivo_existe: false,
            arquivo_teste_atual: None,
            arquivo_teste_existe: None,
            branch_atual,
            branch_esperada: None,
            branch_valida: None,
            inconsistencias: Vec::new(),
        });
    };

    let mut inconsistencias = Vec::new();
    let Some(trilha) = estado.trilhas.get(&ativa) else {
        inconsistencias.push(format!("trilha_ativa '{}' não existe em estado.trilhas", ativa));
        return Ok(RelatorioStatus {
            configurado: true,
            trilha_ativa: Some(ativa),
            linguagem: None,
            modulo_atual: None,
            modo_atual: None,
            arquivo_atual: None,
            arquivo_existe: false,
            arquivo_teste_atual: None,
            arquivo_teste_existe: None,
            branch_atual,
            branch_esperada: None,
            branch_valida: None,
            inconsistencias,
        });
    };

    let trilha_dir = root.join("trilhas").join(&trilha.linguagem);
    if !trilha_dir.is_dir() {
        inconsistencias.push(format!(
            "diretório da trilha não existe no disco: {}",
            trilha_dir.display()
        ));
    }

    let arquivo_atual = trilha.exercicio_atual.as_ref().map(|e| e.arquivo.clone());
    let arquivo_existe = arquivo_atual
        .as_ref()
        .map(|rel| root.join(rel).is_file())
        .unwrap_or(false);

    if let Some(ref arq) = arquivo_atual {
        if !arquivo_existe {
            inconsistencias.push(format!("arquivo atual não encontrado no disco: {}", arq));
        }
    }

    let arquivo_teste_atual = trilha
        .exercicio_atual
        .as_ref()
        .and_then(|e| e.arquivo_teste.clone());
    let arquivo_teste_existe = arquivo_teste_atual
        .as_ref()
        .map(|rel| root.join(rel).is_file());

    if let (Some(ref arq_teste), Some(false)) = (&arquivo_teste_atual, arquivo_teste_existe) {
        inconsistencias.push(format!(
            "arquivo de teste atual não encontrado no disco: {}",
            arq_teste
        ));
    }

    let branch_esperada = derivar_branch_esperada(root, &trilha.linguagem, &trilha.modulo_atual);
    let branch_valida = branch_atual.as_ref().map(|b| b == &branch_esperada);

    Ok(RelatorioStatus {
        configurado: true,
        trilha_ativa: Some(ativa),
        linguagem: Some(trilha.linguagem.clone()),
        modulo_atual: Some(trilha.modulo_atual.clone()),
        modo_atual: Some(trilha.modo_atual.as_str().to_string()),
        arquivo_atual,
        arquivo_existe,
        arquivo_teste_atual,
        arquivo_teste_existe,
        branch_atual,
        branch_esperada: Some(branch_esperada),
        branch_valida,
        inconsistencias,
    })
}
