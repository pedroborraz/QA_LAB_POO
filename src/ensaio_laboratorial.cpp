#include "LAB_QA_U2/ensaio_laboratorial.hpp"
#include <iostream>
#include <utility>

namespace LAB_QA_U2 {

EnsaioLaboratorial::EnsaioLaboratorial(std::string lote, std::string responsavel)
    : codigoLote(std::move(lote)),
      responsavelTecnico(std::move(responsavel)) {}

const std::string& EnsaioLaboratorial::getCodigoLote() const {
    return codigoLote;
}

const std::string& EnsaioLaboratorial::getResponsavelTecnico() const {
    return responsavelTecnico;
}

std::string EnsaioLaboratorial::emitirRelatorioCompleto() const {
    std::string relatorio = "[" + getTipoEnsaio() + "] Lote: " + codigoLote +
                            " | Responsavel: " + responsavelTecnico +
                            " | Situacao: " + (avaliarConformidade() ? "CONFORME" : "NAO CONFORME") +
                            " | Detalhes: " + gerarParecerTecnico();
    return relatorio;
}

std::ostream& operator<<(std::ostream& os, const EnsaioLaboratorial& ensaio) {
    os << ensaio.emitirRelatorioCompleto();
    return os;
}

} // namespace LAB_QA_U2
