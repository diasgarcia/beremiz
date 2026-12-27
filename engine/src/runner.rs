use std::io::Read;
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
    #[serde(default, skip_serializing_if = "Option::is_none")]
    pub arquivo_teste: Option<String>,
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

    let alvos = resolver_alvos_execucao(root, &trilha_dir, &estado, &lang_id, opcoes)?;
    let mut solucao_abs = alvos.solucao_abs;
    let execucao_abs = alvos.execucao_abs;
    let modulo_id_opt = alvos.modulo_id;

    if !solucao_abs.is_file() {
        return Err(format!(
            "arquivo de exercício não encontrado: {}",
            solucao_abs.display()
        ));
    }
    if !execucao_abs.is_file() {
        return Err(format!(
            "arquivo de teste não encontrado: {}",
            execucao_abs.display()
        ));
    }

    let arquivo_rel = caminho_relativo_normalizado(root, &solucao_abs);
    let arquivo_teste_rel = if execucao_abs != solucao_abs {
        Some(caminho_relativo_normalizado(root, &execucao_abs))
    } else {
        None
    };

    let temp_dir = tempfile::tempdir().map_err(|e| format!("erro ao criar temp dir: {}", e))?;
    let bin_name = if cfg!(windows) { "beremiz_run.exe" } else { "beremiz_run" };
    let temp_bin = temp_dir.path().join(bin_name);

    let ctx = ContextoPlaceholders {
        file: &execucao_abs,
        solution_file: &solucao_abs,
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
                arquivo_teste: arquivo_teste_rel,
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

    // Fallback adicional: se um arquivo de teste avulso declarou arquivo_fonte apontando
    // para o arquivo de solução do aluno, analisamos CCN e lint AST sobre a solução real.
    if solucao_abs == execucao_abs {
        if let Some(ref arq_sessao) = sessao.arquivo {
            if let Some(resolvido) = resolver_arquivo_da_sessao(root, &trilha_dir, &execucao_abs, arq_sessao) {
                if resolvido != execucao_abs {
                    solucao_abs = resolvido;
                }
            }
        }
    }

    let arquivo_rel = caminho_relativo_normalizado(root, &solucao_abs);
    let arquivo_teste_rel = if execucao_abs != solucao_abs {
        Some(caminho_relativo_normalizado(root, &execucao_abs))
    } else {
        None
    };

    if !res_run.sucesso && sessao.total_testes() == 0 {
        let msg = juntar_erro(&res_run.stdout, &res_run.stderr, res_run.timeout);
        return Ok(RelatorioExecucao {
            linguagem: pack.id,
            arquivo: arquivo_rel,
            arquivo_teste: arquivo_teste_rel,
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

    let total_testes = sessao.total_testes();
    let total_falhas = sessao.total_falhas();
    let execucao_completa = res_run.sucesso && sessao.finalizada;
    let todos_passaram = execucao_completa && sessao.todos_passaram();

    // Etapa 3: CCN (SKIP quando testes falham ou execução é interrompida; sempre medido na solução)
    let (ccn_modo, medicoes_ccn) =
        calcular_ccn_sessao(&solucao_abs, &pack, &sessao, todos_passaram, execucao_completa);

    // Etapa 4: Lint pedagógico via AST (somente em modo fundamentos, sobre a solução do aluno)
    let restricoes_modulo = modulo_id_opt
        .as_deref()
        .and_then(|id| carregar_modulo(root, id).ok())
        .map(|m| m.restricoes_abstratas)
        .unwrap_or_default();

    let restricoes_ast = lint::verificar_restricoes(
        &solucao_abs,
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

    let erro_execucao = if !res_run.sucesso {
        let msg = juntar_erro(&res_run.stdout, &res_run.stderr, res_run.timeout);
        Some(if msg.is_empty() {
            "processo de testes terminou com código de erro".to_string()
        } else {
            msg
        })
    } else if !sessao.finalizada {
        if total_testes == 0 {
            Some(
                "nenhum evento BEREMIZ_EVENT foi emitido (verifique se iniciar() e finalizar() estão sendo chamados no arquivo de testes)"
                    .to_string(),
            )
        } else {
            Some("sessão de testes foi interrompida antes de finalizar()".to_string())
        }
    } else {
        None
    };

    Ok(RelatorioExecucao {
        linguagem: pack.id,
        arquivo: arquivo_rel,
        arquivo_teste: arquivo_teste_rel,
        modo: sessao.modo,
        compilacao_ok: true,
        erro_compilacao: None,
        execucao_ok: execucao_completa,
        erro_execucao,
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
    } else if !rel.execucao_ok {
        "execucao interrompida por erro".to_string()
    } else if !rel.erros_protocolo.is_empty() {
        "erro de protocolo".to_string()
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
    if !rel.execucao_ok {
        if let Some(ref err) = rel.erro_execucao {
            saida.push_str("\nEXECUCAO: INTERROMPIDA (erro durante os testes)\n\n");
            saida.push_str(err);
            saida.push('\n');
        }
    }
    if !rel.linhas_debug.is_empty() {
        const MAX_LINHAS_DEBUG: usize = 20;
        saida.push_str("\nDebug (stdout):\n");
        for l in rel.linhas_debug.iter().take(MAX_LINHAS_DEBUG) {
            saida.push_str(&format!("  {}\n", l));
        }
        if rel.linhas_debug.len() > MAX_LINHAS_DEBUG {
            saida.push_str(&format!(
                "  ... (+{} linhas de debug omitidas)\n",
                rel.linhas_debug.len() - MAX_LINHAS_DEBUG
            ));
        }
    }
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
    execucao_completa: bool,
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
        let detalhe = if !execucao_completa {
            "execucao interrompida"
        } else if sessao.total_testes() == 0 {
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

struct AlvosExecucao {
    solucao_abs: PathBuf,
    execucao_abs: PathBuf,
    modulo_id: Option<String>,
}

fn caminho_relativo_normalizado(root: &Path, abs: &Path) -> String {
    abs.strip_prefix(root)
        .unwrap_or(abs)
        .to_string_lossy()
        .replace('\\', "/")
}

fn resolver_alvos_execucao(
    root: &Path,
    trilha_dir: &Path,
    estado: &crate::state::EstadoGlobal,
    lang_id: &str,
    opcoes: &OpcoesRun,
) -> Result<AlvosExecucao, String> {
    let trilha_opt = estado.trilhas.get(lang_id);

    let (solucao_abs, execucao_abs) = match &opcoes.file_override {
        Some(p) => {
            let alvo = if p.is_absolute() {
                p.clone()
            } else {
                root.join(p)
            };
            parear_arquivo_informado(root, trilha_dir, trilha_opt, alvo)
        }
        None => {
            let trilha = trilha_opt.ok_or_else(|| {
                format!("trilha '{}' não encontrada em estado.json", lang_id)
            })?;
            let ex = trilha.exercicio_atual.as_ref().ok_or_else(|| {
                "nenhum exercício atual definido em estado.json (informe um arquivo no run)".to_string()
            })?;
            let sol = root.join(&ex.arquivo);
            let exec = match &ex.arquivo_teste {
                Some(t) => root.join(t),
                None => derivar_caminho_teste(trilha_dir, &sol).unwrap_or_else(|| sol.clone()),
            };
            (sol, exec)
        }
    };

    let modulo_id = opcoes
        .modulo_override
        .clone()
        .or_else(|| {
            if opcoes.file_override.is_some() {
                inferir_modulo_do_caminho(&solucao_abs)
                    .or_else(|| inferir_modulo_do_caminho(&execucao_abs))
            } else {
                None
            }
        })
        .or_else(|| trilha_opt.map(|t| t.modulo_atual.clone()))
        .or_else(|| inferir_modulo_do_caminho(&solucao_abs));

    Ok(AlvosExecucao {
        solucao_abs,
        execucao_abs,
        modulo_id,
    })
}

fn parear_arquivo_informado(
    root: &Path,
    trilha_dir: &Path,
    trilha_opt: Option<&crate::state::EstadoTrilha>,
    alvo: PathBuf,
) -> (PathBuf, PathBuf) {
    let alvo_rel = caminho_relativo_normalizado(root, &alvo);

    if let Some(ex) = trilha_opt.and_then(|t| t.exercicio_atual.as_ref()) {
        let ex_sol_rel = ex.arquivo.replace('\\', "/");
        if let Some(ref ex_teste) = ex.arquivo_teste {
            let ex_teste_rel = ex_teste.replace('\\', "/");
            if alvo_rel == ex_sol_rel {
                let teste_abs = root.join(ex_teste);
                if teste_abs.is_file() {
                    return (alvo, teste_abs);
                }
            }
            if alvo_rel == ex_teste_rel {
                let sol_abs = root.join(&ex.arquivo);
                if sol_abs.is_file() {
                    return (sol_abs, alvo);
                }
            }
        }
    }

    if let Some(teste_encontrado) = derivar_caminho_teste(trilha_dir, &alvo) {
        return (alvo, teste_encontrado);
    }

    if let Some(solucao_encontrada) = derivar_caminho_solucao(trilha_dir, &alvo) {
        return (solucao_encontrada, alvo);
    }

    (alvo.clone(), alvo)
}

/// Dado um arquivo de solução em `exercicios/`, `vida_real/` ou `src/main/java/`,
/// procura o arquivo de teste correspondente em `testes/` ou `src/test/java/`.
pub fn derivar_caminho_teste(trilha_dir: &Path, solucao_abs: &Path) -> Option<PathBuf> {
    let rel = solucao_abs
        .strip_prefix(trilha_dir)
        .ok()?
        .to_string_lossy()
        .replace('\\', "/");

    if let Some(resto_java) = rel.strip_prefix("src/main/java/") {
        if let Some(sem_ext) = resto_java.strip_suffix(".java") {
            let candidato = trilha_dir
                .join("src/test/java")
                .join(format!("{}Test.java", sem_ext));
            if candidato.is_file() {
                return Some(candidato);
            }
        }
        return None;
    }

    let (base_dir, resto) = if let Some(r) = rel.strip_prefix("exercicios/") {
        ("testes", r)
    } else {
        let r = rel.strip_prefix("vida_real/")?;
        ("testes/vida_real", r)
    };

    let resto_path = Path::new(resto);
    let sub_dir = resto_path.parent().unwrap_or_else(|| Path::new(""));
    let stem = resto_path.file_stem()?.to_str()?;
    let ext = resto_path.extension()?.to_str()?;

    let nomes = [
        format!("test_{}.{}", stem, ext),
        format!("{}.test.{}", stem, ext),
        format!("{}Test.{}", stem, ext),
        format!("{}.{}", stem, ext),
    ];

    let mut bases = vec![base_dir];
    if base_dir == "testes/vida_real" {
        bases.push("testes");
    }

    for b in bases {
        for nome in &nomes {
            let candidato = trilha_dir.join(b).join(sub_dir).join(nome);
            if candidato.is_file() {
                return Some(candidato);
            }
        }
    }

    None
}

/// Dado um arquivo de teste em `testes/` ou `src/test/java/`, tenta encontrar o
/// arquivo de solução correspondente em `exercicios/`, `vida_real/` ou `src/main/java/`.
pub fn derivar_caminho_solucao(trilha_dir: &Path, teste_abs: &Path) -> Option<PathBuf> {
    let rel = teste_abs
        .strip_prefix(trilha_dir)
        .ok()?
        .to_string_lossy()
        .replace('\\', "/");

    if let Some(resto_java) = rel.strip_prefix("src/test/java/") {
        if let Some(sem_sufixo) = resto_java.strip_suffix("Test.java") {
            let candidato = trilha_dir
                .join("src/main/java")
                .join(format!("{}.java", sem_sufixo));
            if candidato.is_file() {
                return Some(candidato);
            }
        }
        return None;
    }

    let (destinos, resto): (Vec<&str>, &str) = if let Some(r) = rel.strip_prefix("testes/vida_real/")
    {
        (vec!["vida_real"], r)
    } else {
        let r = rel.strip_prefix("testes/")?;
        (vec!["exercicios", "vida_real"], r)
    };

    let resto_path = Path::new(resto);
    let sub_dir = resto_path.parent().unwrap_or_else(|| Path::new(""));
    let file_name = resto_path.file_name()?.to_str()?;

    let mut nomes_solucao = Vec::new();
    if let Some(sem_pref) = file_name.strip_prefix("test_") {
        nomes_solucao.push(sem_pref.to_string());
    }
    if let Some(idx) = file_name.rfind(".test.") {
        nomes_solucao.push(format!("{}.{}", &file_name[..idx], &file_name[idx + 6..]));
    }
    if let (Some(stem), Some(ext)) = (
        resto_path.file_stem().and_then(|s| s.to_str()),
        resto_path.extension().and_then(|s| s.to_str()),
    ) {
        if let Some(sem_suf) = stem.strip_suffix("Test") {
            nomes_solucao.push(format!("{}.{}", sem_suf, ext));
        }
    }
    nomes_solucao.push(file_name.to_string());

    for dest in destinos {
        for nome in &nomes_solucao {
            let candidato = trilha_dir.join(dest).join(sub_dir).join(nome);
            if candidato.is_file() {
                return Some(candidato);
            }
        }
    }

    None
}

fn resolver_arquivo_da_sessao(
    root: &Path,
    trilha_dir: &Path,
    execucao_abs: &Path,
    arq_sessao: &str,
) -> Option<PathBuf> {
    let limpo = arq_sessao.strip_prefix("file://").unwrap_or(arq_sessao);
    let p = Path::new(limpo);
    if p.is_absolute() && p.is_file() {
        return Some(p.to_path_buf());
    }
    let candidatos = [
        trilha_dir.join(p),
        root.join(p),
        execucao_abs
            .parent()
            .map(|dir| dir.join(p))
            .unwrap_or_else(|| trilha_dir.join(p)),
    ];
    candidatos.into_iter().find(|c| c.is_file())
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

    const LIMITE_CAPTURA_BYTES: usize = 4 * 1024 * 1024;
    let stdout_handle = child.stdout.take().map(|pipe| {
        std::thread::spawn(move || ler_pipe_limitado(pipe, LIMITE_CAPTURA_BYTES))
    });
    let stderr_handle = child.stderr.take().map(|pipe| {
        std::thread::spawn(move || ler_pipe_limitado(pipe, LIMITE_CAPTURA_BYTES))
    });

    let inicio = Instant::now();
    let (sucesso, timeout_atingido) = loop {
        match child.try_wait() {
            Ok(Some(status)) => break (status.success(), false),
            Ok(None) => {
                if inicio.elapsed() >= timeout {
                    let _ = child.kill();
                    let _ = child.wait();
                    break (false, true);
                }
                std::thread::sleep(Duration::from_millis(20));
            }
            Err(e) => {
                let _ = child.kill();
                let _ = child.wait();
                return Err(format!("erro ao aguardar processo: {}", e));
            }
        }
    };

    let stdout_bytes = stdout_handle
        .and_then(|h| h.join().ok())
        .unwrap_or_default();
    let stderr_bytes = stderr_handle
        .and_then(|h| h.join().ok())
        .unwrap_or_default();

    let stdout = String::from_utf8_lossy(&stdout_bytes).into_owned();
    let stderr = if timeout_atingido {
        format!(
            "tempo limite excedido ({}s) — verifique possível loop infinito",
            timeout.as_secs()
        )
    } else {
        String::from_utf8_lossy(&stderr_bytes).into_owned()
    };

    Ok(SaidaComando {
        sucesso,
        timeout: timeout_atingido,
        stdout,
        stderr,
    })
}

fn ler_pipe_limitado(mut pipe: impl Read, limite: usize) -> Vec<u8> {
    let mut out = Vec::new();
    let mut chunk = [0u8; 8192];
    while let Ok(n) = pipe.read(&mut chunk) {
        if n == 0 {
            break;
        }
        if out.len() < limite {
            let restante = limite - out.len();
            out.extend_from_slice(&chunk[..n.min(restante)]);
        }
    }
    out
}

fn juntar_erro(stdout: &str, stderr: &str, timeout: bool) -> String {
    if timeout {
        return stderr.trim().to_string();
    }
    let mut partes = Vec::new();
    if !stderr.trim().is_empty() {
        partes.push(stderr.trim().to_string());
    }
    let stdout_limpo: String = stdout
        .lines()
        .filter(|l| !l.trim_start().starts_with(crate::protocol::PREFIXO_EVENTO))
        .collect::<Vec<_>>()
        .join("\n");
    if !stdout_limpo.trim().is_empty() {
        partes.push(stdout_limpo.trim().to_string());
    }
    partes.join("\n")
}
