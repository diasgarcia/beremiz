#pragma once

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

namespace beremiz {

inline std::string escapar_json(const std::string& texto) {
    std::string out;
    out.reserve(texto.size());
    for (char c : texto) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out.push_back(c); break;
        }
    }
    return out;
}

template <typename T>
inline std::string formatar(const T& valor) {
    if constexpr (std::is_same_v<T, bool>) {
        return valor ? "true" : "false";
    } else if constexpr (std::is_same_v<T, std::string>) {
        return "\"" + valor + "\"";
    } else if constexpr (std::is_same_v<T, const char*>) {
        return std::string("\"") + (valor ? valor : "null") + "\"";
    } else {
        std::ostringstream oss;
        oss << valor;
        return oss.str();
    }
}

template <typename T>
inline std::string formatar(const std::vector<T>& vec) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << formatar(vec[i]);
    }
    oss << "]";
    return oss.str();
}

inline void iniciar(
    const std::string& arquivo_fonte,
    int limite_ccn,
    const std::vector<std::string>& metodos,
    const std::string& modo = "fundamentos"
) {
    std::ostringstream oss;
    oss << "BEREMIZ_EVENT {\"tipo\":\"inicio\",\"arquivo\":\""
        << escapar_json(arquivo_fonte) << "\",\"limite_ccn\":"
        << limite_ccn << ",\"metodos\":[";
    for (size_t i = 0; i < metodos.size(); ++i) {
        if (i > 0) oss << ",";
        oss << "\"" << escapar_json(metodos[i]) << "\"";
    }
    oss << "],\"modo\":\"" << escapar_json(modo) << "\"}";
    std::cout << oss.str() << "\n" << std::flush;
}

template <typename T>
inline void resultado(const std::string& caso, const T& esperado, const T& obtido) {
    bool passou = (esperado == obtido);
    std::cout << "BEREMIZ_EVENT {\"tipo\":\"teste\",\"caso\":\""
              << escapar_json(caso) << "\",\"esperado\":\""
              << escapar_json(formatar(esperado)) << "\",\"obtido\":\""
              << escapar_json(formatar(obtido)) << "\",\"passou\":"
              << (passou ? "true" : "false") << ",\"duracao_ns\":0}\n"
              << std::flush;
}

inline void resultado_com_tolerancia(
    const std::string& caso,
    double esperado,
    double obtido,
    double delta
) {
    bool passou = std::fabs(esperado - obtido) <= delta;
    std::cout << "BEREMIZ_EVENT {\"tipo\":\"teste\",\"caso\":\""
              << escapar_json(caso) << "\",\"esperado\":\""
              << escapar_json(formatar(esperado)) << "\",\"obtido\":\""
              << escapar_json(formatar(obtido)) << "\",\"passou\":"
              << (passou ? "true" : "false") << ",\"duracao_ns\":0}\n"
              << std::flush;
}

template <typename T>
inline void nao_otimizar(const T& valor) {
#if defined(__GNUC__) || defined(__clang__)
    const T* ptr = &valor;
    asm volatile("" : "+r"(ptr) : : "memory");
    (void)ptr;
#else
    volatile const T* ptr = &valor;
    (void)ptr;
#endif
}

template <typename Fn>
inline void executar_sem_dce(Fn&& fn) {
    if constexpr (std::is_void_v<std::invoke_result_t<Fn&>>) {
        fn();
    } else {
        auto resultado_valor = fn();
        nao_otimizar(resultado_valor);
    }
}

template <typename Fn>
inline void escala(const std::string& caso, long long n, Fn&& fn) {
    auto t0 = std::chrono::steady_clock::now();
    executar_sem_dce(fn);
    auto warmup = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now() - t0
    ).count();
    if (warmup < 1) warmup = 1;
    long long dur = warmup;
    if (warmup < 250000000LL) {
        std::array<long long, 3> amostras{};
        for (int i = 0; i < 3; ++i) {
            auto ini = std::chrono::steady_clock::now();
            executar_sem_dce(fn);
            auto d = std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::steady_clock::now() - ini
            ).count();
            amostras[i] = d < 1 ? 1 : d;
        }
        std::sort(amostras.begin(), amostras.end());
        dur = amostras[1];
    }
    std::cout << "BEREMIZ_EVENT {\"tipo\":\"escala\",\"caso\":\""
              << escapar_json(caso) << "\",\"n\":" << n
              << ",\"duracao_ns\":" << dur << "}\n"
              << std::flush;
}

inline void finalizar() {
    std::cout << "BEREMIZ_EVENT {\"tipo\":\"fim\"}\n" << std::flush;
}

}  // namespace beremiz
