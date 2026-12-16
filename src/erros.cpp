#include "LAB_QA_U2/erros.hpp"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <string>

namespace LAB_QA_U2 {

std::string_view descrever(MotivoRecusaAmostra motivo) {
    switch (motivo) {
        case MotivoRecusaAmostra::LoteVazio:
            return "entrada vazia para o teor de umidade";
        case MotivoRecusaAmostra::UmidadeNegativa:
            return "teor de umidade negativo e fisicamente impossivel";
        case MotivoRecusaAmostra::UmidadeAcimaDoLimiteFisico:
            return "teor de umidade acima de 100% e fisicamente impossivel";
        case MotivoRecusaAmostra::FormatoInvalido:
            return "formato numerico invalido para teor de umidade";
    }
    return "motivo desconhecido";
}

std::variant<double, MotivoRecusaAmostra> interpretarTeorUmidade(std::string_view entrada) {
    if (entrada.empty()) {
        return MotivoRecusaAmostra::LoteVazio;
    }

    // aceita 12,4 e 12.4
    std::string texto(entrada);
    std::replace(texto.begin(), texto.end(), ',', '.');

    // o strtod recusava 12.4 na GUI por causa do locale pt_BR
    double valor = 0.0;
    const char* inicio = texto.data();
    const char* fim = inicio + texto.size();
    auto resultado = std::from_chars(inicio, fim, valor);

    if (resultado.ec != std::errc() || resultado.ptr != fim || !std::isfinite(valor)) {
        return MotivoRecusaAmostra::FormatoInvalido;
    }
    if (valor < 0.0) {
        return MotivoRecusaAmostra::UmidadeNegativa;
    }
    if (valor > 100.0) {
        return MotivoRecusaAmostra::UmidadeAcimaDoLimiteFisico;
    }
    return valor;
}

double exigirTeorUmidade(std::string_view entrada) {
    auto resultado = interpretarTeorUmidade(entrada);
    if (std::holds_alternative<MotivoRecusaAmostra>(resultado)) {
        throw ErroParametroInvalido(std::get<MotivoRecusaAmostra>(resultado), entrada);
    }
    return std::get<double>(resultado);
}

} // namespace LAB_QA_U2
