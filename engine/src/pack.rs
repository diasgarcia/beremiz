use std::collections::HashMap;
use std::path::{Path, PathBuf};
use std::process::Command;

use serde::{Deserialize, Serialize};

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ComandoDoctor {
    pub comando: String,
    #[serde(default)]
    pub args: Vec<String>,
    #[serde(default)]
    pub dica_instalacao: String,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ComandoExecucao {
    pub comando: String,
    #[serde(default)]
    pub args: Vec<String>,
    #[serde(default)]
    pub env: HashMap<String, String>,
    #[serde(default)]
    pub cwd: Option<String>,
    #[serde(default)]
    pub criar_dirs: Vec<String>,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize)]
pub struct ConvencoesPack {
    #[serde(default)]
    pub arquivo_exercicio: String,
    #[serde(default)]
    pub arquivo_vida_real: String,
    #[serde(default)]
    pub arquivo_teste: String,
    #[serde(default)]
    pub arquivo_teste_vida_real: String,
    #[serde(default)]
    pub estilo_comentario: String,
}

#[derive(Debug, Clone, Default, Serialize, Deserialize)]
pub struct ConfigCcnHeuristico {
    #[serde(default = "comentario_padrao")]
    pub comentario_linha: String,
    #[serde(default)]
    pub comentario_bloco_inicio: Option<String>,
    #[serde(default)]
    pub comentario_bloco_fim: Option<String>,
    #[serde(default)]
    pub palavras_decisao: Vec<String>,
}

fn comentario_padrao() -> String {
    "//".to_string()
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct LanguagePack {
    pub id: String,
    pub nome: String,
    pub tier: String,
    pub extensoes: Vec<String>,
    #[serde(default = "gramatica_padrao")]
    pub gramatica_ccn: String,
    pub doctor: ComandoDoctor,
    #[serde(default)]
    pub check: Option<ComandoExecucao>,
    pub run: ComandoExecucao,
    #[serde(default = "timeout_padrao")]
    pub timeout_segundos: u64,
    #[serde(default)]
    pub convencoes: ConvencoesPack,
    #[serde(default)]
    pub restricoes_ast: HashMap<String, Vec<String>>,
    #[serde(default)]
    pub ccn_heuristico: ConfigCcnHeuristico,
}

fn gramatica_padrao() -> String {
    "heuristico".to_string()
}

fn timeout_padrao() -> u64 {
    15
}

#[derive(Debug, Clone)]
pub struct PackCarregado {
    pub pack: LanguagePack,
    pub diretorio: PathBuf,
}

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct ResultadoDoctor {
    pub linguagem: String,
    pub tier: String,
    pub disponivel: bool,
    pub comando: String,
    pub versao: Option<String>,
    pub dica_instalacao: Option<String>,
}

pub fn carregar_pack(root: &Path, lang_id: &str) -> Result<PackCarregado, String> {
    let candidatos = [
        root.join(".beremiz").join("linguagens").join(lang_id),
        root.join(".beremiz").join("linguagens-locais").join(lang_id),
    ];

    for dir in candidatos {
        let manifest = dir.join("pack.json");
        if manifest.is_file() {
            let conteudo = std::fs::read_to_string(&manifest)
                .map_err(|e| format!("erro ao ler {}: {}", manifest.display(), e))?;
            let pack: LanguagePack = serde_json::from_str(&conteudo)
                .map_err(|e| format!("pack.json inválido em {}: {}", manifest.display(), e))?;
            return Ok(PackCarregado {
                pack,
                diretorio: dir,
            });
        }
    }

    Err(format!(
        "Language Pack '{}' não encontrado em .beremiz/linguagens/ nem em .beremiz/linguagens-locais/",
        lang_id
    ))
}

pub fn listar_packs(root: &Path) -> Vec<PackCarregado> {
    let mut resultado = Vec::new();
    for base in [
        root.join(".beremiz").join("linguagens"),
        root.join(".beremiz").join("linguagens-locais"),
    ] {
        if let Ok(entries) = std::fs::read_dir(&base) {
            for entry in entries.flatten() {
                if entry.path().is_dir() && entry.path().join("pack.json").is_file() {
                    if let Some(id) = entry.file_name().to_str() {
                        if let Ok(carregado) = carregar_pack(root, id) {
                            resultado.push(carregado);
                        }
                    }
                }
            }
        }
    }
    resultado.sort_by(|a, b| a.pack.id.cmp(&b.pack.id));
    resultado
}

pub fn executar_doctor(pack: &LanguagePack) -> ResultadoDoctor {
    let output = criar_comando_so(&pack.doctor.comando, &pack.doctor.args).output();

    match output {
        Ok(out) if out.status.success() => {
            let stdout = String::from_utf8_lossy(&out.stdout).trim().to_string();
            let stderr = String::from_utf8_lossy(&out.stderr).trim().to_string();
            let primeira_linha = if !stdout.is_empty() {
                stdout.lines().next().unwrap_or("").to_string()
            } else {
                stderr.lines().next().unwrap_or("").to_string()
            };

            ResultadoDoctor {
                linguagem: pack.id.clone(),
                tier: pack.tier.clone(),
                disponivel: true,
                comando: pack.doctor.comando.clone(),
                versao: Some(primeira_linha),
                dica_instalacao: None,
            }
        }
        _ => ResultadoDoctor {
            linguagem: pack.id.clone(),
            tier: pack.tier.clone(),
            disponivel: false,
            comando: pack.doctor.comando.clone(),
            versao: None,
            dica_instalacao: if pack.doctor.dica_instalacao.is_empty() {
                None
            } else {
                Some(pack.doctor.dica_instalacao.clone())
            },
        },
    }
}

/// No Windows, scripts `.cmd` / `.bat` (como `npm`, `npx`, `mvn`) precisam ser resolvidos via `cmd /C`
/// quando não são `.exe` diretos.
pub fn criar_comando_so(programa: &str, args: &[String]) -> Command {
    #[cfg(windows)]
    {
        let precisa_cmd = matches!(
            programa.to_ascii_lowercase().as_str(),
            "npm" | "npx" | "mvn" | "pnpm" | "yarn" | "gradle"
        );
        if precisa_cmd {
            let mut cmd = Command::new("cmd");
            cmd.arg("/C").arg(programa).args(args);
            return cmd;
        }
    }
    let mut cmd = Command::new(programa);
    cmd.args(args);
    cmd
}

pub struct ContextoPlaceholders<'a> {
    pub file: &'a Path,
    pub solution_file: &'a Path,
    pub trilha_dir: &'a Path,
    pub root_dir: &'a Path,
    pub temp_bin: &'a Path,
}

impl<'a> ContextoPlaceholders<'a> {
    pub fn interpolar(&self, texto: &str) -> String {
        let file_str = self.file.to_string_lossy();
        let file_rel = self
            .file
            .strip_prefix(self.trilha_dir)
            .unwrap_or(self.file)
            .to_string_lossy()
            .replace('\\', "/");
        let solution_str = self.solution_file.to_string_lossy();
        let solution_rel = self
            .solution_file
            .strip_prefix(self.trilha_dir)
            .unwrap_or(self.solution_file)
            .to_string_lossy()
            .replace('\\', "/");
        let file_stem = self
            .file
            .file_stem()
            .and_then(|s| s.to_str())
            .unwrap_or("");
        let file_dir = self
            .file
            .parent()
            .map(|p| p.to_string_lossy().into_owned())
            .unwrap_or_default();
        let trilha_str = self.trilha_dir.to_string_lossy();
        let root_str = self.root_dir.to_string_lossy();
        let temp_bin_str = self.temp_bin.to_string_lossy();
        let path_sep = if cfg!(windows) { ";" } else { ":" };
        let java_class = derivar_classe_java(&file_rel);

        texto
            .replace("{file}", &file_str)
            .replace("{file_rel}", &file_rel)
            .replace("{solution_file}", &solution_str)
            .replace("{solution_rel}", &solution_rel)
            .replace("{file_stem}", file_stem)
            .replace("{file_dir}", &file_dir)
            .replace("{trilha_dir}", &trilha_str)
            .replace("{root_dir}", &root_str)
            .replace("{temp_bin}", &temp_bin_str)
            .replace("{path_sep}", path_sep)
            .replace("{java_class}", &java_class)
    }
}

pub fn derivar_classe_java(file_rel: &str) -> String {
    let normalizado = file_rel.replace('\\', "/");
    let sem_prefixo = normalizado
        .strip_prefix("src/main/java/")
        .or_else(|| normalizado.strip_prefix("src/test/java/"))
        .unwrap_or(&normalizado);
    let sem_ext = sem_prefixo.strip_suffix(".java").unwrap_or(sem_prefixo);
    sem_ext.replace('/', ".")
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn deriva_classe_java_corretamente() {
        assert_eq!(
            derivar_classe_java("src/main/java/exercicios/arrays_e_loops/Exercicio01.java"),
            "exercicios.arrays_e_loops.Exercicio01"
        );
        assert_eq!(
            derivar_classe_java("src/test/java/exercicios/arrays_e_loops/Exercicio01Test.java"),
            "exercicios.arrays_e_loops.Exercicio01Test"
        );
    }

    #[test]
    fn interpola_todos_placeholders() {
        let ctx = ContextoPlaceholders {
            file: Path::new("/repo/trilhas/java/src/test/java/exercicios/Ex01Test.java"),
            solution_file: Path::new("/repo/trilhas/java/src/main/java/exercicios/Ex01.java"),
            trilha_dir: Path::new("/repo/trilhas/java"),
            root_dir: Path::new("/repo"),
            temp_bin: Path::new("/tmp/ex01"),
        };
        assert_eq!(ctx.interpolar("{java_class}"), "exercicios.Ex01Test");
        assert_eq!(ctx.interpolar("{file_stem}"), "Ex01Test");
        assert_eq!(
            ctx.interpolar("{solution_rel}"),
            "src/main/java/exercicios/Ex01.java"
        );
        assert_eq!(ctx.interpolar("{trilha_dir}"), "/repo/trilhas/java");
        let esperado_sep = if cfg!(windows) { ";" } else { ":" };
        assert_eq!(ctx.interpolar("{path_sep}"), esperado_sep);
    }
}
