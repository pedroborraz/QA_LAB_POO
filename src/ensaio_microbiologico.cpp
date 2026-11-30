#include "LAB_QA_U2/ensaio_microbiologico.hpp"
#include <sstream>
#include <utility>

namespace LAB_QA_U2 {

EnsaioMicrobiologico::EnsaioMicrobiologico(std::string lote, std::string responsavel,
                                           int coliformesUFC, bool salmonella,
                                           std::string seloAuditoria)
    : EnsaioLaboratorial(std::move(lote), std::move(responsavel)),
      contagemColiformesUFC(coliformesUFC),
      presencaSalmonella(salmonella),
      codigoSeloAuditoria(std::move(seloAuditoria)) {}

bool EnsaioMicrobiologico::avaliarConformidade() const {
    // ausencia de salmonella e coliformes no limite
    return (!presencaSalmonella) && (contagemColiformesUFC <= 10);
}

std::string EnsaioMicrobiologico::gerarParecerTecnico() const {
    std::ostringstream ss;
    ss << "Coliformes a 45C: " << contagemColiformesUFC << " UFC/g | Salmonella: "
       << (presencaSalmonella ? "DETECTADA (RISCO CRITICO)" : "AUSENTE em 25g");
    return ss.str();
}

std::string EnsaioMicrobiologico::getTipoEnsaio() const {
    return "Ensaio Microbiologico";
}

std::string EnsaioMicrobiologico::obterRegistroRastreabilidade() const {
    return "AUDIT-ISO17025::LOTE-" + getCodigoLote() + "::SELO-" + codigoSeloAuditoria;
}

bool EnsaioMicrobiologico::atendeRequisitosNorma(const std::string& normaRegulamentar) const {
    if (normaRegulamentar == "RDC_ANVISA" || normaRegulamentar == "ISO_17025") {
        return avaliarConformidade();
    }
    return false;
}

int EnsaioMicrobiologico::getContagemColiformesUFC() const {
    return contagemColiformesUFC;
}

bool EnsaioMicrobiologico::hasPresencaSalmonella() const {
    return presencaSalmonella;
}

} // namespace LAB_QA_U2
