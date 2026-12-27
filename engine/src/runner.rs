use std::path::{Path, PathBuf};
use std::process::Stdio;
use std::time::{Duration, Instant};

use serde::{Deserialize, Serialize};

use crate::ccn::{self, MedicaoMetodoCcn, ModoCcn};
use crate::lint::{self, ViolacaoPedagogica};
use crate::pack::{
    carregar_pack, criar_comando_so, ComandoExecucao, ContextoPlaceholders, LanguagePack,
};
use crate::protocol::{CasoTeste, ModoExercicio, SessaoParseada};
use crate::scale::{self, ObservacaoEscala};
use crate::state::{carregar_estado, carregar_modulo};
use crate::table::{renderizar_tabela, LinhaTabela};

#[derive(Debug, Clone, Serialize, Deserialize)]
pub struct RelatorioExecucao {
    pub linguagem: String,
    pub arquivo: String,
    pub modo: ModoExercicio,
    pub compilacao_ok: bool,
    pub erro_compilacao: Option<String>,
    pub execucao_ok: bool,
    pub erro_execucao: Option<String>,
    pub testes_aprovados: bool,
    pub total_testes: usize,
    pub total_falhas: usize,
    pub testes: Vec<CasoTeste>,
    pub ccn_modo: ModoCcn,
    pub ccn: Vec<MedicaoMetodoCcn>,
    pub restricoes_ast: Vec<ViolacaoPedagogica>,
    pub observacao_escala: Option<ObservacaoEscala>,
    pub linhas_debug: Vec<String>,
    pub erros_protocolo: Vec<String>,
}

pub struct OpcoesRun {
    pub lang_override: Option<String>,
    pub file_override: Option<PathBuf>,
    pub modulo_override: Option<String>,
}

pub fn executar_exercicio(root: &Path, opcoes: &OpcoesRun) -> Result<RelatorioExecucao, String> {
    let estado = carregar_estado(root)?;

    let lang_id = match &opcoes.lang_override {
        Some(l) => l.clone(),
        None => estado
            .trilha_ativa
            .clone()
            .ok_or_else(|| "nenhuma trilha ativa em .beremiz/estado.json (use --lang ou inicie com o Beremiz)".to_string())?,
    };

    let pack_carregado = carregar_pack(root, &lang_id)?;
    let pack = pack_carregado.pack;
    let trilha_dir = root.join("trilhas").join(&pack.id);

    let (arquivo_abs, modulo_id_opt) = resolver_arquivo_e_modulo(root, &estado, &lang_id, opcoes)?;
    if !arquivo_abs.is_file() {
        return Err(format!("arquivo de exercício não encontrado: {}", arquivo_abs.display()));
    }

    let arquivo_rel = arquivo_abs
        .strip_prefix(root)
        .unwrap_or(&arquivo_abs)
        .to_string_lossy()
        .replace('\\', "/");

    let temp_dir = tempfile::tempdir().map_err(|e| format!("erro ao criar temp dir: {}", e))?;
    let bin_name = if cfg!(windows) { "beremiz_run.exe" } else { "beremiz_run" };
    let temp_bin = temp_dir.path().join(bin_name);

    let ctx = ContextoPlaceholders {
        file: &arquivo_abs,
        trilha_dir: &trilha_dir,
        root_dir: root,
        temp_bin: &temp_bin,
    };

    let timeout = Duration::from_secs(pack.timeout_segundos.max(1));

    // Etapa 1: check (compilação / typecheck)
    if let Some(check_cmd) = &pack.check {
        let res = rodar_comando(check_cmd, &ctx, &trilha_dir, timeout)?;
        if !res.sucesso {
            let msg = juntar_erro(&res.stdout, &res.stderr, res.timeout);
            return Ok(RelatorioExecucao {
                linguagem: pack.id,
                arquivo: arquivo_rel,
                modo: ModoExercicio::Fundamentos,
                compilacao_ok: false,
                erro_compilacao: Some(msg),
                execucao_ok: false,
                erro_execucao: None,
                testes_aprovados: false,
                total_testes: 0,
                total_falhas: 0,
                testes: Vec::new(),
                ccn_modo: ModoCcn::Ast,
                ccn: Vec::new(),
                restricoes_ast: Vec::new(),
                observacao_escala: None,
                linhas_debug: Vec::new(),
                erros_protocolo: Vec::new(),
            });
        }
    }

    // Etapa 2: execução dos testes
    let res_run = rodar_comando(&pack.run, &ctx, &trilha_dir, timeout)?;
    let sessao = SessaoParseada::parsear_stdout(&res_run.stdout);

    if !res_run.sucesso && sessao.total_testes() == 0 {
        let msg = juntar_erro(&res_run.stdout, &res_run.stderr, res_run.timeout);
        return Ok(RelatorioExecucao {
            linguagem: pack.id,
            arquivo: arquivo_rel,
            modo: sessao.modo,
            compilacao_ok: true,
            erro_compilacao: None,
            execucao_ok: false,
            erro_execucao: Some(msg),
            testes_aprovados: false,
            total_testes: 0,
            total_falhas: 0,
            testes: Vec::new(),
            ccn_modo: ModoCcn::Ast,
            ccn: Vec::new(),
            restricoes_ast: Vec::new(),
            observacao_escala: None,
            linhas_debug: sessao.linhas_debug,
            erros_protocolo: sessao.erros_protocolo,
        });
    }

    let todos_passaram = sessao.todos_passaram();
    let total_testes = sessao.total_testes();
    let total_falhas = sessao.total_falhas();

    // Etapa 3: CCN (SKIP quando testes falham, fiel à regra do projeto)
    let (ccn_modo, medicoes_ccn) = calcular_ccn_sessao(&arquivo_abs, &pack, &sessao, todos_passaram);

    // Etapa 4: Lint pedagógico via AST (somente em modo fundamentos)
    let restricoes_modulo = modulo_id_opt
        .as_deref()
        .and_then(|id| carregar_modulo(root, id).ok())
        .map(|m| m.restricoes_abstratas)
        .unwrap_or_default();

    let restricoes_ast = lint::verificar_restricoes(
        &arquivo_abs,
        &pack,
        &restricoes_modulo,
        &sessao.modo,
    );

    // Etapa 5: Observação empírica de escala Big-O (sempre não bloqueante)
    let observacao_escala = if todos_passaram {
        scale::observar_escala(&sessao.escalas)
    } else {
        None
    };

    Ok(RelatorioExecucao {
        linguagem: pack.id,
        arquivo: arquivo_rel,
        modo: sessao.modo,
        compilacao_ok: true,
        erro_compilacao: None,
        execucao_ok: res_run.sucesso || total_testes > 0,
        erro_execucao: if res_run.sucesso {
            None
        } else {
            Some(juntar_erro("", &res_run.stderr, res_run.timeout))
        },
        testes_aprovados: todos_passaram,
        total_testes,
        total_falhas,
        testes: sessao.testes,
        ccn_modo,
        ccn: medicoes_ccn,
        restricoes_ast,
        observacao_escala,
        linhas_debug: sessao.linhas_debug,
        erros_protocolo: sessao.erros_protocolo,
    })
}

pub fn formatar_relatorio_humano(rel: &RelatorioExecucao, usar_cor: bool) -> String {
    if !rel.compilacao_ok {
        return format!(
            "\nCOMPILACAO/TIPOS: REPROVADA\nArquivo: {}\n\n{}\n",
            rel.arquivo,
            rel.erro_compilacao.as_deref().unwrap_or("erro desconhecido")
        );
    }

    if !rel.execucao_ok && rel.total_testes == 0 {
        return format!(
            "\nEXECUCAO: FALHOU\nArquivo: {}\n\n{}\n",
            rel.arquivo,
            rel.erro_execucao.as_deref().unwrap_or("erro desconhecido")
        );
    }

    let mut linhas = Vec::new();
    for t in &rel.testes {
        linhas.push(LinhaTabela::teste(
            t.passou,
            t.caso.clone(),
            t.obtido.clone(),
            t.esperado.clone(),
        ));
    }

    let passados = rel.total_testes.saturating_sub(rel.total_falhas);
    let obtido_resumo = format!("{}/{}", passados, rel.total_testes);
    let esperado_resumo = format!("{}/{}", rel.total_testes, rel.total_testes);
    let detalhe_resumo = if rel.total_testes == 0 {
        "nenhum teste registrado".to_string()
    } else if rel.testes_aprovados {
        "todos passaram".to_string()
    } else if rel.total_falhas == 1 {
        "1 falhou".to_string()
    } else {
        format!("{} falharam", rel.total_falhas)
    };
    linhas.push(LinhaTabela::resumo(
        rel.testes_aprovados,
        obtido_resumo,
        esperado_resumo,
        detalhe_resumo,
    ));

    for m in &rel.ccn {
        let obtido = m.ccn.map(|v| v.to_string()).unwrap_or_else(|| "-".into());
        let esperado = if m.ccn.is_some() {
            format!("<= {}", m.limite)
        } else {
            "-".into()
        };
        linhas.push(LinhaTabela::ccn(
            &m.status,
            m.metodo.clone(),
            obtido,
            esperado,
            m.classificacao.clone(),
        ));
    }

    for v in &rel.restricoes_ast {
        linhas.push(LinhaTabela::regra(
            format!("{} ({})", v.regra, v.simbolo),
            v.linha,
            v.trecho.clone(),
        ));
    }

    if let Some(esc) = &rel.observacao_escala {
        linhas.push(LinhaTabela::escala(
            esc.classificacao.rotulo().to_string(),
            esc.detalhe.clone(),
        ));
    }

    let mut saida = renderizar_tabela(&linhas, usar_cor);
    if !rel.erros_protocolo.is_empty() {
        saida.push_str("\nErros de protocolo:\n");
        for e in &rel.erros_protocolo {
            saida.push_str(&format!("- {}\n", e));
        }
    }
    saida
}

fn calcular_ccn_sessao(
    arquivo: &Path,
    pack: &LanguagePack,
    sessao: &SessaoParseada,
    todos_passaram: bool,
) -> (ModoCcn, Vec<MedicaoMetodoCcn>) {
    let modo_base = if ccn::ast::gramatica_suportada(&pack.gramatica_ccn) {
        ModoCcn::Ast
    } else {
        ModoCcn::Heuristico
    };

    if sessao.metodos.is_empty() {
        return (modo_base, Vec::new());
    }

    if !todos_passaram {
        let detalhe = if sessao.total_testes() == 0 {
            "nenhum teste registrado"
        } else {
            "testes falharam"
        };
        let skips = sessao
            .metodos
            .iter()
            .map(|m| MedicaoMetodoCcn {
                metodo: m.clone(),
                ccn: None,
                limite: sessao.limite_ccn,
                status: "SKIP".to_string(),
                classificacao: detalhe.to_string(),
                modo: modo_base,
            })
            .collect();
        return (modo_base, skips);
    }

    let analise = ccn::analisar_arquivo(
        arquivo,
        &pack.gramatica_ccn,
        &sessao.metodos,
        sessao.limite_ccn,
        &pack.ccn_heuristico,
    );
    (analise.modo, analise.medicoes)
}

fn resolver_arquivo_e_modulo(
    root: &Path,
    estado: &crate::state::EstadoGlobal,
    lang_id: &str,
    opcoes: &OpcoesRun,
) -> Result<(PathBuf, Option<String>), String> {
    let trilha_opt = estado.trilhas.get(lang_id);

    let arquivo = match &opcoes.file_override {
        Some(p) if p.is_absolute() => p.clone(),
        Some(p) => root.join(p),
        None => {
            let trilha = trilha_opt.ok_or_else(|| {
                format!("trilha '{}' não encontrada em estado.json", lang_id)
            })?;
            let ex = trilha.exercicio_atual.as_ref().ok_or_else(|| {
                "nenhum exercício atual definido em estado.json (informe --file)".to_string()
            })?;
            root.join(&ex.arquivo)
        }
    };

    let modulo = opcoes
        .modulo_override
        .clone()
        .or_else(|| trilha_opt.map(|t| t.modulo_atual.clone()))
        .or_else(|| inferir_modulo_do_caminho(&arquivo));

    Ok((arquivo, modulo))
}

fn inferir_modulo_do_caminho(path: &Path) -> Option<String> {
    for comp in path.components() {
        if let Some(s) = comp.as_os_str().to_str() {
            if s.len() >= 4
                && s.as_bytes()[0].is_ascii_digit()
                && s.as_bytes()[1].is_ascii_digit()
                && s.as_bytes()[2] == b'_'
            {
                return Some(s.to_string());
            }
        }
    }
    None
}

struct SaidaComando {
    sucesso: bool,
    timeout: bool,
    stdout: String,
    stderr: String,
}

fn rodar_comando(
    cmd_cfg: &ComandoExecucao,
    ctx: &ContextoPlaceholders<'_>,
    default_cwd: &Path,
    timeout: Duration,
) -> Result<SaidaComando, String> {
    for dir_tpl in &cmd_cfg.criar_dirs {
        let dir_path = PathBuf::from(ctx.interpolar(dir_tpl));
        std::fs::create_dir_all(&dir_path)
            .map_err(|e| format!("falha ao criar diretório {}: {}", dir_path.display(), e))?;
    }

    let programa = ctx.interpolar(&cmd_cfg.comando);
    let args: Vec<String> = cmd_cfg.args.iter().map(|a| ctx.interpolar(a)).collect();
    let cwd = cmd_cfg
        .cwd
        .as_deref()
        .map(|c| PathBuf::from(ctx.interpolar(c)))
        .unwrap_or_else(|| default_cwd.to_path_buf());

    let mut cmd = criar_comando_so(&programa, &args);
    cmd.current_dir(&cwd)
        .stdout(Stdio::piped())
        .stderr(Stdio::piped());

    for (k, v) in &cmd_cfg.env {
        cmd.env(k, ctx.interpolar(v));
    }

    let mut child = cmd
        .spawn()
        .map_err(|e| format!("falha ao iniciar '{}': {}", programa, e))?;

    let inicio = Instant::now();
    loop {
        match child.try_wait() {
            Ok(Some(_)) => {
                let output = child
                    .wait_with_output()
                    .map_err(|e| format!("erro ao ler saída de '{}': {}", programa, e))?;
                return Ok(SaidaComando {
                    sucesso: output.status.success(),
                    timeout: false,
                    stdout: String::from_utf8_lossy(&output.stdout).into_owned(),
                    stderr: String::from_utf8_lossy(&output.stderr).into_owned(),
                });
            }
            Ok(None) => {
                if inicio.elapsed() >= timeout {
                    let _ = child.kill();
                    let _ = child.wait();
                    return Ok(SaidaComando {
                        sucesso: false,
                        timeout: true,
                        stdout: String::new(),
                        stderr: format!(
                            "tempo limite excedido ({}s) — verifique possível loop infinito",
                            timeout.as_secs()
                        ),
                    });
                }
                std::thread::sleep(Duration::from_millis(20));
            }
            Err(e) => return Err(format!("erro ao aguardar processo: {}", e)),
        }
    }
}

fn juntar_erro(stdout: &str, stderr: &str, timeout: bool) -> String {
    if timeout {
        return stderr.trim().to_string();
    }
    let mut partes = Vec::new();
    if !stderr.trim().is_empty() {
        partes.push(stderr.trim());
    }
    if !stdout.trim().is_empty() {
        partes.push(stdout.trim());
    }
    partes.join("\n")
}
