#include "LAB_QA_U2/ensaio_umidade.hpp"
#include <iomanip>
#include <sstream>
#include <utility>

namespace LAB_QA_U2 {

EnsaioUmidade::EnsaioUmidade(std::string lote, std::string responsavel,
                             double umidadePercentual, double limiteMaximo)
    : EnsaioLaboratorial(std::move(lote), std::move(responsavel)),
      percentualUmidade(umidadePercentual),
      limiteMaximoPermitido(limiteMaximo),
      quantidadeReplicas(1) {}

bool EnsaioUmidade::avaliarConformidade() const {
    return percentualUmidade <= limiteMaximoPermitido;
}

std::string EnsaioUmidade::gerarParecerTecnico() const {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2);
    ss << "Teor de umidade medido em " << percentualUmidade << "% (limite max: "
       << limiteMaximoPermitido << "% | replicas: " << quantidadeReplicas << ")";
    return ss.str();
}

std::string EnsaioUmidade::getTipoEnsaio() const {
    return "Ensaio Fisico-Quimico de Umidade";
}

double EnsaioUmidade::getPercentualUmidade() const {
    return percentualUmidade;
}

double EnsaioUmidade::getLimiteMaximoPermitido() const {
    return limiteMaximoPermitido;
}

int EnsaioUmidade::getQuantidadeReplicas() const {
    return quantidadeReplicas;
}

EnsaioUmidade& EnsaioUmidade::operator+=(double novaMedicao) {
    double somaTotal = (percentualUmidade * static_cast<double>(quantidadeReplicas)) + novaMedicao;
    ++quantidadeReplicas;
    percentualUmidade = somaTotal / static_cast<double>(quantidadeReplicas);
    return *this;
}

} // namespace LAB_QA_U2
