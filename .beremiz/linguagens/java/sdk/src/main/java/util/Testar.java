package util;

import java.util.Arrays;
import java.util.LinkedHashMap;
import java.util.Map;
import java.util.Objects;

/**
 * SDK mínimo do Beremiz para Java — emite protocolo NDJSON (BEREMIZ_EVENT).
 */
public final class Testar {
    private static final String PREFIXO = "BEREMIZ_EVENT ";
    private static boolean ativa = false;
    private static boolean finalizada = false;
    private static volatile Object blackhole = null;

    private Testar() {}

    /** Consome o retorno de uma chamada em benchmarks de escala para evitar Dead Code Elimination do JIT. */
    public static void consumir(Object valor) {
        blackhole = valor;
    }

    public static void iniciar(String arquivoFonte, int limiteCcn, String... metodos) {
        iniciarComModo(arquivoFonte, limiteCcn, "fundamentos", metodos);
    }

    public static void iniciarVidaReal(String arquivoFonte, int limiteCcn, String... metodos) {
        iniciarComModo(arquivoFonte, limiteCcn, "vida_real", metodos);
    }

    public static void iniciarComModo(
            String arquivoFonte, int limiteCcn, String modo, String... metodos) {
        if (ativa && !finalizada) {
            throw new IllegalStateException("finalizar() deve ser chamado antes de nova sessão");
        }
        ativa = true;
        finalizada = false;

        StringBuilder sb = new StringBuilder();
        sb.append(PREFIXO)
                .append("{\"tipo\":\"inicio\",\"arquivo\":\"")
                .append(escapar(arquivoFonte))
                .append("\",\"limite_ccn\":")
                .append(limiteCcn)
                .append(",\"metodos\":[");
        for (int i = 0; i < metodos.length; i++) {
            if (i > 0) sb.append(",");
            sb.append("\"").append(escapar(metodos[i])).append("\"");
        }
        sb.append("],\"modo\":\"").append(escapar(modo)).append("\"}");
        System.out.println(sb);
        System.out.flush();
    }

    public static void resultado(String caso, Object esperado, Object obtido) {
        garantirAtiva();
        boolean passou = iguais(esperado, obtido);
        emitirTeste(caso, formatar(esperado), formatar(obtido), passou);
    }

    public static void resultado(String caso, double esperado, double obtido, double delta) {
        garantirAtiva();
        boolean passou = Math.abs(esperado - obtido) <= delta;
        emitirTeste(caso, formatar(esperado), formatar(obtido), passou);
    }

    public static void escala(String caso, long n, Runnable acao) {
        garantirAtiva();
        long t0 = System.nanoTime();
        acao.run();
        long warmup = Math.max(1L, System.nanoTime() - t0);
        long duracao;
        if (warmup >= 250_000_000L) {
            duracao = warmup;
        } else {
            long[] amostras = new long[3];
            for (int i = 0; i < 3; i++) {
                long inicio = System.nanoTime();
                acao.run();
                amostras[i] = Math.max(1L, System.nanoTime() - inicio);
            }
            Arrays.sort(amostras);
            duracao = amostras[1];
        }
        System.out.println(
                PREFIXO
                        + "{\"tipo\":\"escala\",\"caso\":\""
                        + escapar(caso)
                        + "\",\"n\":"
                        + n
                        + ",\"duracao_ns\":"
                        + duracao
                        + "}");
        System.out.flush();
    }

    public static void finalizar() {
        if (!ativa || finalizada) return;
        System.out.println(PREFIXO + "{\"tipo\":\"fim\"}");
        System.out.flush();
        finalizada = true;
    }

    public static Map<String, Integer> mapa(Object... pares) {
        if (pares.length % 2 != 0) {
            throw new IllegalArgumentException("pares deve conter quantidade par de argumentos");
        }
        Map<String, Integer> m = new LinkedHashMap<>();
        for (int i = 0; i < pares.length; i += 2) {
            m.put(String.valueOf(pares[i]), ((Number) pares[i + 1]).intValue());
        }
        return m;
    }

    private static void garantirAtiva() {
        if (!ativa || finalizada) {
            throw new IllegalStateException("iniciar() deve ser chamado antes dos testes");
        }
    }

    private static void emitirTeste(String caso, String esperado, String obtido, boolean passou) {
        System.out.println(
                PREFIXO
                        + "{\"tipo\":\"teste\",\"caso\":\""
                        + escapar(caso)
                        + "\",\"esperado\":\""
                        + escapar(esperado)
                        + "\",\"obtido\":\""
                        + escapar(obtido)
                        + "\",\"passou\":"
                        + (passou ? "true" : "false")
                        + ",\"duracao_ns\":0}");
        System.out.flush();
    }

    private static boolean iguais(Object a, Object b) {
        if (a == b) return true;
        if (a == null || b == null) return false;
        if (a instanceof int[] ia && b instanceof int[] ib) return Arrays.equals(ia, ib);
        if (a instanceof long[] la && b instanceof long[] lb) return Arrays.equals(la, lb);
        if (a instanceof double[] da && b instanceof double[] db) return Arrays.equals(da, db);
        if (a instanceof char[] ca && b instanceof char[] cb) return Arrays.equals(ca, cb);
        if (a instanceof boolean[] ba && b instanceof boolean[] bb) return Arrays.equals(ba, bb);
        if (a instanceof Object[] oa && b instanceof Object[] ob) return Arrays.deepEquals(oa, ob);
        return Objects.equals(a, b);
    }

    private static String formatar(Object v) {
        if (v == null) return "null";
        if (v instanceof String s) return "\"" + s + "\"";
        if (v instanceof int[] a) return Arrays.toString(a);
        if (v instanceof long[] a) return Arrays.toString(a);
        if (v instanceof double[] a) return Arrays.toString(a);
        if (v instanceof char[] a) return Arrays.toString(a);
        if (v instanceof boolean[] a) return Arrays.toString(a);
        if (v instanceof Object[] a) return Arrays.deepToString(a);
        return String.valueOf(v);
    }

    private static String escapar(String s) {
        if (s == null) return "";
        StringBuilder sb = new StringBuilder(s.length());
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            switch (c) {
                case '"' -> sb.append("\\\"");
                case '\\' -> sb.append("\\\\");
                case '\n' -> sb.append("\\n");
                case '\r' -> sb.append("\\r");
                case '\t' -> sb.append("\\t");
                default -> sb.append(c);
            }
        }
        return sb.toString();
    }
}
