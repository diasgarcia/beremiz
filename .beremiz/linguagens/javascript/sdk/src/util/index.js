import { isDeepStrictEqual } from "node:util";

const PREFIXO = "BEREMIZ_EVENT ";

let ativa = false;
let finalizada = false;

function emitir(payload) {
  process.stdout.write(`${PREFIXO}${JSON.stringify(payload)}\n`);
}

function formatarValor(valor) {
  if (valor === undefined) return "undefined";
  if (valor === null) return "null";
  if (typeof valor === "string") return JSON.stringify(valor);
  if (valor instanceof Map) {
    const pares = Array.from(valor.entries())
      .map(([k, v]) => `${formatarValor(k)} => ${formatarValor(v)}`)
      .join(", ");
    return `Map(${pares})`;
  }
  if (valor instanceof Set) {
    const itens = Array.from(valor.values()).map(formatarValor).join(", ");
    return `Set(${itens})`;
  }
  if (Array.isArray(valor)) {
    return `[${valor.map(formatarValor).join(", ")}]`;
  }
  return String(valor);
}

export function iniciar(opcoes) {
  if (ativa && !finalizada) {
    throw new Error("finalizar() deve ser chamado antes de iniciar nova sessão");
  }
  ativa = true;
  finalizada = false;
  emitir({
    tipo: "inicio",
    arquivo: String(opcoes.arquivoFonte),
    limite_ccn: opcoes.limiteCiclomatico ?? 10,
    metodos: opcoes.metodos ? [...opcoes.metodos] : [],
    modo: opcoes.modo ?? "fundamentos",
  });
}

export function resultado(caso, esperado, obtido, delta) {
  if (!ativa || finalizada) {
    throw new Error("iniciar() deve ser chamado antes de resultado()");
  }
  let passou;
  if (delta !== undefined) {
    if (typeof esperado !== "number" || typeof obtido !== "number") {
      throw new TypeError("comparação com delta aceita apenas valores numéricos");
    }
    passou = Math.abs(esperado - obtido) <= delta;
  } else {
    passou = isDeepStrictEqual(esperado, obtido);
  }

  emitir({
    tipo: "teste",
    caso,
    esperado: formatarValor(esperado),
    obtido: formatarValor(obtido),
    passou,
    duracao_ns: 0,
  });
}

export function escala(caso, n, fn) {
  if (!ativa || finalizada) {
    throw new Error("iniciar() deve ser chamado antes de escala()");
  }
  const inicio = process.hrtime.bigint();
  fn();
  const duracao = process.hrtime.bigint() - inicio;
  emitir({
    tipo: "escala",
    caso,
    n,
    duracao_ns: Number(duracao > 0n ? duracao : 1n),
  });
}

export function finalizar() {
  if (!ativa || finalizada) return;
  emitir({ tipo: "fim" });
  finalizada = true;
}

export function mapa(...pares) {
  return new Map(pares);
}
