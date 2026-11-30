#include "LAB_QA_U2/ensaio_cozimento.hpp"
#include <iomanip>
#include <sstream>
#include <utility>

namespace LAB_QA_U2 {

EnsaioCozimento::EnsaioCozimento(std::string lote, std::string responsavel,
                                 double tempoMinutos, double perdaSolidos)
    : EnsaioLaboratorial(std::move(lote), std::move(responsavel)),
      tempoCozimentoMinutos(tempoMinutos),
      perdaSolidosPercentual(perdaSolidos) {}

bool EnsaioCozimento::avaliarConformidade() const {
    // perda de solidos na agua de cozimento dentro do limite
    return perdaSolidosPercentual <= 6.0;
}

std::string EnsaioCozimento::gerarParecerTecnico() const {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(1);
    ss << "Tempo ideal de coccao: " << tempoCozimentoMinutos
       << " min | Perda de solidos em agua: " << perdaSolidosPercentual << "% (tolerancia: <= 6.0%)";
    return ss.str();
}

std::string EnsaioCozimento::getTipoEnsaio() const {
    return "Ensaio Tecnologico de Cozimento";
}

double EnsaioCozimento::getTempoCozimentoMinutos() const {
    return tempoCozimentoMinutos;
}

double EnsaioCozimento::getPerdaSolidosPercentual() const {
    return perdaSolidosPercentual;
}

} // namespace LAB_QA_U2
