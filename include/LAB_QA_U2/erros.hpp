#ifndef LAB_QA_U2_ERROS_HPP
#define LAB_QA_U2_ERROS_HPP

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>

namespace LAB_QA_U2 {

// motivos para recusar uma amostra
enum class MotivoRecusaAmostra {
    LoteVazio,
    UmidadeNegativa,
    UmidadeAcimaDoLimiteFisico,
    FormatoInvalido
};

std::string_view descrever(MotivoRecusaAmostra motivo);

// base das excecoes do projeto
class ErroLaboratorio : public std::runtime_error {
public:
    explicit ErroLaboratorio(const std::string& mensagem)
        : std::runtime_error(mensagem) {}
};

// o valor informado nao serve para o ensaio
class ErroParametroInvalido : public ErroLaboratorio {
private:
    MotivoRecusaAmostra motivoRecusa;

public:
    ErroParametroInvalido(MotivoRecusaAmostra motivo, std::string_view entrada)
        : ErroLaboratorio(std::string("Parametro invalido (") +
                          std::string(descrever(motivo)) + "): '" +
                          std::string(entrada) + "'"),
          motivoRecusa(motivo) {}

    MotivoRecusaAmostra getMotivo() const noexcept {
        return motivoRecusa;
    }
};

// o indice pedido nao existe no historico
class ErroLoteIndisponivel : public ErroLaboratorio {
private:
    std::size_t indiceSolicitado;

public:
    explicit ErroLoteIndisponivel(std::size_t indice)
        : ErroLaboratorio("Registro de lote indisponivel no indice " +
                          std::to_string(indice)),
          indiceSolicitado(indice) {}

    std::size_t getIndiceSolicitado() const noexcept {
        return indiceSolicitado;
    }
};

// interpretar devolve o motivo da recusa, exigir lanca excecao
std::variant<double, MotivoRecusaAmostra> interpretarTeorUmidade(std::string_view entrada);
double exigirTeorUmidade(std::string_view entrada);

} // namespace LAB_QA_U2

#endif // LAB_QA_U2_ERROS_HPP
