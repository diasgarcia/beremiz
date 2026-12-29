use std::path::{Path, PathBuf};
use std::process::ExitCode;

use clap::{Parser, Subcommand};

use beremiz_engine::agents::{self, AgenteAlvo};
use beremiz_engine::ccn;
use beremiz_engine::init;
use beremiz_engine::pack;
use beremiz_engine::runner::{self, OpcoesRun};
use beremiz_engine::scaffold;
use beremiz_engine::state;

#[derive(Parser)]
#[command(
    name = "beremiz-engine",
    version,
    about = "Motor determinístico do Beremiz (testes, CCN via tree-sitter, lint pedagógico e escala)"
)]
struct Cli {
    /// Diretório raiz do repositório Beremiz (padrão: diretório atual)
    #[arg(long, global = true)]
    root: Option<PathBuf>,

    /// Emite saída em JSON estruturado
    #[arg(long, global = true)]
    json: bool,

    #[command(subcommand)]
    comando: Comando,
}

#[derive(Subcommand)]
enum Comando {
    /// Cria um novo workspace limpo de estudos do Beremiz (sem o código-fonte engine/)
    New {
        /// Diretório de destino (padrão: diretório atual)
        #[arg(default_value = ".")]
        destino: PathBuf,
        /// Agente de código alvo (opencode, claude, cursor, copilot, padrao, todos)
        #[arg(long)]
        agent: Option<String>,
        /// Sobrescreve arquivos existentes no diretório de destino
        #[arg(long)]
        force: bool,
    },
    /// Configura o adaptador de um agente específico no workspace atual (ex: opencode, claude, cursor, copilot, padrao, todos)
    SetupAgent {
        /// Nome do agente (opencode, claude, cursor, copilot, padrao, todos)
        agent: String,
    },
    /// Verifica se o runtime/compilador da linguagem está instalado
    Doctor {
        #[arg(long)]
        lang: String,
    },
    /// Materializa trilhas/<lang>/ a partir do Language Pack e inicializa estado.json
    Init {
        #[arg(long)]
        lang: String,
    },
    /// Atualiza arquivos da plataforma (AGENTS.md, skills, agentes, currículo, packs e scripts) sem alterar trilhas/ nem estado.json
    Update {
        /// Apenas exibe o que seria atualizado, sem modificar arquivos
        #[arg(long)]
        dry_run: bool,
        /// Permite sobrescrever mesmo se o CLI for mais antigo que o workspace (downgrade)
        #[arg(long)]
        force: bool,
    },
    /// Executa validação, testes, CCN, lint pedagógico e observação de escala
    Run {
        /// Caminho opcional do exercício (atalho posicional para --file)
        arquivo: Option<PathBuf>,
        #[arg(long)]
        lang: Option<String>,
        #[arg(long)]
        file: Option<PathBuf>,
        #[arg(long)]
        modulo: Option<String>,
    },
    /// Mede apenas a Complexidade Ciclomática (CCN) de métodos em um arquivo
    Ccn {
        #[arg(long)]
        file: PathBuf,
        #[arg(long)]
        gramatica: String,
        #[arg(long, value_delimiter = ',')]
        methods: Vec<String>,
        #[arg(long, default_value_t = 5)]
        limit: usize,
    },
    /// Valida consistência entre estado.json, disco e branch Git
    Status,
    /// Sincroniza PROGRESSO.md a partir de .beremiz/estado.json
    SyncProgresso,
    /// Lista todos os Language Packs disponíveis (Tier 1 e Tier 2)
    Packs,
}

fn resolver_root(override_root: Option<PathBuf>) -> PathBuf {
    if let Some(r) = override_root {
        return r;
    }
    let cwd = std::env::current_dir().unwrap_or_else(|_| PathBuf::from("."));
    encontrar_raiz_beremiz(&cwd).unwrap_or(cwd)
}

fn encontrar_raiz_beremiz(inicio: &Path) -> Option<PathBuf> {
    let mut atual = Some(inicio);
    while let Some(dir) = atual {
        if dir.join(".beremiz").is_dir() {
            return Some(dir.to_path_buf());
        }
        atual = dir.parent();
    }
    None
}

fn usar_cores() -> bool {
    std::env::var_os("NO_COLOR").is_none()
}

fn main() -> ExitCode {
    let cli = Cli::parse();
    let root = resolver_root(cli.root);

    match cli.comando {
        Comando::New {
            destino,
            agent,
            force,
        } => {
            let alvo = match agent {
                Some(ref nome) => match AgenteAlvo::parsear(nome) {
                    Ok(a) => a,
                    Err(e) => {
                        eprintln!("Erro: {}", e);
                        return ExitCode::FAILURE;
                    }
                },
                None if cli.json => AgenteAlvo::Padrao,
                None => agents::perguntar_agente_interativo(),
            };

            match scaffold::criar_workspace(&destino, force, alvo) {
                Ok(res) => {
                    if cli.json {
                        println!("{}", serde_json::to_string_pretty(&res).unwrap());
                    } else {
                        println!(
                            "Workspace Beremiz criado em '{}' ({} arquivos, agente: {}).",
                            res.destino, res.arquivos_criados, res.agente
                        );
                        if !res.arquivos_agente.is_empty() {
                            println!("Adaptador criado: {}", res.arquivos_agente.join(", "));
                        }
                        println!("Próximo passo: abra a pasta no seu editor + agente de código e diga \"oi\" (ou acione a skill continuar).");
                    }
                    ExitCode::SUCCESS
                }
                Err(e) => {
                    eprintln!("Erro: {}", e);
                    ExitCode::FAILURE
                }
            }
        }

        Comando::SetupAgent { agent } => {
            let alvo = match AgenteAlvo::parsear(&agent) {
                Ok(a) => a,
                Err(e) => {
                    eprintln!("Erro: {}", e);
                    return ExitCode::FAILURE;
                }
            };
            match agents::configurar_agente(&root, alvo) {
                Ok(res) => {
                    if cli.json {
                        println!("{}", serde_json::to_string_pretty(&res).unwrap());
                    } else if res.arquivos_criados.is_empty() {
                        println!(
                            "Agente '{}' já usa nativamente AGENTS.md + .agents/skills/ (nenhum arquivo extra necessário).",
                            res.agente
                        );
                    } else {
                        println!(
                            "Adaptador '{}' configurado em {}: {}",
                            res.agente,
                            root.display(),
                            res.arquivos_criados.join(", ")
                        );
                    }
                    ExitCode::SUCCESS
                }
                Err(e) => {
                    eprintln!("Erro: {}", e);
                    ExitCode::FAILURE
                }
            }
        }

        Comando::Doctor { lang } => match pack::carregar_pack(&root, &lang) {
            Ok(carregado) => {
                let res = pack::executar_doctor(&carregado.pack);
                if cli.json {
                    println!("{}", serde_json::to_string_pretty(&res).unwrap());
                } else if res.disponivel {
                    println!(
                        "DOCTOR OK: {} ({}) — {} [{}]",
                        res.linguagem,
                        res.tier,
                        res.comando,
                        res.versao.as_deref().unwrap_or("ok")
                    );
                } else {
                    eprintln!(
                        "DOCTOR FALHOU: {} — comando '{}' não encontrado.",
                        res.linguagem, res.comando
                    );
                    if let Some(dica) = &res.dica_instalacao {
                        eprintln!("Dica: {}", dica);
                    }
                }
                if res.disponivel { ExitCode::SUCCESS } else { ExitCode::FAILURE }
            }
            Err(e) => {
                eprintln!("Erro: {}", e);
                ExitCode::FAILURE
            }
        },

        Comando::Init { lang } => match init::inicializar_trilha(&root, &lang) {
            Ok(res) => {
                if cli.json {
                    println!("{}", serde_json::to_string_pretty(&res).unwrap());
                } else {
                    println!(
                        "Trilha '{}' ({}) inicializada em {} ({} arquivo(s) criados).",
                        res.linguagem,
                        res.tier,
                        res.diretorio_trilha,
                        res.arquivos_criados.len()
                    );
                }
                ExitCode::SUCCESS
            }
            Err(e) => {
                eprintln!("Erro: {}", e);
                ExitCode::FAILURE
            }
        },

        Comando::Update { dry_run, force } => {
            match scaffold::atualizar_workspace(&root, dry_run, force) {
                Ok(res) => {
                    if cli.json {
                        println!("{}", serde_json::to_string_pretty(&res).unwrap());
                    } else {
                        let prefixo = if res.dry_run { "[dry-run] " } else { "" };
                        println!(
                            "{}Workspace '{}' (v{}): {} atualizado(s), {} criado(s), {} inalterado(s).",
                            prefixo,
                            res.destino,
                            res.versao_atual,
                            res.atualizados.len(),
                            res.criados.len(),
                            res.inalterados
                        );
                        for f in &res.atualizados {
                            println!("  ~ {}", f);
                        }
                        for f in &res.criados {
                            println!("  + {}", f);
                        }
                        println!("Preservados intactos: trilhas/ (exceto SDKs), README.md, .beremiz/estado.json, .beremiz/armadilhas.json e linguagens-locais/.");
                    }
                    ExitCode::SUCCESS
                }
                Err(e) => {
                    eprintln!("Erro: {}", e);
                    ExitCode::FAILURE
                }
            }
        }

        Comando::Run {
            arquivo,
            lang,
            file,
            modulo,
        } => {
            let opcoes = OpcoesRun {
                lang_override: lang,
                file_override: file.or(arquivo),
                modulo_override: modulo,
            };
            match runner::executar_exercicio(&root, &opcoes) {
                Ok(rel) => {
                    if cli.json {
                        println!("{}", serde_json::to_string_pretty(&rel).unwrap());
                    } else {
                        print!("{}", runner::formatar_relatorio_humano(&rel, usar_cores()));
                    }
                    if rel.compilacao_ok && rel.execucao_ok && rel.testes_aprovados {
                        ExitCode::SUCCESS
                    } else {
                        ExitCode::FAILURE
                    }
                }
                Err(e) => {
                    eprintln!("Erro: {}", e);
                    ExitCode::FAILURE
                }
            }
        }

        Comando::Ccn {
            file,
            gramatica,
            methods,
            limit,
        } => {
            let arquivo = if file.is_absolute() { file } else { root.join(file) };
            let cfg = pack::ConfigCcnHeuristico::default();
            let res = ccn::analisar_arquivo(&arquivo, &gramatica, &methods, limit, &cfg);
            if cli.json {
                println!("{}", serde_json::to_string_pretty(&res).unwrap());
            } else {
                for m in &res.medicoes {
                    println!(
                        "{}: {} (limite <= {}) — {} [{}]",
                        m.metodo,
                        m.ccn.map(|v| v.to_string()).unwrap_or_else(|| "-".into()),
                        m.limite,
                        m.status,
                        m.classificacao
                    );
                }
            }
            if res.disponivel { ExitCode::SUCCESS } else { ExitCode::FAILURE }
        }

        Comando::Status => match state::verificar_status(&root) {
            Ok(rel) => {
                if cli.json {
                    println!("{}", serde_json::to_string_pretty(&rel).unwrap());
                } else if !rel.configurado {
                    println!("Status: aguardando-configuracao (nenhuma trilha ativa).");
                } else {
                    println!("Trilha ativa: {}", rel.trilha_ativa.as_deref().unwrap_or("-"));
                    println!("Módulo atual: {}", rel.modulo_atual.as_deref().unwrap_or("-"));
                    println!("Modo atual: {}", rel.modo_atual.as_deref().unwrap_or("-"));
                    println!("Arquivo atual: {}", rel.arquivo_atual.as_deref().unwrap_or("-"));
                    if let Some(ref arq_teste) = rel.arquivo_teste_atual {
                        println!("Arquivo de teste: {}", arq_teste);
                    }
                    println!(
                        "Branch: {} (esperada: {})",
                        rel.branch_atual.as_deref().unwrap_or("-"),
                        rel.branch_esperada.as_deref().unwrap_or("-")
                    );
                    if !rel.inconsistencias.is_empty() {
                        println!("Inconsistências:");
                        for i in &rel.inconsistencias {
                            println!("- {}", i);
                        }
                    }
                }
                if rel.inconsistencias.is_empty() {
                    ExitCode::SUCCESS
                } else {
                    ExitCode::FAILURE
                }
            }
            Err(e) => {
                eprintln!("Erro: {}", e);
                ExitCode::FAILURE
            }
        },

        Comando::SyncProgresso => match state::sincronizar_progresso(&root) {
            Ok(path) => {
                if cli.json {
                    println!(
                        "{}",
                        serde_json::json!({ "ok": true, "arquivo": path.to_string_lossy() })
                    );
                } else {
                    println!("PROGRESSO.md sincronizado em {}", path.display());
                }
                ExitCode::SUCCESS
            }
            Err(e) => {
                eprintln!("Erro: {}", e);
                ExitCode::FAILURE
            }
        },

        Comando::Packs => {
            let packs = pack::listar_packs(&root);
            if cli.json {
                let lista: Vec<_> = packs
                    .iter()
                    .map(|p| {
                        serde_json::json!({
                            "id": p.pack.id,
                            "nome": p.pack.nome,
                            "tier": p.pack.tier,
                            "gramatica_ccn": p.pack.gramatica_ccn
                        })
                    })
                    .collect();
                println!("{}", serde_json::to_string_pretty(&lista).unwrap());
            } else {
                for p in packs {
                    println!("{} ({}) — {} [ccn: {}]", p.pack.id, p.pack.tier, p.pack.nome, p.pack.gramatica_ccn);
                }
            }
            ExitCode::SUCCESS
        }
    }
}
